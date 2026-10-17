/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_accessibility.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AccessibilityEventAcknowledgement;
static const OC_Type oc_AccessibilityGetFontScaleRequest;
static const OC_Type oc_AccessibilityGetFontScaleResponse;
static const OC_Type oc_AccessibilityIsOpenRequest;
static const OC_Type oc_AccessibilityIsOpenResponse;
static const OC_Type oc_AccessibilityIsTouchExploreRequest;
static const OC_Type oc_AccessibilityIsTouchExploreResponse;
static const OC_Type oc_AccessibilityStateChangedEvent;
static const OC_Type oc_AccessibilitySubscribeRequest;
static const OC_Type oc_AccessibilitySubscribeResponse;
static const OC_Type oc_AccessibilityUnsubscribeRequest;
static const OC_Type oc_AccessibilityUnsubscribeResponse;
static const OC_Field fields_AccessibilityEventAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_AccessibilityEventAcknowledgement, accepted), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_AccessibilityEventAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityEventAcknowledgement),
    fields_AccessibilityEventAcknowledgement, 1, NULL};
OHAbility_AccessibilityEventAcknowledgement *OHAbility_AccessibilityEventAcknowledgement_Clone(
    const OHAbility_AccessibilityEventAcknowledgement *value) {
    return oc_clone(&oc_AccessibilityEventAcknowledgement, value);
}
void OHAbility_AccessibilityEventAcknowledgement_Clear(
    OHAbility_AccessibilityEventAcknowledgement *value) {
    oc_clear(&oc_AccessibilityEventAcknowledgement, value);
}
void OHAbility_AccessibilityEventAcknowledgement_Destroy(
    OHAbility_AccessibilityEventAcknowledgement *value) {
    oc_destroy(&oc_AccessibilityEventAcknowledgement, value);
}
static const OC_Type oc_AccessibilityGetFontScaleRequest = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityGetFontScaleRequest), NULL, 0, NULL};
OHAbility_AccessibilityGetFontScaleRequest *OHAbility_AccessibilityGetFontScaleRequest_Clone(
    const OHAbility_AccessibilityGetFontScaleRequest *value) {
    return oc_clone(&oc_AccessibilityGetFontScaleRequest, value);
}
void OHAbility_AccessibilityGetFontScaleRequest_Clear(
    OHAbility_AccessibilityGetFontScaleRequest *value) {
    oc_clear(&oc_AccessibilityGetFontScaleRequest, value);
}
void OHAbility_AccessibilityGetFontScaleRequest_Destroy(
    OHAbility_AccessibilityGetFontScaleRequest *value) {
    oc_destroy(&oc_AccessibilityGetFontScaleRequest, value);
}
static const OC_Field fields_AccessibilityGetFontScaleResponse[] = {
    {"fontScale", offsetof(OHAbility_AccessibilityGetFontScaleResponse, font_scale), OC_REQUIRED,
     &oc_f64},
};
static const OC_Type oc_AccessibilityGetFontScaleResponse = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityGetFontScaleResponse),
    fields_AccessibilityGetFontScaleResponse, 1, NULL};
