/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_system_state.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AvailableArea;
static const OC_Type oc_DisplaySnapshot;
static const OC_Type oc_GetAvailableAreaRequest;
static const OC_Type oc_GetAvailableAreaResponse;
static const OC_Type oc_GetBundleCodeDirRequest;
static const OC_Type oc_GetBundleCodeDirResponse;
static const OC_Type oc_GetDisplaysRequest;
static const OC_Type oc_GetDisplaysResponse;
static const OC_Type oc_GetThermalLevelRequest;
static const OC_Type oc_GetThermalLevelResponse;
static const OC_Type oc_PreferredLanguagesRequest;
static const OC_Type oc_PreferredLanguagesResponse;
static const OC_Type oc_PreventSleepRequest;
static const OC_Type oc_PreventSleepResponse;
static const OC_Type oc_ReleaseSleepRequest;
static const OC_Type oc_ReleaseSleepResponse;
static const OC_Type oc_ResolveProxyRequest;
static const OC_Type oc_ResolveProxyResponse;
static const OC_Type oc_SystemStateChangedEvent;
static const OC_Type oc_list_VecDisplaySnapshot = {OC_LIST, sizeof(OHAbility_DisplaySnapshotList),
                                                   NULL, 0, &oc_DisplaySnapshot};
static const OC_Field fields_AvailableArea[] = {
    {"left", offsetof(OHAbility_AvailableArea, left), OC_REQUIRED, &oc_i32},
    {"top", offsetof(OHAbility_AvailableArea, top), OC_REQUIRED, &oc_i32},
    {"width", offsetof(OHAbility_AvailableArea, width), OC_REQUIRED, &oc_i32},
    {"height", offsetof(OHAbility_AvailableArea, height), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_AvailableArea = {OC_OBJECT, sizeof(OHAbility_AvailableArea),
                                         fields_AvailableArea, 4, NULL};
OHAbility_AvailableArea *OHAbility_AvailableArea_Clone(const OHAbility_AvailableArea *value) {
    return oc_clone(&oc_AvailableArea, value);
}
void OHAbility_AvailableArea_Clear(OHAbility_AvailableArea *value) {
    oc_clear(&oc_AvailableArea, value);
}
void OHAbility_AvailableArea_Destroy(OHAbility_AvailableArea *value) {
    oc_destroy(&oc_AvailableArea, value);
}
static const OC_Field fields_DisplaySnapshot[] = {
    {"id", offsetof(OHAbility_DisplaySnapshot, id), OC_REQUIRED, &oc_i64},
    {"width", offsetof(OHAbility_DisplaySnapshot, width), OC_REQUIRED, &oc_i32},
    {"height", offsetof(OHAbility_DisplaySnapshot, height), OC_REQUIRED, &oc_i32},
    {"densityPixels", offsetof(OHAbility_DisplaySnapshot, density_pixels), OC_REQUIRED, &oc_f64},
    {"refreshRate", offsetof(OHAbility_DisplaySnapshot, refresh_rate),
     offsetof(OHAbility_DisplaySnapshot, has_refresh_rate), &oc_f64},
    {"availableArea", offsetof(OHAbility_DisplaySnapshot, available_area),
     offsetof(OHAbility_DisplaySnapshot, has_available_area), &oc_AvailableArea},
    {"isDefault", offsetof(OHAbility_DisplaySnapshot, is_default), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_DisplaySnapshot = {OC_OBJECT, sizeof(OHAbility_DisplaySnapshot),
                                           fields_DisplaySnapshot, 7, NULL};
OHAbility_DisplaySnapshot *OHAbility_DisplaySnapshot_Clone(const OHAbility_DisplaySnapshot *value) {
    return oc_clone(&oc_DisplaySnapshot, value);
}
void OHAbility_DisplaySnapshot_Clear(OHAbility_DisplaySnapshot *value) {
    oc_clear(&oc_DisplaySnapshot, value);
}
void OHAbility_DisplaySnapshot_Destroy(OHAbility_DisplaySnapshot *value) {
    oc_destroy(&oc_DisplaySnapshot, value);
}
static const OC_Type oc_GetAvailableAreaRequest = {
    OC_OBJECT, sizeof(OHAbility_GetAvailableAreaRequest), NULL, 0, NULL};
OHAbility_GetAvailableAreaRequest *
OHAbility_GetAvailableAreaRequest_Clone(const OHAbility_GetAvailableAreaRequest *value) {
    return oc_clone(&oc_GetAvailableAreaRequest, value);
}
void OHAbility_GetAvailableAreaRequest_Clear(OHAbility_GetAvailableAreaRequest *value) {
    oc_clear(&oc_GetAvailableAreaRequest, value);
}
void OHAbility_GetAvailableAreaRequest_Destroy(OHAbility_GetAvailableAreaRequest *value) {
    oc_destroy(&oc_GetAvailableAreaRequest, value);
}
static const OC_Field fields_GetAvailableAreaResponse[] = {
    {"area", offsetof(OHAbility_GetAvailableAreaResponse, area), OC_REQUIRED, &oc_AvailableArea},
};
static const OC_Type oc_GetAvailableAreaResponse = {OC_OBJECT,
                                                    sizeof(OHAbility_GetAvailableAreaResponse),
                                                    fields_GetAvailableAreaResponse, 1, NULL};
OHAbility_GetAvailableAreaResponse *
OHAbility_GetAvailableAreaResponse_Clone(const OHAbility_GetAvailableAreaResponse *value) {
    return oc_clone(&oc_GetAvailableAreaResponse, value);
}
void OHAbility_GetAvailableAreaResponse_Clear(OHAbility_GetAvailableAreaResponse *value) {
    oc_clear(&oc_GetAvailableAreaResponse, value);
}
void OHAbility_GetAvailableAreaResponse_Destroy(OHAbility_GetAvailableAreaResponse *value) {
    oc_destroy(&oc_GetAvailableAreaResponse, value);
}
static const OC_Type oc_GetBundleCodeDirRequest = {
    OC_OBJECT, sizeof(OHAbility_GetBundleCodeDirRequest), NULL, 0, NULL};
OHAbility_GetBundleCodeDirRequest *
OHAbility_GetBundleCodeDirRequest_Clone(const OHAbility_GetBundleCodeDirRequest *value) {
    return oc_clone(&oc_GetBundleCodeDirRequest, value);
}
void OHAbility_GetBundleCodeDirRequest_Clear(OHAbility_GetBundleCodeDirRequest *value) {
    oc_clear(&oc_GetBundleCodeDirRequest, value);
}
void OHAbility_GetBundleCodeDirRequest_Destroy(OHAbility_GetBundleCodeDirRequest *value) {
    oc_destroy(&oc_GetBundleCodeDirRequest, value);
}
static const OC_Field fields_GetBundleCodeDirResponse[] = {
    {"path", offsetof(OHAbility_GetBundleCodeDirResponse, path), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_GetBundleCodeDirResponse = {OC_OBJECT,
                                                    sizeof(OHAbility_GetBundleCodeDirResponse),
                                                    fields_GetBundleCodeDirResponse, 1, NULL};
OHAbility_GetBundleCodeDirResponse *
OHAbility_GetBundleCodeDirResponse_Clone(const OHAbility_GetBundleCodeDirResponse *value) {
    return oc_clone(&oc_GetBundleCodeDirResponse, value);
}
void OHAbility_GetBundleCodeDirResponse_Clear(OHAbility_GetBundleCodeDirResponse *value) {
    oc_clear(&oc_GetBundleCodeDirResponse, value);
}
void OHAbility_GetBundleCodeDirResponse_Destroy(OHAbility_GetBundleCodeDirResponse *value) {
    oc_destroy(&oc_GetBundleCodeDirResponse, value);
}
static const OC_Type oc_GetDisplaysRequest = {OC_OBJECT, sizeof(OHAbility_GetDisplaysRequest), NULL,
                                              0, NULL};
OHAbility_GetDisplaysRequest *
OHAbility_GetDisplaysRequest_Clone(const OHAbility_GetDisplaysRequest *value) {
    return oc_clone(&oc_GetDisplaysRequest, value);
}
void OHAbility_GetDisplaysRequest_Clear(OHAbility_GetDisplaysRequest *value) {
    oc_clear(&oc_GetDisplaysRequest, value);
}
void OHAbility_GetDisplaysRequest_Destroy(OHAbility_GetDisplaysRequest *value) {
    oc_destroy(&oc_GetDisplaysRequest, value);
}
static const OC_Field fields_GetDisplaysResponse[] = {
    {"displays", offsetof(OHAbility_GetDisplaysResponse, displays), OC_REQUIRED,
     &oc_list_VecDisplaySnapshot},
};
static const OC_Type oc_GetDisplaysResponse = {OC_OBJECT, sizeof(OHAbility_GetDisplaysResponse),
                                               fields_GetDisplaysResponse, 1, NULL};
OHAbility_GetDisplaysResponse *
OHAbility_GetDisplaysResponse_Clone(const OHAbility_GetDisplaysResponse *value) {
    return oc_clone(&oc_GetDisplaysResponse, value);
}
void OHAbility_GetDisplaysResponse_Clear(OHAbility_GetDisplaysResponse *value) {
    oc_clear(&oc_GetDisplaysResponse, value);
}
void OHAbility_GetDisplaysResponse_Destroy(OHAbility_GetDisplaysResponse *value) {
    oc_destroy(&oc_GetDisplaysResponse, value);
}
static const OC_Type oc_GetThermalLevelRequest = {
    OC_OBJECT, sizeof(OHAbility_GetThermalLevelRequest), NULL, 0, NULL};
OHAbility_GetThermalLevelRequest *
OHAbility_GetThermalLevelRequest_Clone(const OHAbility_GetThermalLevelRequest *value) {
    return oc_clone(&oc_GetThermalLevelRequest, value);
}
void OHAbility_GetThermalLevelRequest_Clear(OHAbility_GetThermalLevelRequest *value) {
    oc_clear(&oc_GetThermalLevelRequest, value);
}
void OHAbility_GetThermalLevelRequest_Destroy(OHAbility_GetThermalLevelRequest *value) {
    oc_destroy(&oc_GetThermalLevelRequest, value);
}
static const OC_Field fields_GetThermalLevelResponse[] = {
    {"level", offsetof(OHAbility_GetThermalLevelResponse, level), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_GetThermalLevelResponse = {
    OC_OBJECT, sizeof(OHAbility_GetThermalLevelResponse), fields_GetThermalLevelResponse, 1, NULL};
OHAbility_GetThermalLevelResponse *
OHAbility_GetThermalLevelResponse_Clone(const OHAbility_GetThermalLevelResponse *value) {
    return oc_clone(&oc_GetThermalLevelResponse, value);
}
void OHAbility_GetThermalLevelResponse_Clear(OHAbility_GetThermalLevelResponse *value) {
    oc_clear(&oc_GetThermalLevelResponse, value);
}
void OHAbility_GetThermalLevelResponse_Destroy(OHAbility_GetThermalLevelResponse *value) {
    oc_destroy(&oc_GetThermalLevelResponse, value);
}
static const OC_Type oc_PreferredLanguagesRequest = {
    OC_OBJECT, sizeof(OHAbility_PreferredLanguagesRequest), NULL, 0, NULL};
OHAbility_PreferredLanguagesRequest *
OHAbility_PreferredLanguagesRequest_Clone(const OHAbility_PreferredLanguagesRequest *value) {
    return oc_clone(&oc_PreferredLanguagesRequest, value);
}
void OHAbility_PreferredLanguagesRequest_Clear(OHAbility_PreferredLanguagesRequest *value) {
    oc_clear(&oc_PreferredLanguagesRequest, value);
}
void OHAbility_PreferredLanguagesRequest_Destroy(OHAbility_PreferredLanguagesRequest *value) {
    oc_destroy(&oc_PreferredLanguagesRequest, value);
}
static const OC_Field fields_PreferredLanguagesResponse[] = {
    {"languages", offsetof(OHAbility_PreferredLanguagesResponse, languages), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_PreferredLanguagesResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_PreferredLanguagesResponse),
                                                      fields_PreferredLanguagesResponse, 1, NULL};
OHAbility_PreferredLanguagesResponse *
OHAbility_PreferredLanguagesResponse_Clone(const OHAbility_PreferredLanguagesResponse *value) {
    return oc_clone(&oc_PreferredLanguagesResponse, value);
}
void OHAbility_PreferredLanguagesResponse_Clear(OHAbility_PreferredLanguagesResponse *value) {
    oc_clear(&oc_PreferredLanguagesResponse, value);
}
void OHAbility_PreferredLanguagesResponse_Destroy(OHAbility_PreferredLanguagesResponse *value) {
    oc_destroy(&oc_PreferredLanguagesResponse, value);
}
static const OC_Field fields_PreventSleepRequest[] = {
    {"reason", offsetof(OHAbility_PreventSleepRequest, reason), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_PreventSleepRequest = {OC_OBJECT, sizeof(OHAbility_PreventSleepRequest),
                                               fields_PreventSleepRequest, 1, NULL};
OHAbility_PreventSleepRequest *
OHAbility_PreventSleepRequest_Clone(const OHAbility_PreventSleepRequest *value) {
    return oc_clone(&oc_PreventSleepRequest, value);
}
void OHAbility_PreventSleepRequest_Clear(OHAbility_PreventSleepRequest *value) {
    oc_clear(&oc_PreventSleepRequest, value);
}
void OHAbility_PreventSleepRequest_Destroy(OHAbility_PreventSleepRequest *value) {
    oc_destroy(&oc_PreventSleepRequest, value);
}
static const OC_Field fields_PreventSleepResponse[] = {
    {"id", offsetof(OHAbility_PreventSleepResponse, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_PreventSleepResponse = {OC_OBJECT, sizeof(OHAbility_PreventSleepResponse),
                                                fields_PreventSleepResponse, 1, NULL};
OHAbility_PreventSleepResponse *
OHAbility_PreventSleepResponse_Clone(const OHAbility_PreventSleepResponse *value) {
    return oc_clone(&oc_PreventSleepResponse, value);
}
void OHAbility_PreventSleepResponse_Clear(OHAbility_PreventSleepResponse *value) {
    oc_clear(&oc_PreventSleepResponse, value);
}
void OHAbility_PreventSleepResponse_Destroy(OHAbility_PreventSleepResponse *value) {
    oc_destroy(&oc_PreventSleepResponse, value);
}
static const OC_Field fields_ReleaseSleepRequest[] = {
    {"id", offsetof(OHAbility_ReleaseSleepRequest, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ReleaseSleepRequest = {OC_OBJECT, sizeof(OHAbility_ReleaseSleepRequest),
                                               fields_ReleaseSleepRequest, 1, NULL};
OHAbility_ReleaseSleepRequest *
OHAbility_ReleaseSleepRequest_Clone(const OHAbility_ReleaseSleepRequest *value) {
    return oc_clone(&oc_ReleaseSleepRequest, value);
}
void OHAbility_ReleaseSleepRequest_Clear(OHAbility_ReleaseSleepRequest *value) {
    oc_clear(&oc_ReleaseSleepRequest, value);
}
void OHAbility_ReleaseSleepRequest_Destroy(OHAbility_ReleaseSleepRequest *value) {
    oc_destroy(&oc_ReleaseSleepRequest, value);
}
static const OC_Field fields_ReleaseSleepResponse[] = {
    {"accepted", offsetof(OHAbility_ReleaseSleepResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ReleaseSleepResponse = {OC_OBJECT, sizeof(OHAbility_ReleaseSleepResponse),
                                                fields_ReleaseSleepResponse, 1, NULL};
OHAbility_ReleaseSleepResponse *
OHAbility_ReleaseSleepResponse_Clone(const OHAbility_ReleaseSleepResponse *value) {
    return oc_clone(&oc_ReleaseSleepResponse, value);
}
void OHAbility_ReleaseSleepResponse_Clear(OHAbility_ReleaseSleepResponse *value) {
    oc_clear(&oc_ReleaseSleepResponse, value);
}
void OHAbility_ReleaseSleepResponse_Destroy(OHAbility_ReleaseSleepResponse *value) {
    oc_destroy(&oc_ReleaseSleepResponse, value);
}
static const OC_Field fields_ResolveProxyRequest[] = {
    {"url", offsetof(OHAbility_ResolveProxyRequest, url), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ResolveProxyRequest = {OC_OBJECT, sizeof(OHAbility_ResolveProxyRequest),
                                               fields_ResolveProxyRequest, 1, NULL};
OHAbility_ResolveProxyRequest *
OHAbility_ResolveProxyRequest_Clone(const OHAbility_ResolveProxyRequest *value) {
    return oc_clone(&oc_ResolveProxyRequest, value);
}
void OHAbility_ResolveProxyRequest_Clear(OHAbility_ResolveProxyRequest *value) {
    oc_clear(&oc_ResolveProxyRequest, value);
}
void OHAbility_ResolveProxyRequest_Destroy(OHAbility_ResolveProxyRequest *value) {
    oc_destroy(&oc_ResolveProxyRequest, value);
}
static const OC_Field fields_ResolveProxyResponse[] = {
    {"directives", offsetof(OHAbility_ResolveProxyResponse, directives), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ResolveProxyResponse = {OC_OBJECT, sizeof(OHAbility_ResolveProxyResponse),
                                                fields_ResolveProxyResponse, 1, NULL};
OHAbility_ResolveProxyResponse *
OHAbility_ResolveProxyResponse_Clone(const OHAbility_ResolveProxyResponse *value) {
    return oc_clone(&oc_ResolveProxyResponse, value);
}
void OHAbility_ResolveProxyResponse_Clear(OHAbility_ResolveProxyResponse *value) {
    oc_clear(&oc_ResolveProxyResponse, value);
}
void OHAbility_ResolveProxyResponse_Destroy(OHAbility_ResolveProxyResponse *value) {
    oc_destroy(&oc_ResolveProxyResponse, value);
}
static const OC_Field fields_SystemStateChangedEvent[] = {
    {"kind", offsetof(OHAbility_SystemStateChangedEvent, kind), OC_REQUIRED, &oc_string},
    {"thermalLevel", offsetof(OHAbility_SystemStateChangedEvent, thermal_level),
     offsetof(OHAbility_SystemStateChangedEvent, has_thermal_level), &oc_i32},
    {"availableArea", offsetof(OHAbility_SystemStateChangedEvent, available_area),
     offsetof(OHAbility_SystemStateChangedEvent, has_available_area), &oc_AvailableArea},
    {"displays", offsetof(OHAbility_SystemStateChangedEvent, displays),
     offsetof(OHAbility_SystemStateChangedEvent, has_displays), &oc_list_VecDisplaySnapshot},
};
static const OC_Type oc_SystemStateChangedEvent = {
    OC_OBJECT, sizeof(OHAbility_SystemStateChangedEvent), fields_SystemStateChangedEvent, 4, NULL};
OHAbility_SystemStateChangedEvent *
OHAbility_SystemStateChangedEvent_Clone(const OHAbility_SystemStateChangedEvent *value) {
    return oc_clone(&oc_SystemStateChangedEvent, value);
}
void OHAbility_SystemStateChangedEvent_Clear(OHAbility_SystemStateChangedEvent *value) {
    oc_clear(&oc_SystemStateChangedEvent, value);
}
void OHAbility_SystemStateChangedEvent_Destroy(OHAbility_SystemStateChangedEvent *value) {
    oc_destroy(&oc_SystemStateChangedEvent, value);
}
typedef struct {
    OHAbility_GetAvailableAreaResponse_Completion fn;
    void *data;
} Completion_GetAvailableAreaResponse;
static void completed_GetAvailableAreaResponse(int status, const void *value, const char *error,
                                               void *data) {
    Completion_GetAvailableAreaResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetBundleCodeDirResponse_Completion fn;
    void *data;
} Completion_GetBundleCodeDirResponse;
static void completed_GetBundleCodeDirResponse(int status, const void *value, const char *error,
                                               void *data) {
    Completion_GetBundleCodeDirResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetDisplaysResponse_Completion fn;
    void *data;
} Completion_GetDisplaysResponse;
static void completed_GetDisplaysResponse(int status, const void *value, const char *error,
                                          void *data) {
    Completion_GetDisplaysResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetThermalLevelResponse_Completion fn;
    void *data;
} Completion_GetThermalLevelResponse;
static void completed_GetThermalLevelResponse(int status, const void *value, const char *error,
                                              void *data) {
    Completion_GetThermalLevelResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_PreferredLanguagesResponse_Completion fn;
    void *data;
} Completion_PreferredLanguagesResponse;
static void completed_PreferredLanguagesResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_PreferredLanguagesResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_PreventSleepResponse_Completion fn;
    void *data;
} Completion_PreventSleepResponse;
static void completed_PreventSleepResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_PreventSleepResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ReleaseSleepResponse_Completion fn;
    void *data;
} Completion_ReleaseSleepResponse;
static void completed_ReleaseSleepResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_ReleaseSleepResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ResolveProxyResponse_Completion fn;
    void *data;
} Completion_ResolveProxyResponse;
static void completed_ResolveProxyResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_ResolveProxyResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_GetAvailableArea = {
    "ohos.system-state", "get-available-area", "ohos.system-state.GetAvailableAreaRequest",
    "ohos.system-state.GetAvailableAreaResponse"};
int OHAbility_SystemState_GetAvailableArea(const OHAbility_GetAvailableAreaRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_GetAvailableAreaResponse_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetAvailableAreaResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetAvailableArea, &oc_GetAvailableAreaRequest,
                          &oc_GetAvailableAreaResponse, request, options,
                          completed_GetAvailableAreaResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetAvailableAreaPromise(napi_env env,
                                              const OHAbility_GetAvailableAreaRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetAvailableArea, &oc_GetAvailableAreaRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_GetBundleCodeDir = {
    "ohos.system-state", "get-bundle-code-dir", "ohos.system-state.GetBundleCodeDirRequest",
    "ohos.system-state.GetBundleCodeDirResponse"};
int OHAbility_SystemState_GetBundleCodeDir(const OHAbility_GetBundleCodeDirRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_GetBundleCodeDirResponse_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetBundleCodeDirResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetBundleCodeDir, &oc_GetBundleCodeDirRequest,
                          &oc_GetBundleCodeDirResponse, request, options,
                          completed_GetBundleCodeDirResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetBundleCodeDirPromise(napi_env env,
                                              const OHAbility_GetBundleCodeDirRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetBundleCodeDir, &oc_GetBundleCodeDirRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_GetDisplays = {"ohos.system-state", "get-displays",
                                                          "ohos.system-state.GetDisplaysRequest",
                                                          "ohos.system-state.GetDisplaysResponse"};
int OHAbility_SystemState_GetDisplays(const OHAbility_GetDisplaysRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_GetDisplaysResponse_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetDisplaysResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetDisplays, &oc_GetDisplaysRequest, &oc_GetDisplaysResponse,
                          request, options, completed_GetDisplaysResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_GetDisplaysPromise(napi_env env,
                                                    const OHAbility_GetDisplaysRequest *request,
                                                    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetDisplays, &oc_GetDisplaysRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetThermalLevel = {
    "ohos.system-state", "get-thermal-level", "ohos.system-state.GetThermalLevelRequest",
    "ohos.system-state.GetThermalLevelResponse"};
int OHAbility_SystemState_GetThermalLevel(const OHAbility_GetThermalLevelRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_GetThermalLevelResponse_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetThermalLevelResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetThermalLevel, &oc_GetThermalLevelRequest, &oc_GetThermalLevelResponse,
                 request, options, completed_GetThermalLevelResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetThermalLevelPromise(napi_env env,
                                             const OHAbility_GetThermalLevelRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetThermalLevel, &oc_GetThermalLevelRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_PreferredLanguages = {
    "ohos.system-state", "preferred-languages", "ohos.system-state.PreferredLanguagesRequest",
    "ohos.system-state.PreferredLanguagesResponse"};
int OHAbility_SystemState_PreferredLanguages(
    const OHAbility_PreferredLanguagesRequest *request, const OHAbility_CallOptions *options,
    OHAbility_PreferredLanguagesResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_PreferredLanguagesResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_PreferredLanguages, &oc_PreferredLanguagesRequest,
                          &oc_PreferredLanguagesResponse, request, options,
                          completed_PreferredLanguagesResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_PreferredLanguagesPromise(napi_env env,
                                                const OHAbility_PreferredLanguagesRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PreferredLanguages, &oc_PreferredLanguagesRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_PreventSleep = {
    "ohos.system-state", "prevent-sleep", "ohos.system-state.PreventSleepRequest",
    "ohos.system-state.PreventSleepResponse"};
int OHAbility_SystemState_PreventSleep(const OHAbility_PreventSleepRequest *request,
                                       const OHAbility_CallOptions *options,
                                       OHAbility_PreventSleepResponse_Completion completion,
                                       void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_PreventSleepResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_PreventSleep, &oc_PreventSleepRequest, &oc_PreventSleepResponse,
                          request, options, completed_PreventSleepResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_PreventSleepPromise(napi_env env,
                                                     const OHAbility_PreventSleepRequest *request,
                                                     const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PreventSleep, &oc_PreventSleepRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ReleaseSleep = {
    "ohos.system-state", "release-sleep", "ohos.system-state.ReleaseSleepRequest",
    "ohos.system-state.ReleaseSleepResponse"};
int OHAbility_SystemState_ReleaseSleep(const OHAbility_ReleaseSleepRequest *request,
                                       const OHAbility_CallOptions *options,
                                       OHAbility_ReleaseSleepResponse_Completion completion,
                                       void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ReleaseSleepResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ReleaseSleep, &oc_ReleaseSleepRequest, &oc_ReleaseSleepResponse,
                          request, options, completed_ReleaseSleepResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_ReleaseSleepPromise(napi_env env,
                                                     const OHAbility_ReleaseSleepRequest *request,
                                                     const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ReleaseSleep, &oc_ReleaseSleepRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ResolveProxy = {
    "ohos.system-state", "resolve-proxy", "ohos.system-state.ResolveProxyRequest",
    "ohos.system-state.ResolveProxyResponse"};
int OHAbility_SystemState_ResolveProxy(const OHAbility_ResolveProxyRequest *request,
                                       const OHAbility_CallOptions *options,
                                       OHAbility_ResolveProxyResponse_Completion completion,
                                       void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ResolveProxyResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ResolveProxy, &oc_ResolveProxyRequest, &oc_ResolveProxyResponse,
                          request, options, completed_ResolveProxyResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_ResolveProxyPromise(napi_env env,
                                                     const OHAbility_ResolveProxyRequest *request,
                                                     const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ResolveProxy, &oc_ResolveProxyRequest, request, options, 0);
}
static int reply_StateChanged(const bool *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_SystemState_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "state-changed")) {
        if (!oc_named(request_type, response_type, "ohos.system-state.ChangedEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_SystemStateChangedEvent request = {0};
        int status = oc_decode(env, &oc_SystemStateChangedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_state_changed)
            handlers.on_state_changed(&request, reply_StateChanged, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_SystemStateChangedEvent, &request);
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
int OHAbility_SystemState_RegisterPlugin(const OHAbility_SystemState_Handlers *callbacks,
                                         void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.system-state", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
