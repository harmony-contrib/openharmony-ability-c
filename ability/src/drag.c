/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
_Static_assert(sizeof(((OHAbility_Event *)0)->data.drag) <=
                   sizeof(((OHAbility_Event *)0)->data.input_touch),
               "drag position extension must preserve the event union size");
#ifdef __OHOS__
#include <arkui/drag_and_drop.h>
#include <database/udmf/udmf.h>
#include <database/udmf/uds.h>

static bool drop_enabled;
static int32_t drop_operation;
static ArkUI_NativeNodeAPI_1 *drag_api;
static const ArkUI_NodeEventType drag_types[] = {
    NODE_ON_DRAG_ENTER, NODE_ON_DRAG_MOVE, NODE_ON_DRAG_LEAVE, NODE_ON_DROP, NODE_ON_DRAG_END};
static struct {
    ArkUI_DragAction *action;
    OH_UdmfData *data;
    OH_UdmfRecord **records;
    size_t count;
    OH_PixelmapNative *preview;
    bool finished;
} source;
static pthread_mutex_t drag_lock = PTHREAD_MUTEX_INITIALIZER;
static uintptr_t drag_generation;
static ArkUI_NodeHandle source_node;
static uint32_t source_window_id;

static int drag_node(ArkUI_NodeHandle *node) {
    oh_state_lock();
    bool main = g_oh_state.env && pthread_equal(g_oh_state.bindings_thread, pthread_self());
    *node = g_oh_state.mounted_node;
    oh_state_unlock();
    if (!main)
        return OH_ABILITY_ERROR_MAIN_THREAD;
    return *node ? 0 : OH_ABILITY_ERROR_NOT_READY;
}

static void source_clear(void) {
    pthread_mutex_lock(&drag_lock);
    ++drag_generation;
    source_node = NULL;
    source_window_id = 0;
    pthread_mutex_unlock(&drag_lock);
    if (source.action) {
        OH_ArkUI_DragAction_UnregisterStatusListener(source.action);
        OH_ArkUI_DragAction_Dispose(source.action);
    }
    if (source.preview)
        OH_PixelmapNative_Release(source.preview);
    if (source.data)
        OH_UdmfData_Destroy(source.data);
    for (size_t i = 0; i < source.count; ++i)
        OH_UdmfRecord_Destroy(source.records[i]);
    free(source.records);
    pthread_mutex_lock(&drag_lock);
    memset(&source, 0, sizeof(source));
    pthread_mutex_unlock(&drag_lock);
}

static int append_text(char **dest, const char *text) {
    if (!text || !*text)
        return 0;
    size_t a = *dest ? strlen(*dest) : 0, b = strlen(text);
    if (b > 16 * 1024 * 1024 || a > 16 * 1024 * 1024 - b)
        return -1;
    char *next = realloc(*dest, a + b + 2);
    if (!next)
        return -1;
    if (a)
        next[a++] = '\n';
    memcpy(next + a, text, b + 1);
    *dest = next;
    return 0;
}