OHAbility_AccessibilityGetFontScaleResponse *OHAbility_AccessibilityGetFontScaleResponse_Clone(
    const OHAbility_AccessibilityGetFontScaleResponse *value) {
    return oc_clone(&oc_AccessibilityGetFontScaleResponse, value);
}
void OHAbility_AccessibilityGetFontScaleResponse_Clear(
    OHAbility_AccessibilityGetFontScaleResponse *value) {
    oc_clear(&oc_AccessibilityGetFontScaleResponse, value);
}
void OHAbility_AccessibilityGetFontScaleResponse_Destroy(
    OHAbility_AccessibilityGetFontScaleResponse *value) {
    oc_destroy(&oc_AccessibilityGetFontScaleResponse, value);
}
static const OC_Type oc_AccessibilityIsOpenRequest = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityIsOpenRequest), NULL, 0, NULL};
OHAbility_AccessibilityIsOpenRequest *
OHAbility_AccessibilityIsOpenRequest_Clone(const OHAbility_AccessibilityIsOpenRequest *value) {
    return oc_clone(&oc_AccessibilityIsOpenRequest, value);
}
void OHAbility_AccessibilityIsOpenRequest_Clear(OHAbility_AccessibilityIsOpenRequest *value) {
    oc_clear(&oc_AccessibilityIsOpenRequest, value);
}
void OHAbility_AccessibilityIsOpenRequest_Destroy(OHAbility_AccessibilityIsOpenRequest *value) {
    oc_destroy(&oc_AccessibilityIsOpenRequest, value);
}
static const OC_Field fields_AccessibilityIsOpenResponse[] = {
    {"enabled", offsetof(OHAbility_AccessibilityIsOpenResponse, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AccessibilityIsOpenResponse = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityIsOpenResponse), fields_AccessibilityIsOpenResponse, 1,
    NULL};
OHAbility_AccessibilityIsOpenResponse *
OHAbility_AccessibilityIsOpenResponse_Clone(const OHAbility_AccessibilityIsOpenResponse *value) {
    return oc_clone(&oc_AccessibilityIsOpenResponse, value);
}
void OHAbility_AccessibilityIsOpenResponse_Clear(OHAbility_AccessibilityIsOpenResponse *value) {
    oc_clear(&oc_AccessibilityIsOpenResponse, value);
}
void OHAbility_AccessibilityIsOpenResponse_Destroy(OHAbility_AccessibilityIsOpenResponse *value) {
    oc_destroy(&oc_AccessibilityIsOpenResponse, value);
}
static const OC_Type oc_AccessibilityIsTouchExploreRequest = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityIsTouchExploreRequest), NULL, 0, NULL};
OHAbility_AccessibilityIsTouchExploreRequest *OHAbility_AccessibilityIsTouchExploreRequest_Clone(
    const OHAbility_AccessibilityIsTouchExploreRequest *value) {
    return oc_clone(&oc_AccessibilityIsTouchExploreRequest, value);
}
void OHAbility_AccessibilityIsTouchExploreRequest_Clear(
    OHAbility_AccessibilityIsTouchExploreRequest *value) {
    oc_clear(&oc_AccessibilityIsTouchExploreRequest, value);
}
void OHAbility_AccessibilityIsTouchExploreRequest_Destroy(
    OHAbility_AccessibilityIsTouchExploreRequest *value) {
    oc_destroy(&oc_AccessibilityIsTouchExploreRequest, value);
}
static const OC_Field fields_AccessibilityIsTouchExploreResponse[] = {
    {"enabled", offsetof(OHAbility_AccessibilityIsTouchExploreResponse, enabled), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_AccessibilityIsTouchExploreResponse = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityIsTouchExploreResponse),
    fields_AccessibilityIsTouchExploreResponse, 1, NULL};
