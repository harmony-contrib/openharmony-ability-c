/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "oh_ability_webview_native.h"
#include "oh_ability_webview_stream.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define BODY_LIMIT (64u * 1024u * 1024u)
#define CHUNK 65536

typedef struct Binding {
    OHAbility_WebStreamCallbacks callbacks;
    OHAbility_WebDuplexCallbacks duplex;
} Binding;
typedef struct Pending {
    uint64_t token;
    ArkWeb_ResourceRequest *request;
    const ArkWeb_ResourceHandler *handler;
    ArkWeb_HttpBodyStream *stream;
    Binding *binding;
    char *url, *method;
    OHAbility_WebHeader *headers;
    size_t header_count;
    uint8_t *body, buffer[CHUNK];
    size_t size, capacity;
    int stopped, responded, finishing, refs, driving, again, no_body;
    pthread_cond_t upload_changed;
    size_t upload_offset, upload_length;
    int upload_ready, upload_eof, upload_reading, upload_closed;
    struct Pending *next;
} Pending;
static pthread_once_t once = PTHREAD_ONCE_INIT;
static pthread_mutex_t lock;
static Pending *pending;
static uint64_t next_token;
static size_t active_count, body_capacity;
static void init_lock(void) {
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&lock, &attr);
    pthread_mutexattr_destroy(&attr);
}
static Pending *find(uint64_t token) {
    for (Pending *p = pending; p; p = p->next)
        if (p->token == token)
            return p;
    return NULL;
}
static void release(Pending *p) {
    if (--p->refs)
        return;
    if (p->stream)
        OH_ArkWebResourceRequest_DestroyHttpBodyStream(p->stream);
    if (p->stopped)
        OH_ArkWebResourceHandler_Destroy(p->handler);
    OH_ArkWeb_ReleaseString(p->url);
    OH_ArkWeb_ReleaseString(p->method);
    for (size_t i = 0; i < p->header_count; ++i) {
        OH_ArkWeb_ReleaseString((char *)p->headers[i].name);
        OH_ArkWeb_ReleaseString((char *)p->headers[i].value);
    }
    free(p->headers);
    body_capacity -= p->capacity;
    free(p->body);
    pthread_cond_destroy(&p->upload_changed);
    free(p);
}
static void fail(Pending *p) {
    if (!p->stopped && !p->finishing) {
        p->finishing = 1;
        pthread_cond_broadcast(&p->upload_changed);
        OH_ArkWebResourceHandler_DidFailWithErrorV2(p->handler, ARKWEB_ERR_ABORTED, true);
    }
}
static void deliver(Pending *p) {
    if (!p->stopped && !p->finishing &&
        !p->binding->callbacks.on_request(p->token, p->url, p->method, p->headers, p->header_count,
                                          p->body, p->size, p->binding->callbacks.userdata))
        fail(p);
    body_capacity -= p->capacity;
    free(p->body);
    p->body = NULL;
    p->capacity = p->size = 0;
}
static void read_next(Pending *p);
static void body_read(const ArkWeb_HttpBodyStream *stream, uint8_t *buffer, int count) {
    pthread_mutex_lock(&lock);
    Pending *p = OH_ArkWebHttpBodyStream_GetUserData(stream);
    if (p->binding->duplex.on_request) {
        p->upload_reading = 0;
        if (!p->stopped && !p->finishing && !p->upload_closed) {
            if (count < 0 || count > CHUNK || (!count && !OH_ArkWebHttpBodyStream_IsEof(stream)))
                fail(p);
            else {
                p->upload_length = (size_t)count;
                p->upload_offset = 0;
                p->upload_eof = OH_ArkWebHttpBodyStream_IsEof(stream);
            }
        }
        pthread_cond_broadcast(&p->upload_changed);
        release(p);
        pthread_mutex_unlock(&lock);
        return;
    }
    if (!p->stopped && !p->finishing) {
        if (count < 0 || count > CHUNK || (size_t)count > BODY_LIMIT - p->size ||
            (!count && !OH_ArkWebHttpBodyStream_IsEof(stream))) {
            fail(p);
        } else {
            size_t size = p->size + (size_t)count;
            if (size > p->capacity) {
                size_t capacity = p->capacity ? p->capacity * 2 : CHUNK;
                if (capacity < size)
                    capacity = size;
                if (capacity - p->capacity > BODY_LIMIT - body_capacity) {
                    fail(p);
                    goto done;
                }
                uint8_t *body = realloc(p->body, capacity);
                if (!body) {
                    fail(p);
                    goto done;
                }
                body_capacity += capacity - p->capacity;
                p->body = body;
                p->capacity = capacity;
            }
            if (count)
                memcpy(p->body + p->size, buffer, (size_t)count);
            p->size = size;
            if (OH_ArkWebHttpBodyStream_IsEof(stream))
                deliver(p);
            else
                read_next(p);
        }
    }
done:
    release(p); /* Owns the outstanding read, including cancellation. */
    pthread_mutex_unlock(&lock);
}
static void read_next(Pending *p) {
    if (p->driving) {
        p->again = 1;
        return;
    }
    p->driving = 1;
    do {
        p->again = 0;
        p->refs++;
        OH_ArkWebHttpBodyStream_AsyncRead(p->stream, p->buffer, CHUNK);
    } while (p->again && !p->stopped && !p->finishing);
    p->driving = 0;
}
static void body_init(const ArkWeb_HttpBodyStream *stream, ArkWeb_NetError rc) {
    pthread_mutex_lock(&lock);
    Pending *p = OH_ArkWebHttpBodyStream_GetUserData(stream);
    if (!p->stopped && !p->finishing) {
        if (p->binding->duplex.on_request) {
            if (rc || OH_ArkWebHttpBodyStream_SetAsyncReadCallback(p->stream, body_read))
                fail(p);
            else {
                p->upload_ready = 1;
                p->upload_eof = OH_ArkWebHttpBodyStream_IsEof(stream);
            }
            pthread_cond_broadcast(&p->upload_changed);
        } else if (rc || OH_ArkWebHttpBodyStream_GetSize(stream) > BODY_LIMIT)
            fail(p);
        else if (OH_ArkWebHttpBodyStream_IsEof(stream))
            deliver(p);
        else if (OH_ArkWebHttpBodyStream_SetAsyncReadCallback(p->stream, body_read))
            fail(p);
        else
            read_next(p);
    }
    release(p);
    pthread_mutex_unlock(&lock);
}
static void stopped(const char *id, const ArkWeb_ResourceRequest *request, void *userdata) {
    (void)id;
    (void)userdata;
    pthread_mutex_lock(&lock);
    Pending **link = &pending;
    while (*link) {
        Pending *p = *link;
        if (p->request == request) {
            *link = p->next;
            p->stopped = 1;
            pthread_cond_broadcast(&p->upload_changed);
            active_count--;
            if (p->binding->duplex.on_stop)
                p->binding->duplex.on_stop(p->token, p->binding->duplex.userdata);
            if (p->binding->callbacks.on_stop)
                p->binding->callbacks.on_stop(p->token, p->binding->callbacks.userdata);
            release(p);
            break;
        }
        link = &p->next;
    }
    pthread_mutex_unlock(&lock);
}
static void start(const char *id, ArkWeb_ResourceRequest *request,
                  const ArkWeb_ResourceHandler *handler, bool *intercept, void *userdata) {
    (void)id;
    pthread_mutex_lock(&lock);
    if (!((Binding *)userdata)->duplex.on_request && active_count >= 32) {
        pthread_mutex_unlock(&lock);
        return;
    }
    Pending *p = calloc(1, sizeof(*p));
    if (!p) {
        pthread_mutex_unlock(&lock);
        return;
    }
    pthread_cond_init(&p->upload_changed, NULL);
    active_count++;
    p->request = request;
    p->handler = handler;
    p->binding = userdata;
    p->refs = 2;
    OH_ArkWebResourceRequest_GetUrl(request, &p->url);
    OH_ArkWebResourceRequest_GetMethod(request, &p->method);
    p->token = ++next_token;
    p->next = pending;
    pending = p;
    *intercept = true;
    ArkWeb_RequestHeaderList *headers = NULL;
    OH_ArkWebResourceRequest_GetRequestHeaders(request, &headers);
    int count = headers ? OH_ArkWebRequestHeaderList_GetSize(headers) : 0;
    if (count < 0 || count > 1024 || !p->url || !p->method) {
        fail(p);
        goto done;
    }
    p->headers = calloc((size_t)count + 1, sizeof(*p->headers));
    if (!p->headers) {
        fail(p);
        goto done;
    }
    p->header_count = (size_t)count;
    size_t header_bytes = 0;
    for (int i = 0; i < count; ++i) {
        OH_ArkWebRequestHeaderList_GetHeader(headers, i, (char **)&p->headers[i].name,
                                             (char **)&p->headers[i].value);
        if (!p->headers[i].name || !p->headers[i].value) {
            fail(p);
            goto done;
        }
        header_bytes += strlen(p->headers[i].name) + strlen(p->headers[i].value);
        if (header_bytes > 1024 * 1024) {
            fail(p);
            goto done;
        }
    }
    OH_ArkWebResourceRequest_GetHttpBodyStream(request, &p->stream);
    if (p->binding->duplex.on_request &&
        !p->binding->duplex.on_request(p->token, p->url, p->method, p->headers, p->header_count,
                                       p->binding->duplex.userdata)) {
        fail(p);
        goto done;
    }
    if (p->stopped || p->finishing)
        goto done;
    if (!p->stream) {
        if (p->binding->duplex.on_request) {
            p->upload_ready = p->upload_eof = 1;
            pthread_cond_broadcast(&p->upload_changed);
        } else
            deliver(p);
    } else {
        if (OH_ArkWebHttpBodyStream_SetUserData(p->stream, p)) {
            fail(p);
            goto done;
        }
        p->refs++;
        if (OH_ArkWebHttpBodyStream_Init(p->stream, body_init)) {
            release(p);
            fail(p);
        }
    }
done:
    if (headers)
        OH_ArkWebRequestHeaderList_Destroy(headers);
    release(p);
    pthread_mutex_unlock(&lock);
}
int OHAbility_Webview_BindStream(const char *id, const char *scheme,
                                 const OHAbility_WebStreamCallbacks *callbacks) {
    if (!callbacks || !callbacks->on_request)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_once(&once, init_lock);
    Binding *b = calloc(1, sizeof(*b));
    if (!b)
        return OH_ABILITY_ERROR_NO_MEMORY;
    b->callbacks = *callbacks;
    OHAbility_WebviewProtocol protocol = {start, stopped, b};
    int rc = OHAbility_Webview_BindProtocol(id, scheme, &protocol);
    if (rc)
        free(b);
    return rc;
}
int OHAbility_Webview_BindDuplex(const char *id, const char *scheme,
                                 const OHAbility_WebDuplexCallbacks *callbacks) {
    if (!callbacks || !callbacks->on_request)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_once(&once, init_lock);
    Binding *b = calloc(1, sizeof(*b));
    if (!b)
        return OH_ABILITY_ERROR_NO_MEMORY;
    b->duplex = *callbacks;
    OHAbility_WebviewProtocol protocol = {start, stopped, b};
    int rc = OHAbility_Webview_BindProtocol(id, scheme, &protocol);
    if (rc)
        free(b);
    return rc;
}
int OHAbility_WebStream_ReadUpload(uint64_t token, uint8_t *data, size_t capacity, size_t *read) {
    if (!read || (capacity && !data))
        return OH_ABILITY_ERROR_INVALID_ARG;
    *read = 0;
    if (!capacity)
        return 0;
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    Pending *p = find(token);
    if (!p || !p->binding->duplex.on_request) {
        pthread_mutex_unlock(&lock);
        return OH_ABILITY_ERROR_NOT_FOUND;
    }
    p->refs++;
    while (!p->upload_length && !p->upload_eof && !p->upload_closed && !p->stopped &&
           !p->finishing) {
        if (p->upload_ready && !p->upload_reading) {
            p->upload_reading = 1;
            p->refs++;
            OH_ArkWebHttpBodyStream_AsyncRead(p->stream, p->buffer, CHUNK);
        }
        if (!p->upload_length && !p->upload_eof && !p->upload_closed && !p->stopped &&
            !p->finishing)
            pthread_cond_wait(&p->upload_changed, &lock);
    }
    int rc = p->stopped || p->finishing ? OH_ABILITY_ERROR_NOT_FOUND : 0;
    if (!rc && !p->upload_closed) {
        *read = p->upload_length < capacity ? p->upload_length : capacity;
        if (*read)
            memcpy(data, p->buffer + p->upload_offset, *read);
        p->upload_offset += *read;
        p->upload_length -= *read;
    }
    release(p);
    pthread_mutex_unlock(&lock);
    return rc;
}
void OHAbility_WebStream_CloseUpload(uint64_t token) {
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    Pending *p = find(token);
    if (p) {
        p->upload_closed = 1;
        p->upload_length = 0;
        pthread_cond_broadcast(&p->upload_changed);
    }
    pthread_mutex_unlock(&lock);
}
static bool valid_header(const char *name, const char *value) {
    if (!name || !*name || !value || strchr(value, '\r') || strchr(value, '\n'))
        return false;
    for (const unsigned char *p = (const unsigned char *)name; *p; ++p)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') ||
              strchr("!#$%&'*+-.^_`|~", *p)))
            return false;
    return true;
}
static int content_type(ArkWeb_Response *response, const char *value) {
    char *copy = strdup(value);
    if (!copy)
        return OH_ABILITY_ERROR_NO_MEMORY;
    char *next = strchr(copy, ';');
    if (next)
        *next++ = 0;
    char *end = copy + strlen(copy);
    while (end > copy && (end[-1] == ' ' || end[-1] == '\t'))
        *--end = 0;
    int rc = OH_ArkWebResponse_SetMimeType(response, copy);
    while (!rc && next && *next) {
        while (*next == ' ' || *next == '\t')
            ++next;
        char *name = next, *equals = strchr(next, '=');
        if (!equals)
            break;
        next = equals + 1;
        end = equals;
        while (end > name && (end[-1] == ' ' || end[-1] == '\t'))
            --end;
        *end = 0;
        while (*next == ' ' || *next == '\t')
            ++next;
        char *charset = next;
        if (*next == '"') {
            charset = ++next;
            while (*next && *next != '"')
                ++next;
            if (!*next) {
                rc = OH_ABILITY_ERROR_INVALID_ARG;
                break;
            }
            *next++ = 0;
            next = strchr(next, ';');
            if (next)
                ++next;
        } else {
            next = strchr(next, ';');
            if (next)
                *next++ = 0;
            end = charset + strlen(charset);
            while (end > charset && (end[-1] == ' ' || end[-1] == '\t'))
                *--end = 0;
        }
        if (!strcasecmp(name, "charset"))
            rc = OH_ArkWebResponse_SetCharset(response, charset);
    }
    free(copy);
    return rc;
}
int OHAbility_WebStream_Respond(uint64_t token, int status, const OHAbility_WebHeader *headers,
                                size_t count) {
    if (status < 200 || status > 599 || count > 1024 || (count && !headers))
        return OH_ABILITY_ERROR_INVALID_ARG;
    size_t size = 0;
    for (size_t i = 0; i < count; ++i) {
        if (!valid_header(headers[i].name, headers[i].value))
            return OH_ABILITY_ERROR_INVALID_ARG;
        size += strlen(headers[i].name) + strlen(headers[i].value);
        if (size > 1024 * 1024)
            return OH_ABILITY_ERROR_INVALID_ARG;
    }
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    Pending *p = find(token);
    int rc = OH_ABILITY_ERROR_NOT_FOUND;
    if (p && !p->finishing && !p->responded) {
        p->refs++;
        ArkWeb_Response *response = NULL;
        OH_ArkWeb_CreateResponse(&response);
        rc = response ? OH_ArkWebResponse_SetStatus(response, status) : -1;
        for (size_t i = 0; !rc && i < count; ++i) {
            rc = OH_ArkWebResponse_SetHeaderByName(response, headers[i].name, headers[i].value,
                                                   false);
            if (!rc && !strcasecmp(headers[i].name, "Content-Type")) {
                rc = content_type(response, headers[i].value);
            }
        }
        p->responded = 1;
        p->no_body = status == 204 || status == 304;
        if (!rc)
            rc = OH_ArkWebResourceHandler_DidReceiveResponse(p->handler, response);
        if (response)
            OH_ArkWeb_DestroyResponse(response);
        if (rc)
            fail(p);
        release(p);
        if (rc)
            rc = OH_ABILITY_ERROR_BRIDGE;
    }
    pthread_mutex_unlock(&lock);
    return rc;
}
int OHAbility_WebStream_Write(uint64_t token, const uint8_t *data, size_t length) {
    if (length > CHUNK || (length && !data))
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    Pending *p = find(token);
    int rc = OH_ABILITY_ERROR_NOT_FOUND;
    if (p && p->responded && !p->finishing) {
        p->refs++;
        rc = p->no_body || !strcmp(p->method, "HEAD") || !length
                 ? 0
                 : OH_ArkWebResourceHandler_DidReceiveData(p->handler, data, (int64_t)length);
        if (rc)
            fail(p);
        release(p);
        if (rc)
            rc = OH_ABILITY_ERROR_BRIDGE;
    }
    pthread_mutex_unlock(&lock);
    return rc;
}
static int finish(uint64_t token, bool success) {
    Pending *p = find(token);
    if (!p || p->finishing)
        return OH_ABILITY_ERROR_NOT_FOUND;
    p->refs++;
    p->finishing = 1;
    pthread_cond_broadcast(&p->upload_changed);
    int rc =
        success && p->responded
            ? OH_ArkWebResourceHandler_DidFinish(p->handler)
            : OH_ArkWebResourceHandler_DidFailWithErrorV2(p->handler, ARKWEB_ERR_ABORTED, true);
    release(p);
    return rc ? OH_ABILITY_ERROR_BRIDGE : 0;
}
int OHAbility_WebStream_Finish(uint64_t token) {
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    int rc = finish(token, true);
    pthread_mutex_unlock(&lock);
    return rc;
}
int OHAbility_WebStream_Fail(uint64_t token) {
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    int rc = finish(token, false);
    pthread_mutex_unlock(&lock);
    return rc;
}
void OHAbility_WebStream_CancelAll(void) {
    pthread_once(&once, init_lock);
    pthread_mutex_lock(&lock);
    /* stop can run inline and unlink any pending entry. Restart from the head. */
    for (;;) {
        Pending *p = pending;
        while (p && p->finishing)
            p = p->next;
        if (!p)
            break;
        finish(p->token, false);
    }
    pthread_mutex_unlock(&lock);
}
