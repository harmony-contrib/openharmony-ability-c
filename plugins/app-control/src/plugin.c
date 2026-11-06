/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_app_control.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_HideAbilityRequest;
static const OC_Type oc_HideAbilityResponse;
static const OC_Type oc_SetColorModeRequest;
static const OC_Type oc_SetColorModeResponse;
static const OC_Type oc_ShowAbilityRequest;
static const OC_Type oc_ShowAbilityResponse;
static const OC_Type oc_TerminateRequest;
static const OC_Type oc_TerminateResponse;
static const OC_Type oc_AppControlRestartRequest;
static const OC_Type oc_AppControlRestartResponse;
static const OC_Type oc_HideAbilityRequest = {OC_OBJECT, sizeof(OHAbility_HideAbilityRequest), NULL,
                                              0, NULL};
OHAbility_HideAbilityRequest *
OHAbility_HideAbilityRequest_Clone(const OHAbility_HideAbilityRequest *value) {
    return oc_clone(&oc_HideAbilityRequest, value);
}
void OHAbility_HideAbilityRequest_Clear(OHAbility_HideAbilityRequest *value) {
    oc_clear(&oc_HideAbilityRequest, value);
}
void OHAbility_HideAbilityRequest_Destroy(OHAbility_HideAbilityRequest *value) {
    oc_destroy(&oc_HideAbilityRequest, value);
}
static const OC_Field fields_HideAbilityResponse[] = {
    {"accepted", offsetof(OHAbility_HideAbilityResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_HideAbilityResponse = {OC_OBJECT, sizeof(OHAbility_HideAbilityResponse),
                                               fields_HideAbilityResponse, 1, NULL};
OHAbility_HideAbilityResponse *
OHAbility_HideAbilityResponse_Clone(const OHAbility_HideAbilityResponse *value) {
    return oc_clone(&oc_HideAbilityResponse, value);
}
void OHAbility_HideAbilityResponse_Clear(OHAbility_HideAbilityResponse *value) {
    oc_clear(&oc_HideAbilityResponse, value);
}
void OHAbility_HideAbilityResponse_Destroy(OHAbility_HideAbilityResponse *value) {
    oc_destroy(&oc_HideAbilityResponse, value);
}
static const OC_Field fields_SetColorModeRequest[] = {
    {"colorMode", offsetof(OHAbility_SetColorModeRequest, color_mode), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_SetColorModeRequest = {OC_OBJECT, sizeof(OHAbility_SetColorModeRequest),
                                               fields_SetColorModeRequest, 1, NULL};
OHAbility_SetColorModeRequest *
OHAbility_SetColorModeRequest_Clone(const OHAbility_SetColorModeRequest *value) {
    return oc_clone(&oc_SetColorModeRequest, value);
}
void OHAbility_SetColorModeRequest_Clear(OHAbility_SetColorModeRequest *value) {
    oc_clear(&oc_SetColorModeRequest, value);
}
void OHAbility_SetColorModeRequest_Destroy(OHAbility_SetColorModeRequest *value) {
    oc_destroy(&oc_SetColorModeRequest, value);
}
static const OC_Field fields_SetColorModeResponse[] = {
    {"accepted", offsetof(OHAbility_SetColorModeResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_SetColorModeResponse = {OC_OBJECT, sizeof(OHAbility_SetColorModeResponse),
                                                fields_SetColorModeResponse, 1, NULL};
OHAbility_SetColorModeResponse *
OHAbility_SetColorModeResponse_Clone(const OHAbility_SetColorModeResponse *value) {
    return oc_clone(&oc_SetColorModeResponse, value);
}
void OHAbility_SetColorModeResponse_Clear(OHAbility_SetColorModeResponse *value) {
    oc_clear(&oc_SetColorModeResponse, value);
}
void OHAbility_SetColorModeResponse_Destroy(OHAbility_SetColorModeResponse *value) {
    oc_destroy(&oc_SetColorModeResponse, value);
}
static const OC_Type oc_ShowAbilityRequest = {OC_OBJECT, sizeof(OHAbility_ShowAbilityRequest), NULL,
                                              0, NULL};
OHAbility_ShowAbilityRequest *
OHAbility_ShowAbilityRequest_Clone(const OHAbility_ShowAbilityRequest *value) {
    return oc_clone(&oc_ShowAbilityRequest, value);
}
void OHAbility_ShowAbilityRequest_Clear(OHAbility_ShowAbilityRequest *value) {
    oc_clear(&oc_ShowAbilityRequest, value);
}
void OHAbility_ShowAbilityRequest_Destroy(OHAbility_ShowAbilityRequest *value) {
    oc_destroy(&oc_ShowAbilityRequest, value);
}
static const OC_Field fields_ShowAbilityResponse[] = {
    {"accepted", offsetof(OHAbility_ShowAbilityResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ShowAbilityResponse = {OC_OBJECT, sizeof(OHAbility_ShowAbilityResponse),
                                               fields_ShowAbilityResponse, 1, NULL};
OHAbility_ShowAbilityResponse *
OHAbility_ShowAbilityResponse_Clone(const OHAbility_ShowAbilityResponse *value) {
    return oc_clone(&oc_ShowAbilityResponse, value);
}
void OHAbility_ShowAbilityResponse_Clear(OHAbility_ShowAbilityResponse *value) {
    oc_clear(&oc_ShowAbilityResponse, value);
}
void OHAbility_ShowAbilityResponse_Destroy(OHAbility_ShowAbilityResponse *value) {
    oc_destroy(&oc_ShowAbilityResponse, value);
}
static const OC_Field fields_TerminateRequest[] = {
    {"code", offsetof(OHAbility_TerminateRequest, code), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_TerminateRequest = {OC_OBJECT, sizeof(OHAbility_TerminateRequest),
                                            fields_TerminateRequest, 1, NULL};
OHAbility_TerminateRequest *
OHAbility_TerminateRequest_Clone(const OHAbility_TerminateRequest *value) {
    return oc_clone(&oc_TerminateRequest, value);
}
void OHAbility_TerminateRequest_Clear(OHAbility_TerminateRequest *value) {
    oc_clear(&oc_TerminateRequest, value);
}
void OHAbility_TerminateRequest_Destroy(OHAbility_TerminateRequest *value) {
    oc_destroy(&oc_TerminateRequest, value);
}
static const OC_Field fields_TerminateResponse[] = {
    {"accepted", offsetof(OHAbility_TerminateResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_TerminateResponse = {OC_OBJECT, sizeof(OHAbility_TerminateResponse),
                                             fields_TerminateResponse, 1, NULL};
OHAbility_TerminateResponse *
OHAbility_TerminateResponse_Clone(const OHAbility_TerminateResponse *value) {
    return oc_clone(&oc_TerminateResponse, value);
}
void OHAbility_TerminateResponse_Clear(OHAbility_TerminateResponse *value) {
    oc_clear(&oc_TerminateResponse, value);
}
void OHAbility_TerminateResponse_Destroy(OHAbility_TerminateResponse *value) {
    oc_destroy(&oc_TerminateResponse, value);
}
static const OC_Type oc_AppControlRestartRequest = {
    OC_OBJECT, sizeof(OHAbility_AppControlRestartRequest), NULL, 0, NULL};
OHAbility_AppControlRestartRequest *
OHAbility_AppControlRestartRequest_Clone(const OHAbility_AppControlRestartRequest *value) {
    return oc_clone(&oc_AppControlRestartRequest, value);
}
void OHAbility_AppControlRestartRequest_Clear(OHAbility_AppControlRestartRequest *value) {
    oc_clear(&oc_AppControlRestartRequest, value);
}
void OHAbility_AppControlRestartRequest_Destroy(OHAbility_AppControlRestartRequest *value) {
    oc_destroy(&oc_AppControlRestartRequest, value);
}
static const OC_Field fields_AppControlRestartResponse[] = {
    {"accepted", offsetof(OHAbility_AppControlRestartResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AppControlRestartResponse = {OC_OBJECT,
                                                     sizeof(OHAbility_AppControlRestartResponse),
                                                     fields_AppControlRestartResponse, 1, NULL};
OHAbility_AppControlRestartResponse *
OHAbility_AppControlRestartResponse_Clone(const OHAbility_AppControlRestartResponse *value) {
    return oc_clone(&oc_AppControlRestartResponse, value);
}
void OHAbility_AppControlRestartResponse_Clear(OHAbility_AppControlRestartResponse *value) {
    oc_clear(&oc_AppControlRestartResponse, value);
}
void OHAbility_AppControlRestartResponse_Destroy(OHAbility_AppControlRestartResponse *value) {
    oc_destroy(&oc_AppControlRestartResponse, value);
}
static const OHAbility_BridgeMethod method_HideAbility = {"ohos.app-control", "hide-ability",
                                                          "ohos.app_control.HideAbilityRequest",
                                                          "ohos.app_control.HideAbilityResponse"};
int OHAbility_AppControl_HideAbility(napi_env env, const OHAbility_HideAbilityRequest *request,
                                     OHAbility_HideAbilityResponse *out) {
    return oc_sync(env, &method_HideAbility, &oc_HideAbilityRequest, &oc_HideAbilityResponse,
                   request, out);
}
int OHAbility_AppControl_HideAbilityFromWorker(const OHAbility_HideAbilityRequest *request,
                                               OHAbility_HideAbilityResponse *out,
                                               const OHAbility_CallOptions *options) {
    return oc_worker(&method_HideAbility, &oc_HideAbilityRequest, &oc_HideAbilityResponse, request,
                     out, options);
}
static const OHAbility_BridgeMethod method_Restart = {"ohos.app-control", "restart",
                                                      "ohos.app_control.RestartRequest",
                                                      "ohos.app_control.RestartResponse"};
int OHAbility_AppControl_Restart(napi_env env, const OHAbility_AppControlRestartRequest *request,
                                 OHAbility_AppControlRestartResponse *out) {
    return oc_sync(env, &method_Restart, &oc_AppControlRestartRequest,
                   &oc_AppControlRestartResponse, request, out);
}
int OHAbility_AppControl_RestartFromWorker(const OHAbility_AppControlRestartRequest *request,
                                           OHAbility_AppControlRestartResponse *out,
                                           const OHAbility_CallOptions *options) {
    return oc_worker(&method_Restart, &oc_AppControlRestartRequest, &oc_AppControlRestartResponse,
                     request, out, options);
}
static const OHAbility_BridgeMethod method_SetColorMode = {"ohos.app-control", "set-color-mode",
                                                           "ohos.app_control.SetColorModeRequest",
                                                           "ohos.app_control.SetColorModeResponse"};
int OHAbility_AppControl_SetColorMode(napi_env env, const OHAbility_SetColorModeRequest *request,
                                      OHAbility_SetColorModeResponse *out) {
    return oc_sync(env, &method_SetColorMode, &oc_SetColorModeRequest, &oc_SetColorModeResponse,
                   request, out);
}
int OHAbility_AppControl_SetColorModeFromWorker(const OHAbility_SetColorModeRequest *request,
                                                OHAbility_SetColorModeResponse *out,
                                                const OHAbility_CallOptions *options) {
    return oc_worker(&method_SetColorMode, &oc_SetColorModeRequest, &oc_SetColorModeResponse,
                     request, out, options);
}
static const OHAbility_BridgeMethod method_ShowAbility = {"ohos.app-control", "show-ability",
                                                          "ohos.app_control.ShowAbilityRequest",
                                                          "ohos.app_control.ShowAbilityResponse"};
int OHAbility_AppControl_ShowAbility(napi_env env, const OHAbility_ShowAbilityRequest *request,
                                     OHAbility_ShowAbilityResponse *out) {
    return oc_sync(env, &method_ShowAbility, &oc_ShowAbilityRequest, &oc_ShowAbilityResponse,
                   request, out);
}
int OHAbility_AppControl_ShowAbilityFromWorker(const OHAbility_ShowAbilityRequest *request,
                                               OHAbility_ShowAbilityResponse *out,
                                               const OHAbility_CallOptions *options) {
    return oc_worker(&method_ShowAbility, &oc_ShowAbilityRequest, &oc_ShowAbilityResponse, request,
                     out, options);
}
static const OHAbility_BridgeMethod method_Terminate = {"ohos.app-control", "terminate",
                                                        "ohos.app_control.TerminateRequest",
                                                        "ohos.app_control.TerminateResponse"};
int OHAbility_AppControl_Terminate(napi_env env, const OHAbility_TerminateRequest *request,
                                   OHAbility_TerminateResponse *out) {
    return oc_sync(env, &method_Terminate, &oc_TerminateRequest, &oc_TerminateResponse, request,
                   out);
}
int OHAbility_AppControl_TerminateFromWorker(const OHAbility_TerminateRequest *request,
                                             OHAbility_TerminateResponse *out,
                                             const OHAbility_CallOptions *options) {
    return oc_worker(&method_Terminate, &oc_TerminateRequest, &oc_TerminateResponse, request, out,
                     options);
}
static OHAbility_AppControl_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_AppControl_RegisterPlugin(const OHAbility_AppControl_Handlers *callbacks,
                                        void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_SYNC_MAIN_THREAD,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.app-control", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
