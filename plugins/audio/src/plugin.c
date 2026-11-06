/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_audio_plugin.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AudioUpdatePayload;
static const OC_Type oc_AudioUpdateResponse;
static const OC_Field fields_AudioUpdatePayload[] = {
    {"player", offsetof(OHAbility_AudioUpdatePayload, player), OC_REQUIRED, &oc_string},
    {"sourceFd", offsetof(OHAbility_AudioUpdatePayload, source_fd),
     offsetof(OHAbility_AudioUpdatePayload, has_source_fd), &oc_i32},
    {"replace", offsetof(OHAbility_AudioUpdatePayload, replace), OC_REQUIRED, &oc_bool},
    {"release", offsetof(OHAbility_AudioUpdatePayload, release), OC_REQUIRED, &oc_bool},
    {"play", offsetof(OHAbility_AudioUpdatePayload, play), OC_REQUIRED, &oc_bool},
    {"volume", offsetof(OHAbility_AudioUpdatePayload, volume), OC_REQUIRED, &oc_f64},
    {"reportErrors", offsetof(OHAbility_AudioUpdatePayload, report_errors), OC_REQUIRED, &oc_bool},
    {"label", offsetof(OHAbility_AudioUpdatePayload, label), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_AudioUpdatePayload = {OC_OBJECT, sizeof(OHAbility_AudioUpdatePayload),
                                              fields_AudioUpdatePayload, 8, NULL};
OHAbility_AudioUpdatePayload *
OHAbility_AudioUpdatePayload_Clone(const OHAbility_AudioUpdatePayload *value) {
    return oc_clone(&oc_AudioUpdatePayload, value);
}
void OHAbility_AudioUpdatePayload_Clear(OHAbility_AudioUpdatePayload *value) {
    oc_clear(&oc_AudioUpdatePayload, value);
}
void OHAbility_AudioUpdatePayload_Destroy(OHAbility_AudioUpdatePayload *value) {
    oc_destroy(&oc_AudioUpdatePayload, value);
}
static const OC_Field fields_AudioUpdateResponse[] = {
    {"accepted", offsetof(OHAbility_AudioUpdateResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AudioUpdateResponse = {OC_OBJECT, sizeof(OHAbility_AudioUpdateResponse),
                                               fields_AudioUpdateResponse, 1, NULL};
OHAbility_AudioUpdateResponse *
OHAbility_AudioUpdateResponse_Clone(const OHAbility_AudioUpdateResponse *value) {
    return oc_clone(&oc_AudioUpdateResponse, value);
}
void OHAbility_AudioUpdateResponse_Clear(OHAbility_AudioUpdateResponse *value) {
    oc_clear(&oc_AudioUpdateResponse, value);
}
void OHAbility_AudioUpdateResponse_Destroy(OHAbility_AudioUpdateResponse *value) {
    oc_destroy(&oc_AudioUpdateResponse, value);
}
typedef struct {
    OHAbility_AudioUpdateResponse_Completion fn;
    void *data;
} Completion_AudioUpdateResponse;
static void completed_AudioUpdateResponse(int status, const void *value, const char *error,
                                          void *data) {
    Completion_AudioUpdateResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Update = {
    "ohos.audio", "update", "ohos.audio.UpdateRequest", "ohos.audio.UpdateResponse"};
int OHAbility_Audio_Update(const OHAbility_AudioUpdatePayload *request,
                           const OHAbility_CallOptions *options,
                           OHAbility_AudioUpdateResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AudioUpdateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Update, &oc_AudioUpdatePayload, &oc_AudioUpdateResponse, request,
                          options, completed_AudioUpdateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Audio_UpdatePromise(napi_env env, const OHAbility_AudioUpdatePayload *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Update, &oc_AudioUpdatePayload, request, options, 0);
}
static OHAbility_Audio_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Audio_RegisterPlugin(const OHAbility_Audio_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.audio", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
