/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_clipboard.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_ClipboardMimeContent;
static const OC_Type oc_ClipboardReadContentResponse;
static const OC_Type oc_ClipboardReadMimeResponse;
static const OC_Type oc_ClipboardRecord;
static const OC_Type oc_list_VecClipboardMimeContent = {
    OC_LIST, sizeof(OHAbility_ClipboardMimeContentList), NULL, 0, &oc_ClipboardMimeContent};
static const OC_Field fields_ClipboardMimeContent[] = {
    {"mime", offsetof(OHAbility_ClipboardMimeContent, mime), OC_REQUIRED, &oc_string},
    {"data", offsetof(OHAbility_ClipboardMimeContent, data), OC_REQUIRED, &oc_bytes},
};
static const OC_Type oc_ClipboardMimeContent = {OC_OBJECT, sizeof(OHAbility_ClipboardMimeContent),
                                                fields_ClipboardMimeContent, 2, NULL};
OHAbility_ClipboardMimeContent *
OHAbility_ClipboardMimeContent_Clone(const OHAbility_ClipboardMimeContent *value) {
    return oc_clone(&oc_ClipboardMimeContent, value);
}
void OHAbility_ClipboardMimeContent_Clear(OHAbility_ClipboardMimeContent *value) {
    oc_clear(&oc_ClipboardMimeContent, value);
}
void OHAbility_ClipboardMimeContent_Destroy(OHAbility_ClipboardMimeContent *value) {
    oc_destroy(&oc_ClipboardMimeContent, value);
}
static const OC_Field fields_ClipboardReadContentResponse[] = {
    {"text", offsetof(OHAbility_ClipboardReadContentResponse, text),
     offsetof(OHAbility_ClipboardReadContentResponse, has_text), &oc_string},
    {"png", offsetof(OHAbility_ClipboardReadContentResponse, png),
     offsetof(OHAbility_ClipboardReadContentResponse, has_png), &oc_bytes},
    {"uris", offsetof(OHAbility_ClipboardReadContentResponse, uris), OC_REQUIRED, &oc_strings},
};
static const OC_Type oc_ClipboardReadContentResponse = {
    OC_OBJECT, sizeof(OHAbility_ClipboardReadContentResponse), fields_ClipboardReadContentResponse,
    3, NULL};
OHAbility_ClipboardReadContentResponse *
OHAbility_ClipboardReadContentResponse_Clone(const OHAbility_ClipboardReadContentResponse *value) {
    return oc_clone(&oc_ClipboardReadContentResponse, value);
}
void OHAbility_ClipboardReadContentResponse_Clear(OHAbility_ClipboardReadContentResponse *value) {
    oc_clear(&oc_ClipboardReadContentResponse, value);
}
void OHAbility_ClipboardReadContentResponse_Destroy(OHAbility_ClipboardReadContentResponse *value) {
    oc_destroy(&oc_ClipboardReadContentResponse, value);
}
static const OC_Field fields_ClipboardReadMimeResponse[] = {
    {"contents", offsetof(OHAbility_ClipboardReadMimeResponse, contents), OC_REQUIRED,
     &oc_list_VecClipboardMimeContent},
    {"available", offsetof(OHAbility_ClipboardReadMimeResponse, available), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_ClipboardReadMimeResponse = {OC_OBJECT,
                                                     sizeof(OHAbility_ClipboardReadMimeResponse),
                                                     fields_ClipboardReadMimeResponse, 2, NULL};
OHAbility_ClipboardReadMimeResponse *
OHAbility_ClipboardReadMimeResponse_Clone(const OHAbility_ClipboardReadMimeResponse *value) {
    return oc_clone(&oc_ClipboardReadMimeResponse, value);
}
void OHAbility_ClipboardReadMimeResponse_Clear(OHAbility_ClipboardReadMimeResponse *value) {
    oc_clear(&oc_ClipboardReadMimeResponse, value);
}
void OHAbility_ClipboardReadMimeResponse_Destroy(OHAbility_ClipboardReadMimeResponse *value) {
    oc_destroy(&oc_ClipboardReadMimeResponse, value);
}
static const OC_Field fields_ClipboardRecord[] = {
    {"text", offsetof(OHAbility_ClipboardRecord, text),
     offsetof(OHAbility_ClipboardRecord, has_text), &oc_string},
    {"metadata", offsetof(OHAbility_ClipboardRecord, metadata),
     offsetof(OHAbility_ClipboardRecord, has_metadata), &oc_string},
    {"encodedImage", offsetof(OHAbility_ClipboardRecord, encoded_image),
     offsetof(OHAbility_ClipboardRecord, has_encoded_image), &oc_bytes},
    {"uri", offsetof(OHAbility_ClipboardRecord, uri), offsetof(OHAbility_ClipboardRecord, has_uri),
     &oc_string},
};
static const OC_Type oc_ClipboardRecord = {OC_OBJECT, sizeof(OHAbility_ClipboardRecord),
                                           fields_ClipboardRecord, 4, NULL};
OHAbility_ClipboardRecord *OHAbility_ClipboardRecord_Clone(const OHAbility_ClipboardRecord *value) {
    return oc_clone(&oc_ClipboardRecord, value);
}
void OHAbility_ClipboardRecord_Clear(OHAbility_ClipboardRecord *value) {
    oc_clear(&oc_ClipboardRecord, value);
}
void OHAbility_ClipboardRecord_Destroy(OHAbility_ClipboardRecord *value) {
    oc_destroy(&oc_ClipboardRecord, value);
}
static OHAbility_Clipboard_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Clipboard_RegisterPlugin(const OHAbility_Clipboard_Handlers *callbacks,
                                       void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.clipboard", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
