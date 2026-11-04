#define _POSIX_C_SOURCE 200809L
#include "oh_ability_clipboard_native.h"
#include <database/pasteboard/oh_pasteboard.h>
#include <database/udmf/udmf.h>
#include <database/udmf/uds.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct OHAbility_ClipboardNative {
    OH_Pasteboard *board;
    OH_UdmfData *data;
    OH_UdmfRecord **records;
    unsigned int count;
    int write;
    int committed;
    size_t total_bytes;
    char **types;
    unsigned int type_count;
};
OHAbility_ClipboardNative *OHAbility_ClipboardNative_Open(int write, int *status) {
    if (!status || write < 0 || write > 2)
        return NULL;
    *status = -1;
    OHAbility_ClipboardNative *c = calloc(1, sizeof(*c));
    if (!c)
        return NULL;
    c->board = OH_Pasteboard_Create();
    c->write = write == 1;
    if (!c->board) {
        OHAbility_ClipboardNative_Close(c);
        return NULL;
    }
    if (write == 2) {
        c->types = OH_Pasteboard_GetMimeTypes(c->board, &c->type_count);
        *status = 0;
        return c;
    }
    if (write)
        c->data = OH_UdmfData_Create();
    else if (OH_Pasteboard_HasData(c->board))
        c->data = OH_Pasteboard_GetData(c->board, status);
    else {
        *status = 0;
        return c;
    }
    if (!c->data) {
        OHAbility_ClipboardNative_Close(c);
        return NULL;
    }
    if (!write) {
        c->records = OH_UdmfData_GetRecords(c->data, &c->count);
        if (!c->count) {
            *status = -4;
            OHAbility_ClipboardNative_Close(c);
            return NULL;
        }
        if (!c->records || c->count > 512) {
            OHAbility_ClipboardNative_Close(c);
            return NULL;
        }
    }
    *status = 0;
    return c;
}
void OHAbility_ClipboardNative_Close(OHAbility_ClipboardNative *c) {
    if (!c)
        return;
    if (c->data)
        OH_UdmfData_Destroy(c->data);
    if (c->write) {
        for (unsigned int i = 0; i < c->count; i++)
            OH_UdmfRecord_Destroy(c->records[i]);
        free(c->records);
    }
    if (c->board)
        OH_Pasteboard_Destroy(c->board);
    free(c);
}
int OHAbility_ClipboardNative_RecordCount(OHAbility_ClipboardNative *c) {
    return c ? (int)c->count : 0;
}
int OHAbility_ClipboardNative_AddRecord(OHAbility_ClipboardNative *c) {
    if (!c || !c->write || c->committed || c->count >= 512)
        return -1;
    OH_UdmfRecord *r = OH_UdmfRecord_Create();
    if (!r)
        return -1;
    OH_UdmfRecord **list = realloc(c->records, (c->count + 1) * sizeof(*list));
    if (!list) {
        OH_UdmfRecord_Destroy(r);
        return -1;
    }
    c->records = list;
    c->records[c->count++] = r;
    return 0;
}
int OHAbility_ClipboardNative_TypeCount(OHAbility_ClipboardNative *c, int record) {
    if (c && record == -1)
        return c->type_count > 512 ? -1 : (int)c->type_count;
    if (!c || record < 0 || (unsigned int)record >= c->count)
        return 0;
    unsigned int n = 0;
    OH_UdmfRecord_GetTypes(c->records[record], &n);
    return n > 512 ? -1 : (int)n;
}
const char *OHAbility_ClipboardNative_Type(OHAbility_ClipboardNative *c, int record, int index) {
    if (c && record == -1)
        return c->types && index >= 0 && (unsigned int)index < c->type_count ? c->types[index]
                                                                             : NULL;
    if (!c || record < 0 || (unsigned int)record >= c->count)
        return NULL;
    unsigned int n = 0;
    char **types = OH_UdmfRecord_GetTypes(c->records[record], &n);
    return types && index >= 0 && (unsigned int)index < n ? types[index] : NULL;
}
int OHAbility_ClipboardNative_Read(OHAbility_ClipboardNative *c, int index, const char *type,
                                   unsigned char **out, unsigned int *size) {
    if (!out || !size || !c || index < 0 || (unsigned int)index >= c->count || !type)
        return -1;
    *out = NULL;
    *size = 0;
    OH_UdmfRecord *r = c->records[index];
    const char *text = NULL;
    OH_UdsPlainText *plain = NULL;
    OH_UdsHtml *html = NULL;
    int rc = 0;
    if (!strcmp(type, "general.plain-text")) {
        plain = OH_UdsPlainText_Create();
        if (!plain)
            return -1;
        rc = OH_UdmfRecord_GetPlainText(r, plain);
        if (!rc)
            text = OH_UdsPlainText_GetContent(plain);
    } else if (!strcmp(type, "general.html")) {
        html = OH_UdsHtml_Create();
        if (!html)
            return -1;
        rc = OH_UdmfRecord_GetHtml(r, html);
        if (!rc)
            text = OH_UdsHtml_GetContent(html);
    } else {
        unsigned char *bytes = NULL;
        rc = OH_UdmfRecord_GetGeneralEntry(r, type, &bytes, size);
        if (!rc && *size && *size <= 64 * 1024 * 1024 && bytes) {
            *out = malloc(*size);
            if (*out)
                memcpy(*out, bytes, *size);
            else
                rc = -1;
        } else if (!rc)
            rc = -1;
    }
    if (text && !rc) {
        size_t n = strnlen(text, 64 * 1024 * 1024 + 1);
        if (n > 64 * 1024 * 1024)
            rc = -1;
        else {
            *out = malloc(n + 1);
            if (*out) {
                memcpy(*out, text, n);
                *size = (unsigned int)n;
            } else
                rc = -1;
        }
    }
    if (plain)
        OH_UdsPlainText_Destroy(plain);
    if (html)
        OH_UdsHtml_Destroy(html);
    return rc;
}
int OHAbility_ClipboardNative_Add(OHAbility_ClipboardNative *c, const char *type,
                                  const unsigned char *bytes, unsigned int count) {
    if (!c || !c->write || c->committed || !c->count || !type || !*type || strlen(type) > 1024 ||
        (count && !bytes) || count > 64 * 1024 * 1024 - c->total_bytes)
        return -1;
    int types = OHAbility_ClipboardNative_TypeCount(c, (int)c->count - 1);
    if (types < 0 || types >= 512)
        return -1;
    OH_UdmfRecord *r = c->records[c->count - 1];
    int rc = -1;
    if (!strcmp(type, "general.plain-text") || !strcmp(type, "general.html")) {
        if (count && memchr(bytes, 0, count))
            return -1;
        char *text = malloc((size_t)count + 1);
        if (!text)
            return -1;
        if (count)
            memcpy(text, bytes, count);
        text[count] = 0;
        if (!strcmp(type, "general.plain-text")) {
            OH_UdsPlainText *v = OH_UdsPlainText_Create();
            if (v) {
                rc = OH_UdsPlainText_SetContent(v, text);
                if (!rc)
                    rc = OH_UdmfRecord_AddPlainText(r, v);
                OH_UdsPlainText_Destroy(v);
            }
        } else {
            OH_UdsHtml *v = OH_UdsHtml_Create();
            if (v) {
                rc = OH_UdsHtml_SetContent(v, text);
                if (!rc)
                    rc = OH_UdmfRecord_AddHtml(r, v);
                OH_UdsHtml_Destroy(v);
            }
        }
        free(text);
    } else if (bytes && count)
        rc = OH_UdmfRecord_AddGeneralEntry(r, type, (unsigned char *)bytes, count);
    if (!rc)
        c->total_bytes += count;
    return rc;
}
int OHAbility_ClipboardNative_Commit(OHAbility_ClipboardNative *c) {
    if (!c || !c->write || c->committed)
        return -1;
    /* A partial record append cannot be retried without duplicating records. */
    c->committed = 1;
    if (!c->count)
        return OH_Pasteboard_ClearData(c->board);
    for (unsigned int i = 0; i < c->count; i++) {
        int rc = OH_UdmfData_AddRecord(c->data, c->records[i]);
        if (rc)
            return rc;
    }
    return OH_Pasteboard_SetData(c->board, c->data);
}

