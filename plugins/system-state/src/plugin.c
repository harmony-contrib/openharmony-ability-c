/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_system_state.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AvailableArea;
static const OC_Type oc_CancelSuspendDelayRequest;
static const OC_Type oc_CancelSuspendDelayResponse;
static const OC_Type oc_DisplaySnapshot;
static const OC_Type oc_GetAvailableAreaRequest;
static const OC_Type oc_GetAvailableAreaResponse;
static const OC_Type oc_GetBundleCodeDirRequest;
static const OC_Type oc_GetBundleCodeDirResponse;
static const OC_Type oc_GetDisplaysRequest;
static const OC_Type oc_GetDisplaysResponse;
static const OC_Type oc_GetLocaleRegionRequest;
static const OC_Type oc_GetLocaleRegionResponse;
static const OC_Type oc_GetNetworkStatusRequest;
static const OC_Type oc_GetNetworkStatusResponse;
static const OC_Type oc_GetPackageInfoRequest;
static const OC_Type oc_GetPackageInfoResponse;
static const OC_Type oc_GetPowerStatusRequest;
static const OC_Type oc_GetPowerStatusResponse;
static const OC_Type oc_GetThermalLevelRequest;
static const OC_Type oc_GetThermalLevelResponse;
static const OC_Type oc_MediaCommandEvent;
static const OC_Type oc_PreferredLanguagesRequest;
static const OC_Type oc_PreferredLanguagesResponse;
static const OC_Type oc_PreventSleepRequest;
static const OC_Type oc_PreventSleepResponse;
static const OC_Type oc_ReleaseSleepRequest;
static const OC_Type oc_ReleaseSleepResponse;
static const OC_Type oc_ResolveProxyRequest;
static const OC_Type oc_ResolveProxyResponse;
static const OC_Type oc_SetAppPreferredLanguageRequest;
static const OC_Type oc_SetAppPreferredLanguageResponse;
static const OC_Type oc_SetNowPlayingRequest;
static const OC_Type oc_SetNowPlayingResponse;
static const OC_Type oc_SuspendDelayRequest;
static const OC_Type oc_SuspendDelayResponse;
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
static const OC_Field fields_CancelSuspendDelayRequest[] = {
    {"id", offsetof(OHAbility_CancelSuspendDelayRequest, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_CancelSuspendDelayRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_CancelSuspendDelayRequest),
                                                     fields_CancelSuspendDelayRequest, 1, NULL};
OHAbility_CancelSuspendDelayRequest *
OHAbility_CancelSuspendDelayRequest_Clone(const OHAbility_CancelSuspendDelayRequest *value) {
    return oc_clone(&oc_CancelSuspendDelayRequest, value);
}
void OHAbility_CancelSuspendDelayRequest_Clear(OHAbility_CancelSuspendDelayRequest *value) {
    oc_clear(&oc_CancelSuspendDelayRequest, value);
}
void OHAbility_CancelSuspendDelayRequest_Destroy(OHAbility_CancelSuspendDelayRequest *value) {
    oc_destroy(&oc_CancelSuspendDelayRequest, value);
}
static const OC_Field fields_CancelSuspendDelayResponse[] = {
    {"accepted", offsetof(OHAbility_CancelSuspendDelayResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_CancelSuspendDelayResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_CancelSuspendDelayResponse),
                                                      fields_CancelSuspendDelayResponse, 1, NULL};
OHAbility_CancelSuspendDelayResponse *
OHAbility_CancelSuspendDelayResponse_Clone(const OHAbility_CancelSuspendDelayResponse *value) {
    return oc_clone(&oc_CancelSuspendDelayResponse, value);
}
void OHAbility_CancelSuspendDelayResponse_Clear(OHAbility_CancelSuspendDelayResponse *value) {
    oc_clear(&oc_CancelSuspendDelayResponse, value);
}
void OHAbility_CancelSuspendDelayResponse_Destroy(OHAbility_CancelSuspendDelayResponse *value) {
    oc_destroy(&oc_CancelSuspendDelayResponse, value);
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
static const OC_Type oc_GetLocaleRegionRequest = {
    OC_OBJECT, sizeof(OHAbility_GetLocaleRegionRequest), NULL, 0, NULL};
OHAbility_GetLocaleRegionRequest *
OHAbility_GetLocaleRegionRequest_Clone(const OHAbility_GetLocaleRegionRequest *value) {
    return oc_clone(&oc_GetLocaleRegionRequest, value);
}
void OHAbility_GetLocaleRegionRequest_Clear(OHAbility_GetLocaleRegionRequest *value) {
    oc_clear(&oc_GetLocaleRegionRequest, value);
}
void OHAbility_GetLocaleRegionRequest_Destroy(OHAbility_GetLocaleRegionRequest *value) {
    oc_destroy(&oc_GetLocaleRegionRequest, value);
}
static const OC_Field fields_GetLocaleRegionResponse[] = {
    {"locale", offsetof(OHAbility_GetLocaleRegionResponse, locale), OC_REQUIRED, &oc_string},
    {"firstWeekday", offsetof(OHAbility_GetLocaleRegionResponse, first_weekday), OC_REQUIRED,
     &oc_i32},
    {"hourCycle", offsetof(OHAbility_GetLocaleRegionResponse, hour_cycle), OC_REQUIRED, &oc_i32},
    {"appPreferredLanguage", offsetof(OHAbility_GetLocaleRegionResponse, app_preferred_language),
     OC_REQUIRED, &oc_string},
};
static const OC_Type oc_GetLocaleRegionResponse = {
    OC_OBJECT, sizeof(OHAbility_GetLocaleRegionResponse), fields_GetLocaleRegionResponse, 4, NULL};
OHAbility_GetLocaleRegionResponse *
OHAbility_GetLocaleRegionResponse_Clone(const OHAbility_GetLocaleRegionResponse *value) {
    return oc_clone(&oc_GetLocaleRegionResponse, value);
}
void OHAbility_GetLocaleRegionResponse_Clear(OHAbility_GetLocaleRegionResponse *value) {
    oc_clear(&oc_GetLocaleRegionResponse, value);
}
void OHAbility_GetLocaleRegionResponse_Destroy(OHAbility_GetLocaleRegionResponse *value) {
    oc_destroy(&oc_GetLocaleRegionResponse, value);
}
static const OC_Type oc_GetNetworkStatusRequest = {
    OC_OBJECT, sizeof(OHAbility_GetNetworkStatusRequest), NULL, 0, NULL};
OHAbility_GetNetworkStatusRequest *
OHAbility_GetNetworkStatusRequest_Clone(const OHAbility_GetNetworkStatusRequest *value) {
    return oc_clone(&oc_GetNetworkStatusRequest, value);
}
void OHAbility_GetNetworkStatusRequest_Clear(OHAbility_GetNetworkStatusRequest *value) {
    oc_clear(&oc_GetNetworkStatusRequest, value);
}
void OHAbility_GetNetworkStatusRequest_Destroy(OHAbility_GetNetworkStatusRequest *value) {
    oc_destroy(&oc_GetNetworkStatusRequest, value);
}
static const OC_Field fields_GetNetworkStatusResponse[] = {
    {"online", offsetof(OHAbility_GetNetworkStatusResponse, online), OC_REQUIRED, &oc_bool},
    {"metered", offsetof(OHAbility_GetNetworkStatusResponse, metered), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_GetNetworkStatusResponse = {OC_OBJECT,
                                                    sizeof(OHAbility_GetNetworkStatusResponse),
                                                    fields_GetNetworkStatusResponse, 2, NULL};
OHAbility_GetNetworkStatusResponse *
OHAbility_GetNetworkStatusResponse_Clone(const OHAbility_GetNetworkStatusResponse *value) {
    return oc_clone(&oc_GetNetworkStatusResponse, value);
}
void OHAbility_GetNetworkStatusResponse_Clear(OHAbility_GetNetworkStatusResponse *value) {
    oc_clear(&oc_GetNetworkStatusResponse, value);
}
void OHAbility_GetNetworkStatusResponse_Destroy(OHAbility_GetNetworkStatusResponse *value) {
    oc_destroy(&oc_GetNetworkStatusResponse, value);
}
static const OC_Type oc_GetPackageInfoRequest = {OC_OBJECT, sizeof(OHAbility_GetPackageInfoRequest),
                                                 NULL, 0, NULL};
OHAbility_GetPackageInfoRequest *
OHAbility_GetPackageInfoRequest_Clone(const OHAbility_GetPackageInfoRequest *value) {
    return oc_clone(&oc_GetPackageInfoRequest, value);
}
void OHAbility_GetPackageInfoRequest_Clear(OHAbility_GetPackageInfoRequest *value) {
    oc_clear(&oc_GetPackageInfoRequest, value);
}
void OHAbility_GetPackageInfoRequest_Destroy(OHAbility_GetPackageInfoRequest *value) {
    oc_destroy(&oc_GetPackageInfoRequest, value);
}
static const OC_Field fields_GetPackageInfoResponse[] = {
    {"identifier", offsetof(OHAbility_GetPackageInfoResponse, identifier), OC_REQUIRED, &oc_string},
    {"name", offsetof(OHAbility_GetPackageInfoResponse, name), OC_REQUIRED, &oc_string},
    {"version", offsetof(OHAbility_GetPackageInfoResponse, version), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_GetPackageInfoResponse = {
    OC_OBJECT, sizeof(OHAbility_GetPackageInfoResponse), fields_GetPackageInfoResponse, 3, NULL};
OHAbility_GetPackageInfoResponse *
OHAbility_GetPackageInfoResponse_Clone(const OHAbility_GetPackageInfoResponse *value) {
    return oc_clone(&oc_GetPackageInfoResponse, value);
}
void OHAbility_GetPackageInfoResponse_Clear(OHAbility_GetPackageInfoResponse *value) {
    oc_clear(&oc_GetPackageInfoResponse, value);
}
void OHAbility_GetPackageInfoResponse_Destroy(OHAbility_GetPackageInfoResponse *value) {
    oc_destroy(&oc_GetPackageInfoResponse, value);
}
static const OC_Type oc_GetPowerStatusRequest = {OC_OBJECT, sizeof(OHAbility_GetPowerStatusRequest),
                                                 NULL, 0, NULL};
OHAbility_GetPowerStatusRequest *
OHAbility_GetPowerStatusRequest_Clone(const OHAbility_GetPowerStatusRequest *value) {
    return oc_clone(&oc_GetPowerStatusRequest, value);
}
void OHAbility_GetPowerStatusRequest_Clear(OHAbility_GetPowerStatusRequest *value) {
    oc_clear(&oc_GetPowerStatusRequest, value);
}
void OHAbility_GetPowerStatusRequest_Destroy(OHAbility_GetPowerStatusRequest *value) {
    oc_destroy(&oc_GetPowerStatusRequest, value);
}
static const OC_Field fields_GetPowerStatusResponse[] = {
    {"onBattery", offsetof(OHAbility_GetPowerStatusResponse, on_battery), OC_REQUIRED, &oc_bool},
    {"hasBattery", offsetof(OHAbility_GetPowerStatusResponse, has_battery), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_GetPowerStatusResponse = {
    OC_OBJECT, sizeof(OHAbility_GetPowerStatusResponse), fields_GetPowerStatusResponse, 2, NULL};
OHAbility_GetPowerStatusResponse *
OHAbility_GetPowerStatusResponse_Clone(const OHAbility_GetPowerStatusResponse *value) {
    return oc_clone(&oc_GetPowerStatusResponse, value);
}
void OHAbility_GetPowerStatusResponse_Clear(OHAbility_GetPowerStatusResponse *value) {
    oc_clear(&oc_GetPowerStatusResponse, value);
}
void OHAbility_GetPowerStatusResponse_Destroy(OHAbility_GetPowerStatusResponse *value) {
    oc_destroy(&oc_GetPowerStatusResponse, value);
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
static const OC_Field fields_MediaCommandEvent[] = {
    {"command", offsetof(OHAbility_MediaCommandEvent, command), OC_REQUIRED, &oc_string},
    {"positionMs", offsetof(OHAbility_MediaCommandEvent, position_ms), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_MediaCommandEvent = {OC_OBJECT, sizeof(OHAbility_MediaCommandEvent),
                                             fields_MediaCommandEvent, 2, NULL};
OHAbility_MediaCommandEvent *
OHAbility_MediaCommandEvent_Clone(const OHAbility_MediaCommandEvent *value) {
    return oc_clone(&oc_MediaCommandEvent, value);
}
void OHAbility_MediaCommandEvent_Clear(OHAbility_MediaCommandEvent *value) {
    oc_clear(&oc_MediaCommandEvent, value);
}
void OHAbility_MediaCommandEvent_Destroy(OHAbility_MediaCommandEvent *value) {
    oc_destroy(&oc_MediaCommandEvent, value);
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
static const OC_Field fields_SetAppPreferredLanguageRequest[] = {
    {"tag", offsetof(OHAbility_SetAppPreferredLanguageRequest, tag), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_SetAppPreferredLanguageRequest = {
    OC_OBJECT, sizeof(OHAbility_SetAppPreferredLanguageRequest),
    fields_SetAppPreferredLanguageRequest, 1, NULL};
OHAbility_SetAppPreferredLanguageRequest *OHAbility_SetAppPreferredLanguageRequest_Clone(
    const OHAbility_SetAppPreferredLanguageRequest *value) {
    return oc_clone(&oc_SetAppPreferredLanguageRequest, value);
}
void OHAbility_SetAppPreferredLanguageRequest_Clear(
    OHAbility_SetAppPreferredLanguageRequest *value) {
    oc_clear(&oc_SetAppPreferredLanguageRequest, value);
}
void OHAbility_SetAppPreferredLanguageRequest_Destroy(
    OHAbility_SetAppPreferredLanguageRequest *value) {
    oc_destroy(&oc_SetAppPreferredLanguageRequest, value);
}
static const OC_Field fields_SetAppPreferredLanguageResponse[] = {
    {"kept", offsetof(OHAbility_SetAppPreferredLanguageResponse, kept), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_SetAppPreferredLanguageResponse = {
    OC_OBJECT, sizeof(OHAbility_SetAppPreferredLanguageResponse),
    fields_SetAppPreferredLanguageResponse, 1, NULL};
OHAbility_SetAppPreferredLanguageResponse *OHAbility_SetAppPreferredLanguageResponse_Clone(
    const OHAbility_SetAppPreferredLanguageResponse *value) {
    return oc_clone(&oc_SetAppPreferredLanguageResponse, value);
}
void OHAbility_SetAppPreferredLanguageResponse_Clear(
    OHAbility_SetAppPreferredLanguageResponse *value) {
    oc_clear(&oc_SetAppPreferredLanguageResponse, value);
}
void OHAbility_SetAppPreferredLanguageResponse_Destroy(
    OHAbility_SetAppPreferredLanguageResponse *value) {
    oc_destroy(&oc_SetAppPreferredLanguageResponse, value);
}
static const OC_Field fields_SetNowPlayingRequest[] = {
    {"active", offsetof(OHAbility_SetNowPlayingRequest, active), OC_REQUIRED, &oc_bool},
    {"title", offsetof(OHAbility_SetNowPlayingRequest, title), OC_REQUIRED, &oc_string},
    {"artist", offsetof(OHAbility_SetNowPlayingRequest, artist), OC_REQUIRED, &oc_string},
    {"album", offsetof(OHAbility_SetNowPlayingRequest, album), OC_REQUIRED, &oc_string},
    {"artwork", offsetof(OHAbility_SetNowPlayingRequest, artwork),
     offsetof(OHAbility_SetNowPlayingRequest, has_artwork), &oc_bytes},
    {"state", offsetof(OHAbility_SetNowPlayingRequest, state), OC_REQUIRED, &oc_string},
    {"durationMs", offsetof(OHAbility_SetNowPlayingRequest, duration_ms), OC_REQUIRED, &oc_i64},
    {"positionMs", offsetof(OHAbility_SetNowPlayingRequest, position_ms), OC_REQUIRED, &oc_i64},
    {"rate", offsetof(OHAbility_SetNowPlayingRequest, rate), OC_REQUIRED, &oc_f64},
    {"commands", offsetof(OHAbility_SetNowPlayingRequest, commands), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_SetNowPlayingRequest = {OC_OBJECT, sizeof(OHAbility_SetNowPlayingRequest),
                                                fields_SetNowPlayingRequest, 10, NULL};
OHAbility_SetNowPlayingRequest *
OHAbility_SetNowPlayingRequest_Clone(const OHAbility_SetNowPlayingRequest *value) {
    return oc_clone(&oc_SetNowPlayingRequest, value);
}
void OHAbility_SetNowPlayingRequest_Clear(OHAbility_SetNowPlayingRequest *value) {
    oc_clear(&oc_SetNowPlayingRequest, value);
}
void OHAbility_SetNowPlayingRequest_Destroy(OHAbility_SetNowPlayingRequest *value) {
    oc_destroy(&oc_SetNowPlayingRequest, value);
}
static const OC_Field fields_SetNowPlayingResponse[] = {
    {"accepted", offsetof(OHAbility_SetNowPlayingResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_SetNowPlayingResponse = {OC_OBJECT, sizeof(OHAbility_SetNowPlayingResponse),
                                                 fields_SetNowPlayingResponse, 1, NULL};
OHAbility_SetNowPlayingResponse *
OHAbility_SetNowPlayingResponse_Clone(const OHAbility_SetNowPlayingResponse *value) {
    return oc_clone(&oc_SetNowPlayingResponse, value);
}
void OHAbility_SetNowPlayingResponse_Clear(OHAbility_SetNowPlayingResponse *value) {
    oc_clear(&oc_SetNowPlayingResponse, value);
}
void OHAbility_SetNowPlayingResponse_Destroy(OHAbility_SetNowPlayingResponse *value) {
    oc_destroy(&oc_SetNowPlayingResponse, value);
}
static const OC_Field fields_SuspendDelayRequest[] = {
    {"reason", offsetof(OHAbility_SuspendDelayRequest, reason), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_SuspendDelayRequest = {OC_OBJECT, sizeof(OHAbility_SuspendDelayRequest),
                                               fields_SuspendDelayRequest, 1, NULL};
OHAbility_SuspendDelayRequest *
OHAbility_SuspendDelayRequest_Clone(const OHAbility_SuspendDelayRequest *value) {
    return oc_clone(&oc_SuspendDelayRequest, value);
}
void OHAbility_SuspendDelayRequest_Clear(OHAbility_SuspendDelayRequest *value) {
    oc_clear(&oc_SuspendDelayRequest, value);
}
void OHAbility_SuspendDelayRequest_Destroy(OHAbility_SuspendDelayRequest *value) {
    oc_destroy(&oc_SuspendDelayRequest, value);
}
static const OC_Field fields_SuspendDelayResponse[] = {
    {"id", offsetof(OHAbility_SuspendDelayResponse, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_SuspendDelayResponse = {OC_OBJECT, sizeof(OHAbility_SuspendDelayResponse),
                                                fields_SuspendDelayResponse, 1, NULL};
OHAbility_SuspendDelayResponse *
OHAbility_SuspendDelayResponse_Clone(const OHAbility_SuspendDelayResponse *value) {
    return oc_clone(&oc_SuspendDelayResponse, value);
}
void OHAbility_SuspendDelayResponse_Clear(OHAbility_SuspendDelayResponse *value) {
    oc_clear(&oc_SuspendDelayResponse, value);
}
void OHAbility_SuspendDelayResponse_Destroy(OHAbility_SuspendDelayResponse *value) {
    oc_destroy(&oc_SuspendDelayResponse, value);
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
    OHAbility_CancelSuspendDelayResponse_Completion fn;
    void *data;
} Completion_CancelSuspendDelayResponse;
static void completed_CancelSuspendDelayResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_CancelSuspendDelayResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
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
    OHAbility_GetLocaleRegionResponse_Completion fn;
    void *data;
} Completion_GetLocaleRegionResponse;
static void completed_GetLocaleRegionResponse(int status, const void *value, const char *error,
                                              void *data) {
    Completion_GetLocaleRegionResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetNetworkStatusResponse_Completion fn;
    void *data;
} Completion_GetNetworkStatusResponse;
static void completed_GetNetworkStatusResponse(int status, const void *value, const char *error,
                                               void *data) {
    Completion_GetNetworkStatusResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetPackageInfoResponse_Completion fn;
    void *data;
} Completion_GetPackageInfoResponse;
static void completed_GetPackageInfoResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_GetPackageInfoResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_GetPowerStatusResponse_Completion fn;
    void *data;
} Completion_GetPowerStatusResponse;
static void completed_GetPowerStatusResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_GetPowerStatusResponse *ctx = data;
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
typedef struct {
    OHAbility_SetAppPreferredLanguageResponse_Completion fn;
    void *data;
} Completion_SetAppPreferredLanguageResponse;
static void completed_SetAppPreferredLanguageResponse(int status, const void *value,
                                                      const char *error, void *data) {
    Completion_SetAppPreferredLanguageResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_SetNowPlayingResponse_Completion fn;
    void *data;
} Completion_SetNowPlayingResponse;
static void completed_SetNowPlayingResponse(int status, const void *value, const char *error,
                                            void *data) {
    Completion_SetNowPlayingResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_SuspendDelayResponse_Completion fn;
    void *data;
} Completion_SuspendDelayResponse;
static void completed_SuspendDelayResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_SuspendDelayResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_CancelSuspendDelay = {
    "ohos.system-state", "cancel-suspend-delay", "ohos.system-state.CancelSuspendDelayRequest",
    "ohos.system-state.CancelSuspendDelayResponse"};
int OHAbility_SystemState_CancelSuspendDelay(
    const OHAbility_CancelSuspendDelayRequest *request, const OHAbility_CallOptions *options,
    OHAbility_CancelSuspendDelayResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_CancelSuspendDelayResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_CancelSuspendDelay, &oc_CancelSuspendDelayRequest,
                          &oc_CancelSuspendDelayResponse, request, options,
                          completed_CancelSuspendDelayResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_CancelSuspendDelayPromise(napi_env env,
                                                const OHAbility_CancelSuspendDelayRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CancelSuspendDelay, &oc_CancelSuspendDelayRequest, request,
                      options, 0);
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
static const OHAbility_BridgeMethod method_GetLocaleRegion = {
    "ohos.system-state", "get-locale-region", "ohos.system-state.GetLocaleRegionRequest",
    "ohos.system-state.GetLocaleRegionResponse"};
int OHAbility_SystemState_GetLocaleRegion(const OHAbility_GetLocaleRegionRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_GetLocaleRegionResponse_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetLocaleRegionResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetLocaleRegion, &oc_GetLocaleRegionRequest, &oc_GetLocaleRegionResponse,
                 request, options, completed_GetLocaleRegionResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetLocaleRegionPromise(napi_env env,
                                             const OHAbility_GetLocaleRegionRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetLocaleRegion, &oc_GetLocaleRegionRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_GetNetworkStatus = {
    "ohos.system-state", "get-network-status", "ohos.system-state.GetNetworkStatusRequest",
    "ohos.system-state.GetNetworkStatusResponse"};
int OHAbility_SystemState_GetNetworkStatus(const OHAbility_GetNetworkStatusRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_GetNetworkStatusResponse_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetNetworkStatusResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetNetworkStatus, &oc_GetNetworkStatusRequest,
                          &oc_GetNetworkStatusResponse, request, options,
                          completed_GetNetworkStatusResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetNetworkStatusPromise(napi_env env,
                                              const OHAbility_GetNetworkStatusRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetNetworkStatus, &oc_GetNetworkStatusRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_GetPackageInfo = {
    "ohos.system-state", "get-package-info", "ohos.system-state.GetPackageInfoRequest",
    "ohos.system-state.GetPackageInfoResponse"};
int OHAbility_SystemState_GetPackageInfo(const OHAbility_GetPackageInfoRequest *request,
                                         const OHAbility_CallOptions *options,
                                         OHAbility_GetPackageInfoResponse_Completion completion,
                                         void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetPackageInfoResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetPackageInfo, &oc_GetPackageInfoRequest, &oc_GetPackageInfoResponse,
                 request, options, completed_GetPackageInfoResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetPackageInfoPromise(napi_env env,
                                            const OHAbility_GetPackageInfoRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetPackageInfo, &oc_GetPackageInfoRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetPowerStatus = {
    "ohos.system-state", "get-power-status", "ohos.system-state.GetPowerStatusRequest",
    "ohos.system-state.GetPowerStatusResponse"};
int OHAbility_SystemState_GetPowerStatus(const OHAbility_GetPowerStatusRequest *request,
                                         const OHAbility_CallOptions *options,
                                         OHAbility_GetPowerStatusResponse_Completion completion,
                                         void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_GetPowerStatusResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetPowerStatus, &oc_GetPowerStatusRequest, &oc_GetPowerStatusResponse,
                 request, options, completed_GetPowerStatusResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_GetPowerStatusPromise(napi_env env,
                                            const OHAbility_GetPowerStatusRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetPowerStatus, &oc_GetPowerStatusRequest, request, options, 0);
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
static const OHAbility_BridgeMethod method_RequestSuspendDelay = {
    "ohos.system-state", "request-suspend-delay", "ohos.system-state.SuspendDelayRequest",
    "ohos.system-state.SuspendDelayResponse"};
int OHAbility_SystemState_RequestSuspendDelay(const OHAbility_SuspendDelayRequest *request,
                                              const OHAbility_CallOptions *options,
                                              OHAbility_SuspendDelayResponse_Completion completion,
                                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_SuspendDelayResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_RequestSuspendDelay, &oc_SuspendDelayRequest, &oc_SuspendDelayResponse,
                 request, options, completed_SuspendDelayResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_SystemState_RequestSuspendDelayPromise(napi_env env,
                                                 const OHAbility_SuspendDelayRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_RequestSuspendDelay, &oc_SuspendDelayRequest, request, options,
                      0);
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
static const OHAbility_BridgeMethod method_SetAppPreferredLanguage = {
    "ohos.system-state", "set-app-preferred-language",
    "ohos.system-state.SetAppPreferredLanguageRequest",
    "ohos.system-state.SetAppPreferredLanguageResponse"};
int OHAbility_SystemState_SetAppPreferredLanguage(
    const OHAbility_SetAppPreferredLanguageRequest *request, const OHAbility_CallOptions *options,
    OHAbility_SetAppPreferredLanguageResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_SetAppPreferredLanguageResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetAppPreferredLanguage, &oc_SetAppPreferredLanguageRequest,
                          &oc_SetAppPreferredLanguageResponse, request, options,
                          completed_SetAppPreferredLanguageResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_SetAppPreferredLanguagePromise(
    napi_env env, const OHAbility_SetAppPreferredLanguageRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetAppPreferredLanguage, &oc_SetAppPreferredLanguageRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_SetNowPlaying = {
    "ohos.system-state", "set-now-playing", "ohos.system-state.SetNowPlayingRequest",
    "ohos.system-state.SetNowPlayingResponse"};
int OHAbility_SystemState_SetNowPlaying(const OHAbility_SetNowPlayingRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_SetNowPlayingResponse_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_SetNowPlayingResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetNowPlaying, &oc_SetNowPlayingRequest, &oc_SetNowPlayingResponse,
                 request, options, completed_SetNowPlayingResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_SystemState_SetNowPlayingPromise(napi_env env,
                                                      const OHAbility_SetNowPlayingRequest *request,
                                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetNowPlaying, &oc_SetNowPlayingRequest, request, options, 0);
}
static int reply_StateChanged(const bool *response, void *context) {
    return oc_reply(response, context);
}
static int reply_MediaCommand(const bool *response, void *context) {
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
    if (!strcmp(event, "media-command")) {
        if (!oc_named(request_type, response_type, "ohos.system-state.MediaCommandEvent",
                      "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_MediaCommandEvent request = {0};
        int status = oc_decode(env, &oc_MediaCommandEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_media_command)
            handlers.on_media_command(&request, reply_MediaCommand, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_MediaCommandEvent, &request);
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
