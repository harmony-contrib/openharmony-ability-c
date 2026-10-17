/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_autostart.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AutostartAcknowledgement;
static const OC_Type oc_AutostartDisableRequest;
static const OC_Type oc_AutostartEnableRequest;
static const OC_Type oc_AutostartIsEnabledRequest;
static const OC_Type oc_AutostartIsEnabledResponse;
static const OC_Field fields_AutostartAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_AutostartAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AutostartAcknowledgement = {OC_OBJECT,
                                                    sizeof(OHAbility_AutostartAcknowledgement),
                                                    fields_AutostartAcknowledgement, 1, NULL};
OHAbility_AutostartAcknowledgement *
OHAbility_AutostartAcknowledgement_Clone(const OHAbility_AutostartAcknowledgement *value) {
    return oc_clone(&oc_AutostartAcknowledgement, value);
}
void OHAbility_AutostartAcknowledgement_Clear(OHAbility_AutostartAcknowledgement *value) {
    oc_clear(&oc_AutostartAcknowledgement, value);
}
void OHAbility_AutostartAcknowledgement_Destroy(OHAbility_AutostartAcknowledgement *value) {
    oc_destroy(&oc_AutostartAcknowledgement, value);
}
static const OC_Type oc_AutostartDisableRequest = {
    OC_OBJECT, sizeof(OHAbility_AutostartDisableRequest), NULL, 0, NULL};
OHAbility_AutostartDisableRequest *
OHAbility_AutostartDisableRequest_Clone(const OHAbility_AutostartDisableRequest *value) {
    return oc_clone(&oc_AutostartDisableRequest, value);
}
void OHAbility_AutostartDisableRequest_Clear(OHAbility_AutostartDisableRequest *value) {
    oc_clear(&oc_AutostartDisableRequest, value);
}
void OHAbility_AutostartDisableRequest_Destroy(OHAbility_AutostartDisableRequest *value) {
    oc_destroy(&oc_AutostartDisableRequest, value);
}
static const OC_Type oc_AutostartEnableRequest = {
    OC_OBJECT, sizeof(OHAbility_AutostartEnableRequest), NULL, 0, NULL};
OHAbility_AutostartEnableRequest *
OHAbility_AutostartEnableRequest_Clone(const OHAbility_AutostartEnableRequest *value) {
    return oc_clone(&oc_AutostartEnableRequest, value);
}
void OHAbility_AutostartEnableRequest_Clear(OHAbility_AutostartEnableRequest *value) {
    oc_clear(&oc_AutostartEnableRequest, value);
}
void OHAbility_AutostartEnableRequest_Destroy(OHAbility_AutostartEnableRequest *value) {
    oc_destroy(&oc_AutostartEnableRequest, value);
}
static const OC_Type oc_AutostartIsEnabledRequest = {
    OC_OBJECT, sizeof(OHAbility_AutostartIsEnabledRequest), NULL, 0, NULL};
OHAbility_AutostartIsEnabledRequest *
OHAbility_AutostartIsEnabledRequest_Clone(const OHAbility_AutostartIsEnabledRequest *value) {
    return oc_clone(&oc_AutostartIsEnabledRequest, value);
}
void OHAbility_AutostartIsEnabledRequest_Clear(OHAbility_AutostartIsEnabledRequest *value) {
    oc_clear(&oc_AutostartIsEnabledRequest, value);
}
void OHAbility_AutostartIsEnabledRequest_Destroy(OHAbility_AutostartIsEnabledRequest *value) {
    oc_destroy(&oc_AutostartIsEnabledRequest, value);
}
static const OC_Field fields_AutostartIsEnabledResponse[] = {
    {"enabled", offsetof(OHAbility_AutostartIsEnabledResponse, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AutostartIsEnabledResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_AutostartIsEnabledResponse),
                                                      fields_AutostartIsEnabledResponse, 1, NULL};
OHAbility_AutostartIsEnabledResponse *
OHAbility_AutostartIsEnabledResponse_Clone(const OHAbility_AutostartIsEnabledResponse *value) {
    return oc_clone(&oc_AutostartIsEnabledResponse, value);
}
void OHAbility_AutostartIsEnabledResponse_Clear(OHAbility_AutostartIsEnabledResponse *value) {
    oc_clear(&oc_AutostartIsEnabledResponse, value);
}
void OHAbility_AutostartIsEnabledResponse_Destroy(OHAbility_AutostartIsEnabledResponse *value) {
    oc_destroy(&oc_AutostartIsEnabledResponse, value);
}
typedef struct {
    OHAbility_AutostartAcknowledgement_Completion fn;
    void *data;
} Completion_AutostartAcknowledgement;
static void completed_AutostartAcknowledgement(int status, const void *value, const char *error,
                                               void *data) {
    Completion_AutostartAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AutostartIsEnabledResponse_Completion fn;
    void *data;
} Completion_AutostartIsEnabledResponse;
static void completed_AutostartIsEnabledResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_AutostartIsEnabledResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Disable = {
    "ohos.autostart", "disable", "ohos.autostart.DisableRequest", "ohos.autostart.Acknowledgement"};
int OHAbility_Autostart_Disable(const OHAbility_AutostartDisableRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_AutostartAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AutostartAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Disable, &oc_AutostartDisableRequest, &oc_AutostartAcknowledgement,
                 request, options, completed_AutostartAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Autostart_DisablePromise(napi_env env,
                                              const OHAbility_AutostartDisableRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Disable, &oc_AutostartDisableRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Enable = {
    "ohos.autostart", "enable", "ohos.autostart.EnableRequest", "ohos.autostart.Acknowledgement"};
int OHAbility_Autostart_Enable(const OHAbility_AutostartEnableRequest *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_AutostartAcknowledgement_Completion completion,
                               void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AutostartAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Enable, &oc_AutostartEnableRequest, &oc_AutostartAcknowledgement,
                          request, options, completed_AutostartAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Autostart_EnablePromise(napi_env env,
                                             const OHAbility_AutostartEnableRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Enable, &oc_AutostartEnableRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_IsEnabled = {"ohos.autostart", "is-enabled",
                                                        "ohos.autostart.IsEnabledRequest",
                                                        "ohos.autostart.IsEnabledResponse"};
int OHAbility_Autostart_IsEnabled(const OHAbility_AutostartIsEnabledRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_AutostartIsEnabledResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AutostartIsEnabledResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_IsEnabled, &oc_AutostartIsEnabledRequest, &oc_AutostartIsEnabledResponse,
                 request, options, completed_AutostartIsEnabledResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Autostart_IsEnabledPromise(napi_env env,
                                                const OHAbility_AutostartIsEnabledRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_IsEnabled, &oc_AutostartIsEnabledRequest, request, options, 0);
}
static OHAbility_Autostart_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Autostart_RegisterPlugin(const OHAbility_Autostart_Handlers *callbacks,
                                       void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.autostart", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
