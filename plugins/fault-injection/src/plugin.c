/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_fault_injection.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_FaultInjectionAck;
static const OC_Type oc_FaultNoopRequest;
static const OC_Type oc_FaultOutcomeWire;
static const OC_Type oc_FaultRuleWire;
static const OC_Field fields_FaultInjectionAck[] = {
    {"accepted", offsetof(OHAbility_FaultInjectionAck, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_FaultInjectionAck = {OC_OBJECT, sizeof(OHAbility_FaultInjectionAck),
                                             fields_FaultInjectionAck, 1, NULL};
OHAbility_FaultInjectionAck *
OHAbility_FaultInjectionAck_Clone(const OHAbility_FaultInjectionAck *value) {
    return oc_clone(&oc_FaultInjectionAck, value);
}
void OHAbility_FaultInjectionAck_Clear(OHAbility_FaultInjectionAck *value) {
    oc_clear(&oc_FaultInjectionAck, value);
}
void OHAbility_FaultInjectionAck_Destroy(OHAbility_FaultInjectionAck *value) {
    oc_destroy(&oc_FaultInjectionAck, value);
}
static const OC_Type oc_FaultNoopRequest = {OC_OBJECT, sizeof(OHAbility_FaultNoopRequest), NULL, 0,
                                            NULL};
OHAbility_FaultNoopRequest *
OHAbility_FaultNoopRequest_Clone(const OHAbility_FaultNoopRequest *value) {
    return oc_clone(&oc_FaultNoopRequest, value);
}
void OHAbility_FaultNoopRequest_Clear(OHAbility_FaultNoopRequest *value) {
    oc_clear(&oc_FaultNoopRequest, value);
}
void OHAbility_FaultNoopRequest_Destroy(OHAbility_FaultNoopRequest *value) {
    oc_destroy(&oc_FaultNoopRequest, value);
}
static const OC_Field fields_FaultOutcomeWire[] = {
    {"kind", offsetof(OHAbility_FaultOutcomeWire, kind), OC_REQUIRED, &oc_string},
    {"code", offsetof(OHAbility_FaultOutcomeWire, code),
     offsetof(OHAbility_FaultOutcomeWire, has_code), &oc_i32},
    {"message", offsetof(OHAbility_FaultOutcomeWire, message),
     offsetof(OHAbility_FaultOutcomeWire, has_message), &oc_string},
    {"ms", offsetof(OHAbility_FaultOutcomeWire, ms), offsetof(OHAbility_FaultOutcomeWire, has_ms),
     &oc_u32},
};
static const OC_Type oc_FaultOutcomeWire = {OC_OBJECT, sizeof(OHAbility_FaultOutcomeWire),
                                            fields_FaultOutcomeWire, 4, NULL};
OHAbility_FaultOutcomeWire *
OHAbility_FaultOutcomeWire_Clone(const OHAbility_FaultOutcomeWire *value) {
    return oc_clone(&oc_FaultOutcomeWire, value);
}
void OHAbility_FaultOutcomeWire_Clear(OHAbility_FaultOutcomeWire *value) {
    oc_clear(&oc_FaultOutcomeWire, value);
}
void OHAbility_FaultOutcomeWire_Destroy(OHAbility_FaultOutcomeWire *value) {
    oc_destroy(&oc_FaultOutcomeWire, value);
}
static const OC_Field fields_FaultRuleWire[] = {
    {"pluginId", offsetof(OHAbility_FaultRuleWire, plugin_id), OC_REQUIRED, &oc_string},
    {"action", offsetof(OHAbility_FaultRuleWire, action),
     offsetof(OHAbility_FaultRuleWire, has_action), &oc_string},
    {"outcome", offsetof(OHAbility_FaultRuleWire, outcome), OC_REQUIRED, &oc_FaultOutcomeWire},
    {"hits", offsetof(OHAbility_FaultRuleWire, hits), offsetof(OHAbility_FaultRuleWire, has_hits),
     &oc_i32},
};
static const OC_Type oc_FaultRuleWire = {OC_OBJECT, sizeof(OHAbility_FaultRuleWire),
                                         fields_FaultRuleWire, 4, NULL};
OHAbility_FaultRuleWire *OHAbility_FaultRuleWire_Clone(const OHAbility_FaultRuleWire *value) {
    return oc_clone(&oc_FaultRuleWire, value);
}
void OHAbility_FaultRuleWire_Clear(OHAbility_FaultRuleWire *value) {
    oc_clear(&oc_FaultRuleWire, value);
}
void OHAbility_FaultRuleWire_Destroy(OHAbility_FaultRuleWire *value) {
    oc_destroy(&oc_FaultRuleWire, value);
}
typedef struct {
    OHAbility_FaultInjectionAck_Completion fn;
    void *data;
} Completion_FaultInjectionAck;
static void completed_FaultInjectionAck(int status, const void *value, const char *error,
                                        void *data) {
    Completion_FaultInjectionAck *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Clear = {"ohos.fault-injection", "clear",
                                                    "ohos.fault-injection.NoopRequest",
                                                    "ohos.fault-injection.Ack"};
int OHAbility_FaultInjection_Clear(const OHAbility_FaultNoopRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_FaultInjectionAck_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FaultInjectionAck *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Clear, &oc_FaultNoopRequest, &oc_FaultInjectionAck, request,
                          options, completed_FaultInjectionAck, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_FaultInjection_ClearPromise(napi_env env,
                                                 const OHAbility_FaultNoopRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Clear, &oc_FaultNoopRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Disable = {"ohos.fault-injection", "disable",
                                                      "ohos.fault-injection.NoopRequest",
                                                      "ohos.fault-injection.Ack"};
int OHAbility_FaultInjection_Disable(const OHAbility_FaultNoopRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_FaultInjectionAck_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FaultInjectionAck *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Disable, &oc_FaultNoopRequest, &oc_FaultInjectionAck, request,
                          options, completed_FaultInjectionAck, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_FaultInjection_DisablePromise(napi_env env,
                                                   const OHAbility_FaultNoopRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Disable, &oc_FaultNoopRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Enable = {"ohos.fault-injection", "enable",
                                                     "ohos.fault-injection.NoopRequest",
                                                     "ohos.fault-injection.Ack"};
int OHAbility_FaultInjection_Enable(const OHAbility_FaultNoopRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_FaultInjectionAck_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FaultInjectionAck *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Enable, &oc_FaultNoopRequest, &oc_FaultInjectionAck, request,
                          options, completed_FaultInjectionAck, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_FaultInjection_EnablePromise(napi_env env,
                                                  const OHAbility_FaultNoopRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Enable, &oc_FaultNoopRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetRule = {"ohos.fault-injection", "set-rule",
                                                      "ohos.fault-injection.SetRuleRequest",
                                                      "ohos.fault-injection.Ack"};
int OHAbility_FaultInjection_SetRule(const OHAbility_FaultRuleWire *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_FaultInjectionAck_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_FaultInjectionAck *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetRule, &oc_FaultRuleWire, &oc_FaultInjectionAck, request,
                          options, completed_FaultInjectionAck, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_FaultInjection_SetRulePromise(napi_env env,
                                                   const OHAbility_FaultRuleWire *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetRule, &oc_FaultRuleWire, request, options, 0);
}
static OHAbility_FaultInjection_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_FaultInjection_RegisterPlugin(const OHAbility_FaultInjection_Handlers *callbacks,
                                            void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = 0,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.fault-injection", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