struct OHAbility_ClipboardNativeObserver {
    OH_Pasteboard *board;
    OH_PasteboardObserver *observer;
    void (*changed)(void *);
    void *userdata;
    int context_owned;
};
static void clipboard_finalize(void *context) { free(context); }
static void clipboard_changed(void *context, Pasteboard_NotifyType type) {
    (void)type;
    OHAbility_ClipboardNativeObserver *o = context;
    if (o && o->changed)
        o->changed(o->userdata);
}
OHAbility_ClipboardNativeObserver *OHAbility_ClipboardNative_Observe(void (*changed)(void *),
                                                                     void *userdata, int *status) {
    if (!status || !changed)
        return NULL;
    *status = -1;
    OHAbility_ClipboardNativeObserver *o = calloc(1, sizeof(*o));
    if (!o)
        return NULL;
    o->board = OH_Pasteboard_Create();
    o->observer = OH_PasteboardObserver_Create();
    o->changed = changed;
    o->userdata = userdata;
    if (!o->board || !o->observer) {
        OHAbility_ClipboardNative_Unobserve(o);
        return NULL;
    }
    *status = OH_PasteboardObserver_SetData(o->observer, o, clipboard_changed, clipboard_finalize);
    if (!*status)
        o->context_owned = 1;
    if (!*status)
        *status = OH_Pasteboard_Subscribe(o->board, NOTIFY_LOCAL_DATA_CHANGE, o->observer);
    if (*status) {
        OHAbility_ClipboardNative_Unobserve(o);
        return NULL;
    }
    return o;
}
void OHAbility_ClipboardNative_Unobserve(OHAbility_ClipboardNativeObserver *o) {
    if (!o)
        return;
    OH_Pasteboard *board = o->board;
    OH_PasteboardObserver *observer = o->observer;
    int owned = o->context_owned;
    if (board && observer)
        OH_Pasteboard_Unsubscribe(board, NOTIFY_LOCAL_DATA_CHANGE, observer);
    if (observer)
        OH_PasteboardObserver_Destroy(observer); /* Finalizes owned context. */
    if (board)
        OH_Pasteboard_Destroy(board);
    if (!owned)
        free(o);
}