static void drag_payload(ArkUI_DragEvent *drag, OHAbility_Event *event) {
    OH_UdmfData *data = OH_UdmfData_Create();
    OH_UdsPlainText *plain = OH_UdsPlainText_Create();
    OH_UdsFileUri *file = OH_UdsFileUri_Create();
    OH_UdsHyperlink *link = OH_UdsHyperlink_Create();
    char *text = NULL, *uris = NULL;
    OHAbility_DragEntry *entries = calloc(OH_ABILITY_DRAG_MAX_ENTRIES, sizeof(*entries));
    size_t entry_count = 0, total = 0;
    if (data && plain && file && !OH_ArkUI_DragEvent_GetUdmfData(drag, data)) {
        unsigned int count = 0;
        OH_UdmfRecord **records = OH_UdmfData_GetRecords(data, &count);
        if (records && count <= OH_ABILITY_DRAG_MAX_ITEMS) {
            for (unsigned int i = 0; i < count; ++i) {
                unsigned int type_count = 0;
                char **types = OH_UdmfRecord_GetTypes(records[i], &type_count);
                bool raw_uris = false;
                for (unsigned int k = 0; types && k < type_count && k < 128; ++k)
                    if (types[k] && !strcmp(types[k], "text/uri-list"))
                        raw_uris = true;
                for (unsigned int j = 0; entries && types && j < type_count && j < 128 &&
                                         entry_count < OH_ABILITY_DRAG_MAX_ENTRIES;
                     ++j) {
                    if (!types[j] || !*types[j] || strlen(types[j]) > 255 ||
                        strpbrk(types[j], "\r\n"))
                        continue;
                    /* A raw URI list preserves multiple URLs and comments. Prefer it
                     * over the typed single-URI alias on this same record. */
                    if (raw_uris && (!strcmp(types[j], "general.file-uri") ||
                                     !strcmp(types[j], "general.hyperlink")))
                        continue;
                    unsigned char *bytes = NULL;
                    unsigned int length = 0;
                    OH_UdsHtml *html = NULL;
                    if (!strcmp(types[j], "general.plain-text")) {
                        if (OH_UdmfRecord_GetPlainText(records[i], plain))
                            continue;
                        bytes = (unsigned char *)OH_UdsPlainText_GetContent(plain);
                        length = bytes ? (unsigned int)strlen((char *)bytes) : 0;
                    } else if (!strcmp(types[j], "general.file-uri")) {
                        if (OH_UdmfRecord_GetFileUri(records[i], file))
                            continue;
                        bytes = (unsigned char *)OH_UdsFileUri_GetFileUri(file);
                        if (!bytes || strncmp((char *)bytes, "file://", 7) ||
                            strpbrk((char *)bytes, "\r\n"))
                            continue;
                        length = (unsigned int)strlen((char *)bytes);
                    } else if (!strcmp(types[j], "general.hyperlink")) {
                        if (!link || OH_UdmfRecord_GetHyperlink(records[i], link))
                            continue;
                        bytes = (unsigned char *)OH_UdsHyperlink_GetUrl(link);
                        if (!bytes || strpbrk((char *)bytes, "\r\n"))
                            continue;
                        length = (unsigned int)strlen((char *)bytes);
                    } else if (!strcmp(types[j], "general.html")) {
                        html = OH_UdsHtml_Create();
                        if (!html || OH_UdmfRecord_GetHtml(records[i], html)) {
                            if (html)
                                OH_UdsHtml_Destroy(html);
                            continue;
                        }
                        const char *content = OH_UdsHtml_GetContent(html);
                        bytes = (unsigned char *)content;
                        length = content ? (unsigned int)strlen(content) : 0;
                    } else if (OH_UdmfRecord_GetGeneralEntry(records[i], types[j], &bytes, &length))
                        continue;
                    if (length > 16 * 1024 * 1024 - total || (length && !bytes)) {
                        if (html)
                            OH_UdsHtml_Destroy(html);
                        continue;
                    }
                    char *type = oh_strdup(types[j]);
                    unsigned char *copy = malloc(length ? length : 1);
                    if (!type || !copy) {
                        free(type);
                        free(copy);
                        if (html)
                            OH_UdsHtml_Destroy(html);
                        continue;
                    }
                    if (length)
                        memcpy(copy, bytes, length);
                    if (html)
                        OH_UdsHtml_Destroy(html);
                    entries[entry_count++] = (OHAbility_DragEntry){type, copy, length, i};
                    total += length;
                }
                if (!OH_UdmfRecord_GetPlainText(records[i], plain) &&
                    append_text(&text, OH_UdsPlainText_GetContent(plain)))
                    break;
                if (!OH_UdmfRecord_GetFileUri(records[i], file)) {
                    const char *uri = OH_UdsFileUri_GetFileUri(file);
                    if (uri && !strncmp(uri, "file://", 7) && !strchr(uri, '\n') &&
                        !strchr(uri, '\r') && append_text(&uris, uri))
                        break;
                }
            }
        }
    }
    if (link)
        OH_UdsHyperlink_Destroy(link);
    if (plain)
        OH_UdsPlainText_Destroy(plain);
    if (file)
        OH_UdsFileUri_Destroy(file);
    if (data)
        OH_UdmfData_Destroy(data);
    event->data.drag.entries = entries;
    event->data.drag.entry_count = entry_count;
    event->data.drag.text = text;
    event->data.drag.uris_newline = uris;
}

