/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_permission.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_PermissionRequestPayload;
static const OC_Type oc_PermissionResponsePayload;
static const OC_Field fields_PermissionRequestPayload[] = {
    {"permissions", offsetof(OHAbility_PermissionRequestPayload, permissions), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_PermissionRequestPayload = {OC_OBJECT,
                                                    sizeof(OHAbility_PermissionRequestPayload),
                                                    fields_PermissionRequestPayload, 1, NULL};
OHAbility_PermissionRequestPayload *
OHAbility_PermissionRequestPayload_Clone(const OHAbility_PermissionRequestPayload *value) {
    return oc_clone(&oc_PermissionRequestPayload, value);
}
void OHAbility_PermissionRequestPayload_Clear(OHAbility_PermissionRequestPayload *value) {
    oc_clear(&oc_PermissionRequestPayload, value);
}
void OHAbility_PermissionRequestPayload_Destroy(OHAbility_PermissionRequestPayload *value) {
    oc_destroy(&oc_PermissionRequestPayload, value);
}
static const OC_Field fields_PermissionResponsePayload[] = {
    {"codes", offsetof(OHAbility_PermissionResponsePayload, codes), OC_REQUIRED, &oc_i32s},
};
static const OC_Type oc_PermissionResponsePayload = {OC_OBJECT,
                                                     sizeof(OHAbility_PermissionResponsePayload),
                                                     fields_PermissionResponsePayload, 1, NULL};
OHAbility_PermissionResponsePayload *
OHAbility_PermissionResponsePayload_Clone(const OHAbility_PermissionResponsePayload *value) {
    return oc_clone(&oc_PermissionResponsePayload, value);
}
void OHAbility_PermissionResponsePayload_Clear(OHAbility_PermissionResponsePayload *value) {
    oc_clear(&oc_PermissionResponsePayload, value);
}
void OHAbility_PermissionResponsePayload_Destroy(OHAbility_PermissionResponsePayload *value) {
    oc_destroy(&oc_PermissionResponsePayload, value);
}
typedef struct {
    OHAbility_PermissionResponsePayload_Completion fn;
    void *data;
} Completion_PermissionResponsePayload;
static void completed_PermissionResponsePayload(int status, const void *value, const char *error,
                                                void *data) {
    Completion_PermissionResponsePayload *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Request = {"ohos.permission", "request",
                                                      "ohos.permission.PermissionRequest",
                                                      "ohos.permission.PermissionResponse"};
int OHAbility_Permission_Request(const OHAbility_PermissionRequestPayload *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_PermissionResponsePayload_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_PermissionResponsePayload *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Request, &oc_PermissionRequestPayload, &oc_PermissionResponsePayload,
                 request, options, completed_PermissionResponsePayload, ctx, 60000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Permission_RequestPromise(napi_env env,
                                               const OHAbility_PermissionRequestPayload *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Request, &oc_PermissionRequestPayload, request, options, 60000);
}
static OHAbility_Permission_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Permission_RegisterPlugin(const OHAbility_Permission_Handlers *callbacks,
                                        void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.permission", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
