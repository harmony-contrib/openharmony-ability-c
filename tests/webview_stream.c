/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "oh_ability_webview_native.h"
#include "oh_ability_webview_stream.h"
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ArkWeb_HttpBodyStream_ {
    void *userdata;
    ArkWeb_HttpBodyStreamInitCallback init;
    ArkWeb_HttpBodyStreamAsyncReadCallback read;
    uint8_t *buffer;
    int length, eof;
    size_t remaining, produced;
    int automatic;
};
struct ArkWeb_ResourceRequest_ {
    const char *method;
    ArkWeb_HttpBodyStream *body;
};
struct ArkWeb_ResourceHandler_ {
    int unused;
};
struct ArkWeb_RequestHeaderList_ {
    int unused;
};
struct ArkWeb_Response_ {
    int status, headers;
    char mime[64], charset[64];
};
static OHAbility_WebviewProtocol protocol;
static ArkWeb_ResourceRequest request;
static ArkWeb_ResourceHandler handler;
static ArkWeb_RequestHeaderList header_list;
static ArkWeb_HttpBodyStream stream;
static uint64_t token;
static int requests, stops, finished, failed, destroyed_handler, destroyed_body, headers_received;
static size_t received_bytes;
static int stop_on_response;
static pthread_mutex_t test_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t test_changed = PTHREAD_COND_INITIALIZER;
static int read_started;
static int read_result;
static void *blocked_reader(void *unused) {
    (void)unused;
    uint8_t bytes[32];
    size_t n;
    read_result = OHAbility_WebStream_ReadUpload(token, bytes, sizeof(bytes), &n);
    return NULL;
}
static void stop(void) { protocol.on_stop("w", &request, protocol.userdata); }
int OHAbility_Webview_BindProtocol(const char *id, const char *scheme,
                                   const OHAbility_WebviewProtocol *p) {
    assert(!strcmp(id, "w") && !strcmp(scheme, "app"));
    protocol = *p;
    return 0;
}
void OH_ArkWeb_ReleaseString(char *s) { free(s); }
void OH_ArkWebResourceRequest_GetUrl(const ArkWeb_ResourceRequest *r, char **s) {
    (void)r;
    *s = strdup("app://host/upload");
}
void OH_ArkWebResourceRequest_GetMethod(const ArkWeb_ResourceRequest *r, char **s) {
    *s = strdup(r->method);
}
void OH_ArkWebResourceRequest_GetRequestHeaders(const ArkWeb_ResourceRequest *r,
                                                ArkWeb_RequestHeaderList **h) {
    (void)r;
    *h = &header_list;
}
int32_t OH_ArkWebRequestHeaderList_GetSize(const ArkWeb_RequestHeaderList *h) {
    (void)h;
    return 2;
}
void OH_ArkWebRequestHeaderList_GetHeader(const ArkWeb_RequestHeaderList *h, int32_t index,
                                          char **name, char **value) {
    (void)h;
    *name = strdup("X-Test");
    *value = strdup(index ? "second" : "first");
}
void OH_ArkWebRequestHeaderList_Destroy(ArkWeb_RequestHeaderList *h) { (void)h; }
void OH_ArkWebResourceRequest_GetHttpBodyStream(const ArkWeb_ResourceRequest *r,
                                                ArkWeb_HttpBodyStream **s) {
    *s = r->body;
}
void OH_ArkWebResourceRequest_DestroyHttpBodyStream(ArkWeb_HttpBodyStream *s) {
    (void)s;
    destroyed_body++;
}
int32_t OH_ArkWebHttpBodyStream_SetUserData(ArkWeb_HttpBodyStream *s, void *u) {
    s->userdata = u;
    return 0;
}
void *OH_ArkWebHttpBodyStream_GetUserData(const ArkWeb_HttpBodyStream *s) { return s->userdata; }
int32_t OH_ArkWebHttpBodyStream_Init(ArkWeb_HttpBodyStream *s,
                                     ArkWeb_HttpBodyStreamInitCallback cb) {
    s->init = cb;
    return 0;
}
uint64_t OH_ArkWebHttpBodyStream_GetSize(const ArkWeb_HttpBodyStream *s) {
    (void)s;
    return 0;
}
bool OH_ArkWebHttpBodyStream_IsEof(const ArkWeb_HttpBodyStream *s) { return s->eof; }
int32_t OH_ArkWebHttpBodyStream_SetAsyncReadCallback(ArkWeb_HttpBodyStream *s,
                                                     ArkWeb_HttpBodyStreamAsyncReadCallback cb) {
    s->read = cb;
    return 0;
}
void OH_ArkWebHttpBodyStream_AsyncRead(const ArkWeb_HttpBodyStream *s, uint8_t *buffer,
                                       int length) {
    ((ArkWeb_HttpBodyStream *)s)->buffer = buffer;
    ((ArkWeb_HttpBodyStream *)s)->length = length;
    if (s->automatic) {
        ArkWeb_HttpBodyStream *mutable = (ArkWeb_HttpBodyStream *)s;
        size_t n = mutable->remaining < (size_t)length ? mutable->remaining : (size_t)length;
        for (size_t i = 0; i < n; ++i)
            buffer[i] = (uint8_t)(mutable->produced + i);
        mutable->produced += n;
        mutable->remaining -= n;
        mutable->eof = mutable->remaining == 0;
        mutable->read(s, buffer, (int)n);
    } else {
        pthread_mutex_lock(&test_lock);
        read_started = 1;
        pthread_cond_broadcast(&test_changed);
        pthread_mutex_unlock(&test_lock);
    }
}
int32_t OH_ArkWebResourceHandler_Destroy(const ArkWeb_ResourceHandler *h) {
    (void)h;
    destroyed_handler++;
    return 0;
}
void OH_ArkWeb_CreateResponse(ArkWeb_Response **r) { *r = calloc(1, sizeof(**r)); }
void OH_ArkWeb_DestroyResponse(ArkWeb_Response *r) { free(r); }
int32_t OH_ArkWebResponse_SetStatus(ArkWeb_Response *r, int status) {
    r->status = status;
    return 0;
}
int32_t OH_ArkWebResponse_SetMimeType(ArkWeb_Response *r, const char *type) {
    snprintf(r->mime, sizeof(r->mime), "%s", type);
    return 0;
}
int32_t OH_ArkWebResponse_SetCharset(ArkWeb_Response *r, const char *charset) {
    snprintf(r->charset, sizeof(r->charset), "%s", charset);
    return 0;
}
int32_t OH_ArkWebResponse_SetHeaderByName(ArkWeb_Response *r, const char *name, const char *value,
                                          bool overwrite) {
    assert(name && value && !overwrite);
    r->headers++;
    return 0;
}
int32_t OH_ArkWebResourceHandler_DidReceiveResponse(const ArkWeb_ResourceHandler *h,
                                                    const ArkWeb_Response *r) {
    (void)h;
    headers_received = r->headers;
    if (r->status == 201) {
        assert(!strcmp(r->mime, "text/plain") && !strcmp(r->charset, "utf-8"));
    }
    if (stop_on_response)
        stop();
    return 0;
}
int32_t OH_ArkWebResourceHandler_DidReceiveData(const ArkWeb_ResourceHandler *h,
                                                const uint8_t *data, int64_t length) {
    (void)h;
    assert(data && length <= 65536);
    received_bytes += (size_t)length;
    return 0;
}
int32_t OH_ArkWebResourceHandler_DidFinish(const ArkWeb_ResourceHandler *h) {
    (void)h;
    finished++;
    stop();
    return 0;
}
int32_t OH_ArkWebResourceHandler_DidFailWithErrorV2(const ArkWeb_ResourceHandler *h,
                                                    ArkWeb_NetError error, bool complete) {
    assert(complete);
    (void)h;
    assert(error != 0);
    failed++;
    stop();
    return 0;
}
static int receive(uint64_t t, const char *url, const char *method,
                   const OHAbility_WebHeader *headers, size_t count, const uint8_t *body,
                   size_t length, void *u) {
    assert(u == (void *)42 && !strcmp(url, "app://host/upload") && !strcmp(method, request.method));
    assert(count == 2 && !strcmp(headers[1].value, "second"));
    if (request.body) {
        assert(length == 3 && body[0] == 0 && body[1] == 255 && body[2] == 1);
    } else
        assert(length == 0);
    token = t;
    requests++;
    return 1;
}
static int receive_duplex(uint64_t t, const char *url, const char *method,
                          const OHAbility_WebHeader *headers, size_t count, void *u) {
    assert(u == (void *)42 && url && method && count == 2 && headers);
    token = t;
    requests++;
    return 1;
}
static void canceled(uint64_t t, void *u) {
    assert(t && u == (void *)42);
    stops++;
}
static void begin(const char *method, bool body) {
    request.method = method;
    request.body = body ? &stream : NULL;
    memset(&stream, 0, sizeof(stream));
    bool intercept = false;
    protocol.on_start("w", &request, &handler, &intercept, protocol.userdata);
    assert(intercept);
}
int main(void) {
    OHAbility_WebStreamCallbacks callbacks = {receive, canceled, (void *)42};
    assert(!OHAbility_Webview_BindStream("w", "app", &callbacks));
    begin("POST", true);
    assert(requests == 0);
    stream.init(&stream, ARKWEB_NET_OK);
    assert(stream.buffer && stream.length == 65536);
    stream.buffer[0] = 0;
    stream.buffer[1] = 255;
    stream.read(&stream, stream.buffer, 2);
    stream.buffer[0] = 1;
    stream.eof = 1;
    stream.read(&stream, stream.buffer, 1);
    assert(requests == 1);
    OHAbility_WebHeader headers[] = {{"Content-Type", "text/plain; charset=utf-8"},
                                     {"Set-Cookie", "a=1"},
                                     {"Set-Cookie", "b=2"},
                                     {"Access-Control-Allow-Origin", "*"}};
    assert(!OHAbility_WebStream_Respond(token, 201, headers, 4));
    assert(headers_received == 4);
    assert(OHAbility_WebStream_Respond(token, 200, NULL, 0));
    uint8_t data[65536] = {0};
    for (int i = 0; i < 1100; ++i)
        assert(!OHAbility_WebStream_Write(token, data, sizeof(data)));
    assert(received_bytes == (size_t)1100 * sizeof(data));
    assert(!OHAbility_WebStream_Finish(token));
    assert(finished == 1 && destroyed_body == 1 && destroyed_handler == 1 && stops == 1);
    assert(OHAbility_WebStream_Write(token, data, 1));
    assert(OHAbility_WebStream_Finish(token));
    begin("HEAD", false);
    assert(!OHAbility_WebStream_Respond(token, 200, NULL, 0));
    size_t before = received_bytes;
    assert(!OHAbility_WebStream_Write(token, data, 3));
    assert(received_bytes == before);
    assert(!OHAbility_WebStream_Finish(token));
    begin("GET", false);
    OHAbility_WebHeader invalid = {"Bad\nHeader", "x"};
    assert(OHAbility_WebStream_Respond(token, 200, &invalid, 1) == OH_ABILITY_ERROR_INVALID_ARG);
    stop_on_response = 1;
    assert(!OHAbility_WebStream_Respond(token, 200, NULL, 0));
    stop_on_response = 0;
    assert(OHAbility_WebStream_Write(token, data, 1));
    int seen = requests, freed = destroyed_body;
    begin("PUT", true);
    stop();
    assert(destroyed_body == freed);
    stream.init(&stream, ARKWEB_NET_OK);
    assert(requests == seen && destroyed_body == freed + 1);
    begin("PATCH", true);
    stream.init(&stream, ARKWEB_NET_OK);
    stop();
    stream.read(&stream, stream.buffer, 0);
    assert(requests == seen);
    begin("GET", false);
    OHAbility_WebStream_CancelAll();
    assert(failed == 1);
    OHAbility_WebStream_CancelAll();
    OHAbility_WebDuplexCallbacks duplex = {receive_duplex, canceled, (void *)42};
    assert(!OHAbility_Webview_BindDuplex("w", "app", &duplex));
    begin("POST", true);
    stream.automatic = 1;
    stream.remaining = 80u * 1024u * 1024u + 7;
    stream.init(&stream, ARKWEB_NET_OK);
    uint8_t upload[17003];
    size_t n, total = 0;
    do {
        assert(!OHAbility_WebStream_ReadUpload(token, upload, sizeof(upload), &n));
        for (size_t i = 0; i < n; ++i)
            assert(upload[i] == (uint8_t)(total + i));
        total += n;
    } while (n);
    assert(total == 80u * 1024u * 1024u + 7);
    OHAbility_WebStream_CloseUpload(token);
    assert(!OHAbility_WebStream_Respond(token, 204, NULL, 0));
    assert(!OHAbility_WebStream_Finish(token));
    /* Cancel an outstanding asynchronous read, then deliver its late callback. */
    begin("POST", true);
    stream.init(&stream, ARKWEB_NET_OK);
    pthread_t worker;
    read_started = 0;
    assert(!pthread_create(&worker, NULL, blocked_reader, NULL));
    pthread_mutex_lock(&test_lock);
    while (!read_started)
        pthread_cond_wait(&test_changed, &test_lock);
    pthread_mutex_unlock(&test_lock);
    stop();
    assert(!pthread_join(worker, NULL));
    assert(read_result != 0);
    stream.read(&stream, stream.buffer, 0);
    /* Closing an unread upload does not cancel its response. */
    begin("POST", true);
    OHAbility_WebStream_CloseUpload(token);
    stream.init(&stream, ARKWEB_NET_OK);
    assert(!OHAbility_WebStream_ReadUpload(token, upload, sizeof(upload), &n) && !n);
    assert(!OHAbility_WebStream_Respond(token, 200, NULL, 0));
    assert(!OHAbility_WebStream_Finish(token));
    /* The duplex API has no 32-request admission ceiling. */
    ArkWeb_ResourceRequest parallel[40];
    for (int i = 0; i < 40; ++i) {
        parallel[i] = (ArkWeb_ResourceRequest){"GET", NULL};
        bool intercept = false;
        protocol.on_start("w", &parallel[i], &handler, &intercept, protocol.userdata);
        assert(intercept);
    }
    for (int i = 0; i < 40; ++i)
        protocol.on_stop("w", &parallel[i], protocol.userdata);
    puts("duplex: 80 MiB+ upload, pull reads, cancellation, close and 40 active requests passed");
    printf("web stream: headers, upload chunks, >64MiB response, HEAD, cancellation and late "
           "callbacks passed\n");
}