static void post_drag(ArkUI_DragEvent *drag, OHAbility_EventKind kind, uint32_t window_id) {
    if (!drag)
        return;
    OHAbility_Event event = {.kind = kind, .window_id = window_id};
    event.data.drag.x = OH_ArkUI_DragEvent_GetTouchPointXToWindow(drag);
    event.data.drag.y = OH_ArkUI_DragEvent_GetTouchPointYToWindow(drag);
    ArkUI_NodeHandle node = OHAbility_GetMountedNodeFor(window_id);
    ArkUI_IntOffset offset = {0};
    if (node && OH_ArkUI_NodeUtils_GetPositionWithTranslateInWindow(node, &offset) == 0) {
        event.data.drag.local_x = event.data.drag.x - offset.x;
        event.data.drag.local_y = event.data.drag.y - offset.y;
        event.data.drag.position_flags |= 1;
    }
    if (__builtin_available(ohos 20.0.0, *)) {
        event.data.drag.global_x = OH_ArkUI_DragEvent_GetTouchPointXToGlobalDisplay(drag);
        event.data.drag.global_y = OH_ArkUI_DragEvent_GetTouchPointYToGlobalDisplay(drag);
        event.data.drag.position_flags |= 2;
    }
    ArkUI_DropOperation operation = ARKUI_DROP_OPERATION_COPY;
    ArkUI_DragResult result = ARKUI_DRAG_RESULT_FAILED;
    OH_ArkUI_DragEvent_GetDropOperation(drag, &operation);
    OH_ArkUI_DragEvent_GetDragResult(drag, &result);
    event.data.drag.operation = operation;
    event.data.drag.result = result;
    if (kind == OH_ABILITY_EVENT_DRAG_ENTER || kind == OH_ABILITY_EVENT_DRAG_DROP)
        drag_payload(drag, &event);
    int rc = oh_event_post(&event);
    if (kind == OH_ABILITY_EVENT_DRAG_DROP)
        OH_ArkUI_DragEvent_SetDragResult(drag, rc ? ARKUI_DRAG_RESULT_FAILED
                                                  : ARKUI_DRAG_RESULT_SUCCESSFUL);
    oh_event_free_strings(&event);
}

static void drag_event(ArkUI_NodeEvent *event) {
    uint32_t window_id;
    if (!oh_find_mount_by_node(OH_ArkUI_NodeEvent_GetNodeHandle(event), &window_id))
        return;
    ArkUI_NodeEventType type = OH_ArkUI_NodeEvent_GetEventType(event);
    ArkUI_DragEvent *drag = OH_ArkUI_NodeEvent_GetDragEvent(event);
    if (!drag)
        return;
    for (size_t i = 0; i < sizeof(drag_types) / sizeof(drag_types[0]); ++i) {
        if (type != drag_types[i])
            continue;
        if (type == NODE_ON_DRAG_END) {
            if (!source.action)
                post_drag(drag, OH_ABILITY_EVENT_DRAG_END, window_id);
        } else if (drop_enabled) {
            OH_ArkUI_DragEvent_SetSuggestedDropOperation(drag, (ArkUI_DropOperation)drop_operation);
            post_drag(drag, (OHAbility_EventKind)(OH_ABILITY_EVENT_DRAG_ENTER + i), window_id);
        }
        return;
    }
}

static void drag_status(ArkUI_DragAndDropInfo *info, void *generation) {
    if (OH_ArkUI_DragAndDropInfo_GetDragStatus(info) != ARKUI_DRAG_STATUS_ENDED)
        return;
    pthread_mutex_lock(&drag_lock);
    bool current = (uintptr_t)generation == drag_generation && !source.finished;
    ArkUI_NodeHandle node = source_node;
    uint32_t window_id = source_window_id;
    if (current)
        source.finished = true;
    pthread_mutex_unlock(&drag_lock);
    /* A retired listener cannot complete a later drag, even if ArkUI reuses
     * the mounted node's address. No caller-owned memory reaches this callback. */
    if (current && node && node == OHAbility_GetMountedNodeFor(window_id))
        post_drag(OH_ArkUI_DragAndDropInfo_GetDragEvent(info), OH_ABILITY_EVENT_DRAG_END,
                  window_id);
}

