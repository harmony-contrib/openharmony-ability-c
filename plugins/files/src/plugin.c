/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_files.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_FileDialogFilter;
static const OC_Type oc_FileDialogOptions;
static const OC_Type oc_FileDialogResponse;
static const OC_Type oc_FileIconRequest;
static const OC_Type oc_FileIconResponse;
static const OC_Type oc_TrashItemRequest;
static const OC_Type oc_TrashItemResponse;
static const OC_Type oc_list_VecFileDialogFilter = {OC_LIST, sizeof(OHAbility_FileDialogFilterList),
                                                    NULL, 0, &oc_FileDialogFilter};
static const OC_Field fields_FileDialogFilter[] = {
    {"name", offsetof(OHAbility_FileDialogFilter, name),
     offsetof(OHAbility_FileDialogFilter, has_name), &oc_string},
    {"pattern", offsetof(OHAbility_FileDialogFilter, pattern),
     offsetof(OHAbility_FileDialogFilter, has_pattern), &oc_string},
};
static const OC_Type oc_FileDialogFilter = {OC_OBJECT, sizeof(OHAbility_FileDialogFilter),
                                            fields_FileDialogFilter, 2, NULL};
OHAbility_FileDialogFilter *
OHAbility_FileDialogFilter_Clone(const OHAbility_FileDialogFilter *value) {
    return oc_clone(&oc_FileDialogFilter, value);
}
void OHAbility_FileDialogFilter_Clear(OHAbility_FileDialogFilter *value) {
    oc_clear(&oc_FileDialogFilter, value);
}
void OHAbility_FileDialogFilter_Destroy(OHAbility_FileDialogFilter *value) {
    oc_destroy(&oc_FileDialogFilter, value);
}
static const OC_Field fields_FileDialogOptions[] = {
    {"dialogType", offsetof(OHAbility_FileDialogOptions, dialog_type), OC_REQUIRED, &oc_string},
    {"allowMany", offsetof(OHAbility_FileDialogOptions, allow_many), OC_REQUIRED, &oc_bool},
    {"defaultLocation", offsetof(OHAbility_FileDialogOptions, default_location),
     offsetof(OHAbility_FileDialogOptions, has_default_location), &oc_string},
    {"suggestedName", offsetof(OHAbility_FileDialogOptions, suggested_name),
     offsetof(OHAbility_FileDialogOptions, has_suggested_name), &oc_string},
    {"filters", offsetof(OHAbility_FileDialogOptions, filters), OC_REQUIRED,
     &oc_list_VecFileDialogFilter},
    {"parentWindowId", offsetof(OHAbility_FileDialogOptions, parent_window_id),
     offsetof(OHAbility_FileDialogOptions, has_parent_window_id), &oc_i64},
};
static const OC_Type oc_FileDialogOptions = {OC_OBJECT, sizeof(OHAbility_FileDialogOptions),
                                             fields_FileDialogOptions, 6, NULL};
