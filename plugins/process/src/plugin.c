/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_process.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_RestartRequest;
static const OC_Type oc_RestartResponse;
static const OC_Type oc_RestartRequest = {OC_OBJECT, sizeof(OHAbility_RestartRequest), NULL, 0,
                                          NULL};
OHAbility_RestartRequest *OHAbility_RestartRequest_Clone(const OHAbility_RestartRequest *value) {
    return oc_clone(&oc_RestartRequest, value);
}
void OHAbility_RestartRequest_Clear(OHAbility_RestartRequest *value) {
    oc_clear(&oc_RestartRequest, value);
}
void OHAbility_RestartRequest_Destroy(OHAbility_RestartRequest *value) {
    oc_destroy(&oc_RestartRequest, value);
}
static const OC_Field fields_RestartResponse[] = {
    {"code", offsetof(OHAbility_RestartResponse, code), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_RestartResponse = {OC_OBJECT, sizeof(OHAbility_RestartResponse),
                                           fields_RestartResponse, 1, NULL};
OHAbility_RestartResponse *OHAbility_RestartResponse_Clone(const OHAbility_RestartResponse *value) {
    return oc_clone(&oc_RestartResponse, value);
}
void OHAbility_RestartResponse_Clear(OHAbility_RestartResponse *value) {
    oc_clear(&oc_RestartResponse, value);
}
void OHAbility_RestartResponse_Destroy(OHAbility_RestartResponse *value) {
    oc_destroy(&oc_RestartResponse, value);
}
typedef struct {
    OHAbility_RestartResponse_Completion fn;
    void *data;
} Completion_RestartResponse;
static void completed_RestartResponse(int status, const void *value, const char *error,
                                      void *data) {
    Completion_RestartResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Restart = {
    "ohos.process", "restart", "ohos.process.RestartRequest", "ohos.process.RestartResponse"};
int OHAbility_Process_Restart(const OHAbility_RestartRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_RestartResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_RestartResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Restart, &oc_RestartRequest, &oc_RestartResponse, request,
                          options, completed_RestartResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Process_RestartPromise(napi_env env, const OHAbility_RestartRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Restart, &oc_RestartRequest, request, options, 0);
}
static OHAbility_Process_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Process_RegisterPlugin(const OHAbility_Process_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = 0,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.process", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