int oh_drag_attach(ArkUI_NodeHandle node, ArkUI_NativeNodeAPI_1 *api) {
    drag_api = api;
    int rc = api->addNodeEventReceiver(node, drag_event);
    if (rc)
        return OH_ABILITY_ERROR_BRIDGE;
    for (size_t i = 0; i < sizeof(drag_types) / sizeof(drag_types[0]); ++i) {
        if (api->registerNodeEvent(node, drag_types[i], 0, NULL)) {
            while (i)
                api->unregisterNodeEvent(node, drag_types[--i]);
            api->removeNodeEventReceiver(node, drag_event);
            return OH_ABILITY_ERROR_BRIDGE;
        }
    }
    rc = drop_enabled ? OH_ArkUI_AllowNodeAllDropDataTypes(node)
                      : OH_ArkUI_DisallowNodeAnyDropDataTypes(node);
    if (rc) {
        oh_drag_detach(node);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    return 0;
}
void oh_drag_detach(ArkUI_NodeHandle node) {
    if (drag_api) {
        for (size_t i = 0; i < sizeof(drag_types) / sizeof(drag_types[0]); ++i)
            drag_api->unregisterNodeEvent(node, drag_types[i]);
        drag_api->removeNodeEventReceiver(node, drag_event);
    }
    if (node == source_node)
        source_clear();
    if (node == OHAbility_GetMountedNode()) {
        drop_enabled = false;
        drop_operation = 0;
    }
}
#endif

int OHAbility_SetDropEnabled(bool enabled) {
#ifdef __OHOS__
    ArkUI_NodeHandle node;
    int rc = drag_node(&node);
    if (rc && rc != OH_ABILITY_ERROR_NOT_READY)
        return rc;
    // Snapshot under the state lock; never hold it across ArkUI calls.
    ArkUI_NodeHandle nodes[OHABILITY_MAX_WINDOWS + 1];
    size_t count = 0;
    oh_state_lock();
    if (g_oh_state.mounted_node)
        nodes[count++] = g_oh_state.mounted_node;
    for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
        if (g_oh_state.sub_mounts[i].in_use && g_oh_state.sub_mounts[i].node)
            nodes[count++] = g_oh_state.sub_mounts[i].node;
    }
    oh_state_unlock();
    bool failed = false;
    for (size_t i = 0; i < count; ++i) {
        rc = enabled ? OH_ArkUI_AllowNodeAllDropDataTypes(nodes[i])
                     : OH_ArkUI_DisallowNodeAnyDropDataTypes(nodes[i]);
        failed |= rc != 0;
    }
    if (failed)
        return OH_ABILITY_ERROR_BRIDGE;
    drop_enabled = enabled;
    return 0;
#else
    (void)enabled;
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}
int OHAbility_SetDropOperation(int32_t operation) {
    if (operation != 0 && operation != 1)
        return OH_ABILITY_ERROR_INVALID_ARG;
#ifdef __OHOS__
    ArkUI_NodeHandle node;
    int rc = drag_node(&node);
    if (rc)
        return rc;
    drop_operation = operation;
    return 0;
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}

static int validate_drag(const OHAbility_DragData *data, size_t custom_count) {
    if (!data ||
        ((!data->text || !*data->text) && (!data->uris_newline || !*data->uris_newline) &&
         !custom_count) ||
        data->pointer_id < 0 || !isfinite(data->preview_touch_x) ||
        !isfinite(data->preview_touch_y))
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (data->text && strlen(data->text) > 16 * 1024 * 1024)
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (data->uris_newline) {
        size_t count = 0;
        const char *p = data->uris_newline;
        while (*p) {
            const char *end = strchr(p, '\n');
            size_t n = end ? (size_t)(end - p) : strlen(p);
            if (n <= 7 || n > 65536 || strncmp(p, "file://", 7) || memchr(p, '\r', n) ||
                ++count > 1024)
                return OH_ABILITY_ERROR_INVALID_ARG;
            p += n + (end != NULL);
        }
    }
    if (data->preview_rgba) {
        if (!data->preview_width || !data->preview_height || data->preview_width > 8192 ||
            data->preview_height > 8192)
            return OH_ABILITY_ERROR_INVALID_ARG;
    } else if (data->preview_width || data->preview_height)
        return OH_ABILITY_ERROR_INVALID_ARG;
    return 0;
}