OHAbility_FileDialogOptions *
OHAbility_FileDialogOptions_Clone(const OHAbility_FileDialogOptions *value) {
    return oc_clone(&oc_FileDialogOptions, value);
}
void OHAbility_FileDialogOptions_Clear(OHAbility_FileDialogOptions *value) {
    oc_clear(&oc_FileDialogOptions, value);
}
void OHAbility_FileDialogOptions_Destroy(OHAbility_FileDialogOptions *value) {
    oc_destroy(&oc_FileDialogOptions, value);
}
static const OC_Field fields_FileDialogResponse[] = {
    {"files", offsetof(OHAbility_FileDialogResponse, files), OC_REQUIRED, &oc_strings},
    {"filter", offsetof(OHAbility_FileDialogResponse, filter), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_FileDialogResponse = {OC_OBJECT, sizeof(OHAbility_FileDialogResponse),
                                              fields_FileDialogResponse, 2, NULL};
OHAbility_FileDialogResponse *
OHAbility_FileDialogResponse_Clone(const OHAbility_FileDialogResponse *value) {
    return oc_clone(&oc_FileDialogResponse, value);
}
void OHAbility_FileDialogResponse_Clear(OHAbility_FileDialogResponse *value) {
    oc_clear(&oc_FileDialogResponse, value);
}
void OHAbility_FileDialogResponse_Destroy(OHAbility_FileDialogResponse *value) {
    oc_destroy(&oc_FileDialogResponse, value);
}
static const OC_Field fields_FileIconRequest[] = {
    {"path", offsetof(OHAbility_FileIconRequest, path),
     offsetof(OHAbility_FileIconRequest, has_path), &oc_string},
    {"extension", offsetof(OHAbility_FileIconRequest, extension),
     offsetof(OHAbility_FileIconRequest, has_extension), &oc_string},
    {"sizePx", offsetof(OHAbility_FileIconRequest, size_px), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_FileIconRequest = {OC_OBJECT, sizeof(OHAbility_FileIconRequest),
                                           fields_FileIconRequest, 3, NULL};
OHAbility_FileIconRequest *OHAbility_FileIconRequest_Clone(const OHAbility_FileIconRequest *value) {
    return oc_clone(&oc_FileIconRequest, value);
}
void OHAbility_FileIconRequest_Clear(OHAbility_FileIconRequest *value) {
    oc_clear(&oc_FileIconRequest, value);
}
void OHAbility_FileIconRequest_Destroy(OHAbility_FileIconRequest *value) {
    oc_destroy(&oc_FileIconRequest, value);
}
static const OC_Field fields_FileIconResponse[] = {
    {"pngBase64", offsetof(OHAbility_FileIconResponse, png_base64), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_FileIconResponse = {OC_OBJECT, sizeof(OHAbility_FileIconResponse),
                                            fields_FileIconResponse, 1, NULL};
OHAbility_FileIconResponse *
OHAbility_FileIconResponse_Clone(const OHAbility_FileIconResponse *value) {
    return oc_clone(&oc_FileIconResponse, value);
}
void OHAbility_FileIconResponse_Clear(OHAbility_FileIconResponse *value) {
    oc_clear(&oc_FileIconResponse, value);
}
void OHAbility_FileIconResponse_Destroy(OHAbility_FileIconResponse *value) {
    oc_destroy(&oc_FileIconResponse, value);
}
static const OC_Field fields_TrashItemRequest[] = {
    {"path", offsetof(OHAbility_TrashItemRequest, path), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_TrashItemRequest = {OC_OBJECT, sizeof(OHAbility_TrashItemRequest),
                                            fields_TrashItemRequest, 1, NULL};
OHAbility_TrashItemRequest *
OHAbility_TrashItemRequest_Clone(const OHAbility_TrashItemRequest *value) {
    return oc_clone(&oc_TrashItemRequest, value);
}
void OHAbility_TrashItemRequest_Clear(OHAbility_TrashItemRequest *value) {
    oc_clear(&oc_TrashItemRequest, value);
}
void OHAbility_TrashItemRequest_Destroy(OHAbility_TrashItemRequest *value) {
    oc_destroy(&oc_TrashItemRequest, value);
}
static const OC_Field fields_TrashItemResponse[] = {
    {"trashedUri", offsetof(OHAbility_TrashItemResponse, trashed_uri), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_TrashItemResponse = {OC_OBJECT, sizeof(OHAbility_TrashItemResponse),
                                             fields_TrashItemResponse, 1, NULL};
OHAbility_TrashItemResponse *
OHAbility_TrashItemResponse_Clone(const OHAbility_TrashItemResponse *value) {
    return oc_clone(&oc_TrashItemResponse, value);
}
void OHAbility_TrashItemResponse_Clear(OHAbility_TrashItemResponse *value) {
    oc_clear(&oc_TrashItemResponse, value);
}
void OHAbility_TrashItemResponse_Destroy(OHAbility_TrashItemResponse *value) {
    oc_destroy(&oc_TrashItemResponse, value);
}
typedef struct {
    OHAbility_FileDialogResponse_Completion fn;
    void *data;
} Completion_FileDialogResponse;
static void completed_FileDialogResponse(int status, const void *value, const char *error,
                                         void *data) {
    Completion_FileDialogResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_FileIconResponse_Completion fn;
    void *data;
} Completion_FileIconResponse;
static void completed_FileIconResponse(int status, const void *value, const char *error,
                                       void *data) {
    Completion_FileIconResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_TrashItemResponse_Completion fn;
    void *data;
} Completion_TrashItemResponse;
static void completed_TrashItemResponse(int status, const void *value, const char *error,
                                        void *data) {
    Completion_TrashItemResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_FileDialog = {
    "ohos.files", "file-dialog", "ohos.files.DialogOptions", "ohos.files.DialogResponse"};
int OHAbility_Files_FileDialog(const OHAbility_FileDialogOptions *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_FileDialogResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FileDialogResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_FileDialog, &oc_FileDialogOptions, &oc_FileDialogResponse,
                          request, options, completed_FileDialogResponse, ctx, 300000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Files_FileDialogPromise(napi_env env,
                                             const OHAbility_FileDialogOptions *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_FileDialog, &oc_FileDialogOptions, request, options, 300000);
}
static const OHAbility_BridgeMethod method_GetFileIcon = {
    "ohos.files", "get-file-icon", "ohos.files.FileIconRequest", "ohos.files.FileIconResponse"};
int OHAbility_Files_GetFileIcon(const OHAbility_FileIconRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_FileIconResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FileIconResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetFileIcon, &oc_FileIconRequest, &oc_FileIconResponse, request,
                          options, completed_FileIconResponse, ctx, 30000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Files_GetFileIconPromise(napi_env env,
                                              const OHAbility_FileIconRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetFileIcon, &oc_FileIconRequest, request, options, 30000);
}
static const OHAbility_BridgeMethod method_TrashItem = {
    "ohos.files", "trash-item", "ohos.files.TrashItemRequest", "ohos.files.TrashItemResponse"};
int OHAbility_Files_TrashItem(const OHAbility_TrashItemRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_TrashItemResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_TrashItemResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_TrashItem, &oc_TrashItemRequest, &oc_TrashItemResponse, request,
                          options, completed_TrashItemResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Files_TrashItemPromise(napi_env env, const OHAbility_TrashItemRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_TrashItem, &oc_TrashItemRequest, request, options, 0);
}
static OHAbility_Files_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Files_RegisterPlugin(const OHAbility_Files_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.files", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
