/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_global_shortcut.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_ShortcutAcknowledgement;
static const OC_Type oc_ShortcutRegisterRequest;
static const OC_Type oc_ShortcutTriggeredEvent;
static const OC_Type oc_ShortcutUnregisterAllRequest;
static const OC_Type oc_ShortcutUnregisterRequest;
static const OC_Field fields_ShortcutAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_ShortcutAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ShortcutAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_ShortcutAcknowledgement), fields_ShortcutAcknowledgement, 1, NULL};
OHAbility_ShortcutAcknowledgement *
OHAbility_ShortcutAcknowledgement_Clone(const OHAbility_ShortcutAcknowledgement *value) {
    return oc_clone(&oc_ShortcutAcknowledgement, value);
}
void OHAbility_ShortcutAcknowledgement_Clear(OHAbility_ShortcutAcknowledgement *value) {
    oc_clear(&oc_ShortcutAcknowledgement, value);
}
void OHAbility_ShortcutAcknowledgement_Destroy(OHAbility_ShortcutAcknowledgement *value) {
    oc_destroy(&oc_ShortcutAcknowledgement, value);
}
static const OC_Field fields_ShortcutRegisterRequest[] = {
    {"id", offsetof(OHAbility_ShortcutRegisterRequest, id), OC_REQUIRED, &oc_u32},
    {"modifiers", offsetof(OHAbility_ShortcutRegisterRequest, modifiers), OC_REQUIRED, &oc_strings},
    {"key", offsetof(OHAbility_ShortcutRegisterRequest, key), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ShortcutRegisterRequest = {
    OC_OBJECT, sizeof(OHAbility_ShortcutRegisterRequest), fields_ShortcutRegisterRequest, 3, NULL};
OHAbility_ShortcutRegisterRequest *
OHAbility_ShortcutRegisterRequest_Clone(const OHAbility_ShortcutRegisterRequest *value) {
    return oc_clone(&oc_ShortcutRegisterRequest, value);
}
void OHAbility_ShortcutRegisterRequest_Clear(OHAbility_ShortcutRegisterRequest *value) {
    oc_clear(&oc_ShortcutRegisterRequest, value);
}
void OHAbility_ShortcutRegisterRequest_Destroy(OHAbility_ShortcutRegisterRequest *value) {
    oc_destroy(&oc_ShortcutRegisterRequest, value);
}
static const OC_Field fields_ShortcutTriggeredEvent[] = {
    {"id", offsetof(OHAbility_ShortcutTriggeredEvent, id), OC_REQUIRED, &oc_u32},
    {"state", offsetof(OHAbility_ShortcutTriggeredEvent, state), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ShortcutTriggeredEvent = {
    OC_OBJECT, sizeof(OHAbility_ShortcutTriggeredEvent), fields_ShortcutTriggeredEvent, 2, NULL};
OHAbility_ShortcutTriggeredEvent *
OHAbility_ShortcutTriggeredEvent_Clone(const OHAbility_ShortcutTriggeredEvent *value) {
    return oc_clone(&oc_ShortcutTriggeredEvent, value);
}
void OHAbility_ShortcutTriggeredEvent_Clear(OHAbility_ShortcutTriggeredEvent *value) {
    oc_clear(&oc_ShortcutTriggeredEvent, value);
}
void OHAbility_ShortcutTriggeredEvent_Destroy(OHAbility_ShortcutTriggeredEvent *value) {
    oc_destroy(&oc_ShortcutTriggeredEvent, value);
}
static const OC_Type oc_ShortcutUnregisterAllRequest = {
    OC_OBJECT, sizeof(OHAbility_ShortcutUnregisterAllRequest), NULL, 0, NULL};
OHAbility_ShortcutUnregisterAllRequest *
OHAbility_ShortcutUnregisterAllRequest_Clone(const OHAbility_ShortcutUnregisterAllRequest *value) {
    return oc_clone(&oc_ShortcutUnregisterAllRequest, value);
}
void OHAbility_ShortcutUnregisterAllRequest_Clear(OHAbility_ShortcutUnregisterAllRequest *value) {
    oc_clear(&oc_ShortcutUnregisterAllRequest, value);
}
void OHAbility_ShortcutUnregisterAllRequest_Destroy(OHAbility_ShortcutUnregisterAllRequest *value) {
    oc_destroy(&oc_ShortcutUnregisterAllRequest, value);
}
static const OC_Field fields_ShortcutUnregisterRequest[] = {
    {"id", offsetof(OHAbility_ShortcutUnregisterRequest, id), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_ShortcutUnregisterRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_ShortcutUnregisterRequest),
                                                     fields_ShortcutUnregisterRequest, 1, NULL};
OHAbility_ShortcutUnregisterRequest *
OHAbility_ShortcutUnregisterRequest_Clone(const OHAbility_ShortcutUnregisterRequest *value) {
    return oc_clone(&oc_ShortcutUnregisterRequest, value);
}
void OHAbility_ShortcutUnregisterRequest_Clear(OHAbility_ShortcutUnregisterRequest *value) {
    oc_clear(&oc_ShortcutUnregisterRequest, value);
}
void OHAbility_ShortcutUnregisterRequest_Destroy(OHAbility_ShortcutUnregisterRequest *value) {
    oc_destroy(&oc_ShortcutUnregisterRequest, value);
}
typedef struct {
    OHAbility_ShortcutAcknowledgement_Completion fn;
    void *data;
} Completion_ShortcutAcknowledgement;
static void completed_ShortcutAcknowledgement(int status, const void *value, const char *error,
                                              void *data) {
    Completion_ShortcutAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Register = {"ohos.global-shortcut", "register",
                                                       "ohos.global-shortcut.RegisterRequest",
                                                       "ohos.global-shortcut.Acknowledgement"};
int OHAbility_GlobalShortcut_Register(const OHAbility_ShortcutRegisterRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_ShortcutAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ShortcutAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Register, &oc_ShortcutRegisterRequest, &oc_ShortcutAcknowledgement,
                 request, options, completed_ShortcutAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_GlobalShortcut_RegisterPromise(napi_env env,
                                         const OHAbility_ShortcutRegisterRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Register, &oc_ShortcutRegisterRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Unregister = {"ohos.global-shortcut", "unregister",
                                                         "ohos.global-shortcut.UnregisterRequest",
                                                         "ohos.global-shortcut.Acknowledgement"};
int OHAbility_GlobalShortcut_Unregister(const OHAbility_ShortcutUnregisterRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_ShortcutAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ShortcutAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Unregister, &oc_ShortcutUnregisterRequest, &oc_ShortcutAcknowledgement,
                 request, options, completed_ShortcutAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_GlobalShortcut_UnregisterPromise(napi_env env,
                                           const OHAbility_ShortcutUnregisterRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Unregister, &oc_ShortcutUnregisterRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_UnregisterAll = {
    "ohos.global-shortcut", "unregister-all", "ohos.global-shortcut.UnregisterAllRequest",
    "ohos.global-shortcut.Acknowledgement"};
int OHAbility_GlobalShortcut_UnregisterAll(const OHAbility_ShortcutUnregisterAllRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_ShortcutAcknowledgement_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ShortcutAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_UnregisterAll, &oc_ShortcutUnregisterAllRequest,
                          &oc_ShortcutAcknowledgement, request, options,
                          completed_ShortcutAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_GlobalShortcut_UnregisterAllPromise(napi_env env,
                                              const OHAbility_ShortcutUnregisterAllRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UnregisterAll, &oc_ShortcutUnregisterAllRequest, request,
                      options, 0);
}
static int reply_OnShortcutTriggered(const bool *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_GlobalShortcut_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "on-shortcut-triggered")) {
        if (!oc_named(request_type, response_type, "ohos.global-shortcut.TriggeredEvent",
                      "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_ShortcutTriggeredEvent request = {0};
        int status = oc_decode(env, &oc_ShortcutTriggeredEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_on_shortcut_triggered)
            handlers.on_on_shortcut_triggered(&request, reply_OnShortcutTriggered, &reply,
                                              handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_ShortcutTriggeredEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    return OH_ABILITY_ERROR_NOT_FOUND;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_GlobalShortcut_RegisterPlugin(const OHAbility_GlobalShortcut_Handlers *callbacks,
                                            void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.global-shortcut", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