int OHAbility_StartDrag(const OHAbility_DragData *data) {
    return OHAbility_StartDragWithEntries(0, data, NULL, 0);
}
int OHAbility_StartDragWithEntries(uint32_t window_id, const OHAbility_DragData *data,
                                   const OHAbility_DragEntry *entries, size_t count) {
    int rc = validate_drag(data, count);
    if (count > OH_ABILITY_DRAG_MAX_ENTRIES || (count && !entries))
        return OH_ABILITY_ERROR_INVALID_ARG;
    size_t total = 0;
    bool has_text = false, has_uris = false;
    for (size_t i = 0; i < count; ++i) {
        if (!entries[i].type || !*entries[i].type || strlen(entries[i].type) > 255 ||
            (entries[i].length && !entries[i].data) ||
            entries[i].length > 16 * 1024 * 1024 - total ||
            entries[i].item >= OH_ABILITY_DRAG_MAX_ITEMS || strpbrk(entries[i].type, "\r\n"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        const char *type = entries[i].type;
        bool typed_text = !strcmp(type, "general.plain-text") || !strcmp(type, "general.html") ||
                          !strcmp(type, "general.file-uri") || !strcmp(type, "general.hyperlink");
        if (typed_text && entries[i].length && memchr(entries[i].data, 0, entries[i].length))
            return OH_ABILITY_ERROR_INVALID_ARG;
        if (!strcmp(type, "general.file-uri") &&
            (entries[i].length <= 7 || memcmp(entries[i].data, "file://", 7) ||
             memchr(entries[i].data, '\r', entries[i].length) ||
             memchr(entries[i].data, '\n', entries[i].length)))
            return OH_ABILITY_ERROR_INVALID_ARG;
        has_text |= !strcmp(type, "general.plain-text");
        has_uris |= !strcmp(type, "general.file-uri") || !strcmp(type, "text/uri-list");
        for (size_t j = 0; j < i; ++j)
            if (entries[j].item == entries[i].item && !strcmp(entries[j].type, type))
                return OH_ABILITY_ERROR_INVALID_ARG;
        total += entries[i].length;
    }
    if (rc)
        return rc;
    (void)has_text;
    (void)has_uris;
#ifdef __OHOS__
    ArkUI_NodeHandle node;
    rc = drag_node(&node);
    if (rc)
        return rc;
    node = OHAbility_GetMountedNodeFor(window_id);
    if (!node)
        return OH_ABILITY_ERROR_NOT_READY;
    pthread_mutex_lock(&drag_lock);
    bool busy = source.action && !source.finished;
    pthread_mutex_unlock(&drag_lock);
    if (busy)
        return OH_ABILITY_ERROR_DUPLICATE;
    /* Retain the finished action until outside its callback, then recycle it. */
    source_clear();
    source.data = OH_UdmfData_Create();
    source.action = OH_ArkUI_CreateDragActionWithNode(node);
    source.records = calloc(1025 + count, sizeof(*source.records));
    if (!source.data || !source.action || !source.records)
        goto fail;
    if (!has_text && data->text && *data->text) {
        OH_UdsPlainText *plain = OH_UdsPlainText_Create();
        OH_UdmfRecord *record = OH_UdmfRecord_Create();
        if (record)
            source.records[source.count++] = record;
        rc = !plain || !record;
        if (!rc)
            rc = OH_UdsPlainText_SetContent(plain, data->text);
        if (!rc)
            rc = OH_UdmfRecord_AddPlainText(record, plain);
        if (!rc)
            rc = OH_UdmfData_AddRecord(source.data, record);
        if (plain)
            OH_UdsPlainText_Destroy(plain);
        if (rc)
            goto fail;
    }
    const char *p = !has_uris && data->uris_newline ? data->uris_newline : "";
    while (*p) {
        const char *end = strchr(p, '\n');
        size_t n = end ? (size_t)(end - p) : strlen(p);
        char *uri = malloc(n + 1);
        OH_UdsFileUri *file = OH_UdsFileUri_Create();
        OH_UdmfRecord *record = OH_UdmfRecord_Create();
        if (record)
            source.records[source.count++] = record;
        rc = !uri || !file || !record;
        if (!rc) {
            memcpy(uri, p, n);
            uri[n] = 0;
            rc = OH_UdsFileUri_SetFileUri(file, uri);
        }
        if (!rc)
            rc = OH_UdmfRecord_AddFileUri(record, file);
        if (!rc)
            rc = OH_UdmfData_AddRecord(source.data, record);
        free(uri);
        if (file)
            OH_UdsFileUri_Destroy(file);
        if (rc)
            goto fail;
        p += n + (end != NULL);
    }
    OH_UdmfRecord *custom[OH_ABILITY_DRAG_MAX_ITEMS] = {0};
    for (size_t i = 0; i < count; ++i) {
        uint32_t item = entries[i].item;
        if (!custom[item]) {
            custom[item] = OH_UdmfRecord_Create();
            if (!custom[item])
                goto fail;
            source.records[source.count++] = custom[item];
        }
        const char *type = entries[i].type;
        if (!strcmp(type, "general.html") || !strcmp(type, "general.plain-text") ||
            !strcmp(type, "general.file-uri") || !strcmp(type, "general.hyperlink")) {
            char *content = malloc(entries[i].length + 1);
            if (!content)
                goto fail;
            if (entries[i].length)
                memcpy(content, entries[i].data, entries[i].length);
            content[entries[i].length] = 0;
            if (!strcmp(type, "general.html")) {
                OH_UdsHtml *html = OH_UdsHtml_Create();
                rc = html ? OH_UdsHtml_SetContent(html, content) : -1;
                if (!rc)
                    rc = OH_UdmfRecord_AddHtml(custom[item], html);
                if (html)
                    OH_UdsHtml_Destroy(html);
            } else if (!strcmp(type, "general.plain-text")) {
                OH_UdsPlainText *plain = OH_UdsPlainText_Create();
                rc = plain ? OH_UdsPlainText_SetContent(plain, content) : -1;
                if (!rc)
                    rc = OH_UdmfRecord_AddPlainText(custom[item], plain);
                if (plain)
                    OH_UdsPlainText_Destroy(plain);
            } else if (!strcmp(type, "general.file-uri")) {
                OH_UdsFileUri *file = OH_UdsFileUri_Create();
                rc = file ? OH_UdsFileUri_SetFileUri(file, content) : -1;
                if (!rc)
                    rc = OH_UdmfRecord_AddFileUri(custom[item], file);
                if (file)
                    OH_UdsFileUri_Destroy(file);
            } else {
                OH_UdsHyperlink *link = OH_UdsHyperlink_Create();
                rc = link ? OH_UdsHyperlink_SetUrl(link, content) : -1;
                if (!rc)
                    rc = OH_UdmfRecord_AddHyperlink(custom[item], link);
                if (link)
                    OH_UdsHyperlink_Destroy(link);
            }
            free(content);
            if (rc)
                goto fail;
        } else if (OH_UdmfRecord_AddGeneralEntry(custom[item], type,
                                                 (unsigned char *)entries[i].data,
                                                 (unsigned int)entries[i].length))
            goto fail;
    }
    for (size_t i = 0; i < OH_ABILITY_DRAG_MAX_ITEMS; ++i) {
        if (custom[i] && OH_UdmfData_AddRecord(source.data, custom[i]))
            goto fail;
    }
    if (data->preview_rgba) {
        OH_Pixelmap_InitializationOptions *options = NULL;
        rc = OH_PixelmapInitializationOptions_Create(&options);
        if (!rc)
            rc = OH_PixelmapInitializationOptions_SetWidth(options, data->preview_width);
        if (!rc)
            rc = OH_PixelmapInitializationOptions_SetHeight(options, data->preview_height);
        if (!rc)
            rc = OH_PixelmapInitializationOptions_SetPixelFormat(options, PIXEL_FORMAT_RGBA_8888);
        if (!rc)
            rc =
                OH_PixelmapInitializationOptions_SetSrcPixelFormat(options, PIXEL_FORMAT_RGBA_8888);
        if (!rc)
            rc = OH_PixelmapNative_CreatePixelmap(
                (uint8_t *)data->preview_rgba,
                (size_t)data->preview_width * data->preview_height * 4, options, &source.preview);
        if (options)
            OH_PixelmapInitializationOptions_Release(options);
        if (!rc)
            rc = OH_ArkUI_DragAction_SetPixelMaps(source.action, &source.preview, 1);
        if (rc)
            goto fail;
    }
    pthread_mutex_lock(&drag_lock);
    source_node = node;
    (void)oh_find_mount_by_node(node, &source_window_id);
    uintptr_t generation = drag_generation;
    pthread_mutex_unlock(&drag_lock);
    if (OH_ArkUI_DragAction_SetData(source.action, source.data) ||
        OH_ArkUI_DragAction_SetPointerId(source.action, data->pointer_id) ||
        OH_ArkUI_DragAction_SetTouchPointX(source.action, data->preview_touch_x) ||
        OH_ArkUI_DragAction_SetTouchPointY(source.action, data->preview_touch_y) ||
        OH_ArkUI_DragAction_RegisterStatusListener(source.action, (void *)generation,
                                                   drag_status) ||
        OH_ArkUI_StartDrag(source.action))
        goto fail;
    return 0;
fail:
    source_clear();
    return OH_ABILITY_ERROR_BRIDGE;
#else
    (void)window_id;
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}