OHAbility_AccessibilityIsTouchExploreResponse *OHAbility_AccessibilityIsTouchExploreResponse_Clone(
    const OHAbility_AccessibilityIsTouchExploreResponse *value) {
    return oc_clone(&oc_AccessibilityIsTouchExploreResponse, value);
}
void OHAbility_AccessibilityIsTouchExploreResponse_Clear(
    OHAbility_AccessibilityIsTouchExploreResponse *value) {
    oc_clear(&oc_AccessibilityIsTouchExploreResponse, value);
}
void OHAbility_AccessibilityIsTouchExploreResponse_Destroy(
    OHAbility_AccessibilityIsTouchExploreResponse *value) {
    oc_destroy(&oc_AccessibilityIsTouchExploreResponse, value);
}
static const OC_Field fields_AccessibilityStateChangedEvent[] = {
    {"enabled", offsetof(OHAbility_AccessibilityStateChangedEvent, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AccessibilityStateChangedEvent = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityStateChangedEvent),
    fields_AccessibilityStateChangedEvent, 1, NULL};
OHAbility_AccessibilityStateChangedEvent *OHAbility_AccessibilityStateChangedEvent_Clone(
    const OHAbility_AccessibilityStateChangedEvent *value) {
    return oc_clone(&oc_AccessibilityStateChangedEvent, value);
}
void OHAbility_AccessibilityStateChangedEvent_Clear(
    OHAbility_AccessibilityStateChangedEvent *value) {
    oc_clear(&oc_AccessibilityStateChangedEvent, value);
}
void OHAbility_AccessibilityStateChangedEvent_Destroy(
    OHAbility_AccessibilityStateChangedEvent *value) {
    oc_destroy(&oc_AccessibilityStateChangedEvent, value);
}
static const OC_Type oc_AccessibilitySubscribeRequest = {
    OC_OBJECT, sizeof(OHAbility_AccessibilitySubscribeRequest), NULL, 0, NULL};
OHAbility_AccessibilitySubscribeRequest *OHAbility_AccessibilitySubscribeRequest_Clone(
    const OHAbility_AccessibilitySubscribeRequest *value) {
    return oc_clone(&oc_AccessibilitySubscribeRequest, value);
}
void OHAbility_AccessibilitySubscribeRequest_Clear(OHAbility_AccessibilitySubscribeRequest *value) {
    oc_clear(&oc_AccessibilitySubscribeRequest, value);
}
void OHAbility_AccessibilitySubscribeRequest_Destroy(
    OHAbility_AccessibilitySubscribeRequest *value) {
    oc_destroy(&oc_AccessibilitySubscribeRequest, value);
}
static const OC_Field fields_AccessibilitySubscribeResponse[] = {
    {"accepted", offsetof(OHAbility_AccessibilitySubscribeResponse, accepted), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_AccessibilitySubscribeResponse = {
    OC_OBJECT, sizeof(OHAbility_AccessibilitySubscribeResponse),
    fields_AccessibilitySubscribeResponse, 1, NULL};
OHAbility_AccessibilitySubscribeResponse *OHAbility_AccessibilitySubscribeResponse_Clone(
    const OHAbility_AccessibilitySubscribeResponse *value) {
    return oc_clone(&oc_AccessibilitySubscribeResponse, value);
}
void OHAbility_AccessibilitySubscribeResponse_Clear(
    OHAbility_AccessibilitySubscribeResponse *value) {
    oc_clear(&oc_AccessibilitySubscribeResponse, value);
}
void OHAbility_AccessibilitySubscribeResponse_Destroy(
    OHAbility_AccessibilitySubscribeResponse *value) {
    oc_destroy(&oc_AccessibilitySubscribeResponse, value);
}
static const OC_Type oc_AccessibilityUnsubscribeRequest = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityUnsubscribeRequest), NULL, 0, NULL};
OHAbility_AccessibilityUnsubscribeRequest *OHAbility_AccessibilityUnsubscribeRequest_Clone(
    const OHAbility_AccessibilityUnsubscribeRequest *value) {
    return oc_clone(&oc_AccessibilityUnsubscribeRequest, value);
}
void OHAbility_AccessibilityUnsubscribeRequest_Clear(
    OHAbility_AccessibilityUnsubscribeRequest *value) {
    oc_clear(&oc_AccessibilityUnsubscribeRequest, value);
}
void OHAbility_AccessibilityUnsubscribeRequest_Destroy(
    OHAbility_AccessibilityUnsubscribeRequest *value) {
    oc_destroy(&oc_AccessibilityUnsubscribeRequest, value);
}
static const OC_Field fields_AccessibilityUnsubscribeResponse[] = {
    {"accepted", offsetof(OHAbility_AccessibilityUnsubscribeResponse, accepted), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_AccessibilityUnsubscribeResponse = {
    OC_OBJECT, sizeof(OHAbility_AccessibilityUnsubscribeResponse),
    fields_AccessibilityUnsubscribeResponse, 1, NULL};
OHAbility_AccessibilityUnsubscribeResponse *OHAbility_AccessibilityUnsubscribeResponse_Clone(
    const OHAbility_AccessibilityUnsubscribeResponse *value) {
    return oc_clone(&oc_AccessibilityUnsubscribeResponse, value);
}
void OHAbility_AccessibilityUnsubscribeResponse_Clear(
    OHAbility_AccessibilityUnsubscribeResponse *value) {
    oc_clear(&oc_AccessibilityUnsubscribeResponse, value);
}
void OHAbility_AccessibilityUnsubscribeResponse_Destroy(
    OHAbility_AccessibilityUnsubscribeResponse *value) {
    oc_destroy(&oc_AccessibilityUnsubscribeResponse, value);
}
typedef struct {
    OHAbility_AccessibilityGetFontScaleResponse_Completion fn;
    void *data;
} Completion_AccessibilityGetFontScaleResponse;
static void completed_AccessibilityGetFontScaleResponse(int status, const void *value,
                                                        const char *error, void *data) {
    Completion_AccessibilityGetFontScaleResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AccessibilityIsOpenResponse_Completion fn;
    void *data;
} Completion_AccessibilityIsOpenResponse;
static void completed_AccessibilityIsOpenResponse(int status, const void *value, const char *error,
                                                  void *data) {
    Completion_AccessibilityIsOpenResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AccessibilityIsTouchExploreResponse_Completion fn;
    void *data;
} Completion_AccessibilityIsTouchExploreResponse;
static void completed_AccessibilityIsTouchExploreResponse(int status, const void *value,
                                                          const char *error, void *data) {
    Completion_AccessibilityIsTouchExploreResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AccessibilitySubscribeResponse_Completion fn;
    void *data;
} Completion_AccessibilitySubscribeResponse;
static void completed_AccessibilitySubscribeResponse(int status, const void *value,
                                                     const char *error, void *data) {
    Completion_AccessibilitySubscribeResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AccessibilityUnsubscribeResponse_Completion fn;
    void *data;
} Completion_AccessibilityUnsubscribeResponse;
static void completed_AccessibilityUnsubscribeResponse(int status, const void *value,
                                                       const char *error, void *data) {
    Completion_AccessibilityUnsubscribeResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_GetFontScale = {
    "ohos.accessibility", "get-font-scale", "ohos.accessibility.GetFontScaleRequest",
    "ohos.accessibility.GetFontScaleResponse"};
int OHAbility_Accessibility_GetFontScale(
    const OHAbility_AccessibilityGetFontScaleRequest *request, const OHAbility_CallOptions *options,
    OHAbility_AccessibilityGetFontScaleResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccessibilityGetFontScaleResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetFontScale, &oc_AccessibilityGetFontScaleRequest,
                          &oc_AccessibilityGetFontScaleResponse, request, options,
                          completed_AccessibilityGetFontScaleResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Accessibility_GetFontScalePromise(
    napi_env env, const OHAbility_AccessibilityGetFontScaleRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetFontScale, &oc_AccessibilityGetFontScaleRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_IsOpenAccessibility = {
    "ohos.accessibility", "is-open-accessibility", "ohos.accessibility.IsOpenAccessibilityRequest",
    "ohos.accessibility.IsOpenAccessibilityResponse"};
int OHAbility_Accessibility_IsOpenAccessibility(
    const OHAbility_AccessibilityIsOpenRequest *request, const OHAbility_CallOptions *options,
    OHAbility_AccessibilityIsOpenResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccessibilityIsOpenResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_IsOpenAccessibility, &oc_AccessibilityIsOpenRequest,
                          &oc_AccessibilityIsOpenResponse, request, options,
                          completed_AccessibilityIsOpenResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Accessibility_IsOpenAccessibilityPromise(
    napi_env env, const OHAbility_AccessibilityIsOpenRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_IsOpenAccessibility, &oc_AccessibilityIsOpenRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_IsTouchExploreEnabled = {
    "ohos.accessibility", "is-touch-explore-enabled", "ohos.accessibility.IsTouchExploreRequest",
    "ohos.accessibility.IsTouchExploreResponse"};
int OHAbility_Accessibility_IsTouchExploreEnabled(
    const OHAbility_AccessibilityIsTouchExploreRequest *request,
    const OHAbility_CallOptions *options,
    OHAbility_AccessibilityIsTouchExploreResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccessibilityIsTouchExploreResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_IsTouchExploreEnabled, &oc_AccessibilityIsTouchExploreRequest,
                          &oc_AccessibilityIsTouchExploreResponse, request, options,
                          completed_AccessibilityIsTouchExploreResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Accessibility_IsTouchExploreEnabledPromise(
    napi_env env, const OHAbility_AccessibilityIsTouchExploreRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_IsTouchExploreEnabled, &oc_AccessibilityIsTouchExploreRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_SubscribeStateChange = {
    "ohos.accessibility", "subscribe-state-change", "ohos.accessibility.SubscribeRequest",
    "ohos.accessibility.SubscribeResponse"};
int OHAbility_Accessibility_SubscribeStateChange(
    const OHAbility_AccessibilitySubscribeRequest *request, const OHAbility_CallOptions *options,
    OHAbility_AccessibilitySubscribeResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccessibilitySubscribeResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SubscribeStateChange, &oc_AccessibilitySubscribeRequest,
                          &oc_AccessibilitySubscribeResponse, request, options,
                          completed_AccessibilitySubscribeResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Accessibility_SubscribeStateChangePromise(
    napi_env env, const OHAbility_AccessibilitySubscribeRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SubscribeStateChange, &oc_AccessibilitySubscribeRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_UnsubscribeStateChange = {
    "ohos.accessibility", "unsubscribe-state-change", "ohos.accessibility.UnsubscribeRequest",
    "ohos.accessibility.UnsubscribeResponse"};
int OHAbility_Accessibility_UnsubscribeStateChange(
    const OHAbility_AccessibilityUnsubscribeRequest *request, const OHAbility_CallOptions *options,
    OHAbility_AccessibilityUnsubscribeResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccessibilityUnsubscribeResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_UnsubscribeStateChange, &oc_AccessibilityUnsubscribeRequest,
                          &oc_AccessibilityUnsubscribeResponse, request, options,
                          completed_AccessibilityUnsubscribeResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Accessibility_UnsubscribeStateChangePromise(
    napi_env env, const OHAbility_AccessibilityUnsubscribeRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UnsubscribeStateChange, &oc_AccessibilityUnsubscribeRequest,
                      request, options, 0);
}
static int
reply_AccessibilityStateChanged(const OHAbility_AccessibilityEventAcknowledgement *response,
                                void *context) {
    return oc_reply(response, context);
}
static OHAbility_Accessibility_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "accessibility-state-changed")) {
        if (!oc_named(request_type, response_type, "ohos.accessibility.StateChangedEvent",
                      "ohos.accessibility.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_AccessibilityStateChangedEvent request = {0};
        int status = oc_decode(env, &oc_AccessibilityStateChangedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_AccessibilityEventAcknowledgement,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_accessibility_state_changed)
            handlers.on_accessibility_state_changed(&request, reply_AccessibilityStateChanged,
                                                    &reply, handler_data);
        else {
            OHAbility_AccessibilityEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_AccessibilityStateChangedEvent, &request);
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
int OHAbility_Accessibility_RegisterPlugin(const OHAbility_Accessibility_Handlers *callbacks,
                                           void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.accessibility", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
