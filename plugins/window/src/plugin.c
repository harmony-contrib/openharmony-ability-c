/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_window.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AvoidAreaRequest;
static const OC_Type oc_AvoidAreaResponse;
static const OC_Type oc_CursorIconRequest;
static const OC_Type oc_CursorVisibleRequest;
static const OC_Type oc_CustomCursorRequest;
static const OC_Type oc_DecorationFlagsRequest;
static const OC_Type oc_ImePositionRequest;
static const OC_Type oc_ImePositionResponse;
static const OC_Type oc_RawAvoidArea;
static const OC_Type oc_RawRect;
static const OC_Type oc_RealWindowIdResponse;
static const OC_Type oc_WindowAcknowledgement;
static const OC_Type oc_WindowBlurRequest;
static const OC_Type oc_WindowCloseRequested;
static const OC_Type oc_WindowCloseResponse;
static const OC_Type oc_WindowColorRequest;
static const OC_Type oc_WindowCreateRequest;
static const OC_Type oc_WindowCreateResponse;
static const OC_Type oc_WindowDecorationsRequest;
static const OC_Type oc_WindowDisplayBoundsRequest;
static const OC_Type oc_WindowDisplayGeometry;
static const OC_Type oc_WindowDraggableRequest;
static const OC_Type oc_WindowFocusableRequest;
static const OC_Type oc_WindowFullscreenRequest;
static const OC_Type oc_WindowIconRequest;
static const OC_Type oc_WindowIdRequest;
static const OC_Type oc_WindowInputRegionRequest;
static const OC_Type oc_WindowKeepScreenOnRequest;
static const OC_Type oc_WindowLimitsRequest;
static const OC_Type oc_WindowMoveRequest;
static const OC_Type oc_WindowMoveRequested;
static const OC_Type oc_WindowMoveResponse;
static const OC_Type oc_WindowPrivacyRequest;
static const OC_Type oc_WindowPromptChoiceRequest;
static const OC_Type oc_WindowPromptChoiceResponse;
static const OC_Type oc_WindowPromptRequest;
static const OC_Type oc_WindowPromptResponse;
static const OC_Type oc_WindowResizeRequest;
static const OC_Type oc_WindowShadowRequest;
static const OC_Type oc_WindowStackRequest;
static const OC_Type oc_WindowStackResponse;
static const OC_Type oc_WindowStateResponse;
static const OC_Type oc_WindowStatusBarRequest;
static const OC_Type oc_WindowTitleButtonRectResponse;
static const OC_Type oc_WindowTitleRequest;
static const OC_Type oc_WindowTopmostRequest;
static const OC_Type oc_WindowTouchableRequest;
static const OC_Type oc_list_VecRawRect = {OC_LIST, sizeof(OHAbility_RawRectList), NULL, 0,
                                           &oc_RawRect};
static const OC_Field fields_AvoidAreaRequest[] = {
    {"areaType", offsetof(OHAbility_AvoidAreaRequest, area_type), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_AvoidAreaRequest = {OC_OBJECT, sizeof(OHAbility_AvoidAreaRequest),
                                            fields_AvoidAreaRequest, 1, NULL};
OHAbility_AvoidAreaRequest *
OHAbility_AvoidAreaRequest_Clone(const OHAbility_AvoidAreaRequest *value) {
    return oc_clone(&oc_AvoidAreaRequest, value);
}
void OHAbility_AvoidAreaRequest_Clear(OHAbility_AvoidAreaRequest *value) {
    oc_clear(&oc_AvoidAreaRequest, value);
}
void OHAbility_AvoidAreaRequest_Destroy(OHAbility_AvoidAreaRequest *value) {
    oc_destroy(&oc_AvoidAreaRequest, value);
}
static const OC_Field fields_AvoidAreaResponse[] = {
    {"area", offsetof(OHAbility_AvoidAreaResponse, area), OC_REQUIRED, &oc_RawAvoidArea},
};
static const OC_Type oc_AvoidAreaResponse = {OC_OBJECT, sizeof(OHAbility_AvoidAreaResponse),
                                             fields_AvoidAreaResponse, 1, NULL};
OHAbility_AvoidAreaResponse *
OHAbility_AvoidAreaResponse_Clone(const OHAbility_AvoidAreaResponse *value) {
    return oc_clone(&oc_AvoidAreaResponse, value);
}
void OHAbility_AvoidAreaResponse_Clear(OHAbility_AvoidAreaResponse *value) {
    oc_clear(&oc_AvoidAreaResponse, value);
}
void OHAbility_AvoidAreaResponse_Destroy(OHAbility_AvoidAreaResponse *value) {
    oc_destroy(&oc_AvoidAreaResponse, value);
}
static const OC_Field fields_CursorIconRequest[] = {
    {"windowId", offsetof(OHAbility_CursorIconRequest, window_id), OC_REQUIRED, &oc_i64},
    {"style", offsetof(OHAbility_CursorIconRequest, style), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_CursorIconRequest = {OC_OBJECT, sizeof(OHAbility_CursorIconRequest),
                                             fields_CursorIconRequest, 2, NULL};
OHAbility_CursorIconRequest *
OHAbility_CursorIconRequest_Clone(const OHAbility_CursorIconRequest *value) {
    return oc_clone(&oc_CursorIconRequest, value);
}
void OHAbility_CursorIconRequest_Clear(OHAbility_CursorIconRequest *value) {
    oc_clear(&oc_CursorIconRequest, value);
}
void OHAbility_CursorIconRequest_Destroy(OHAbility_CursorIconRequest *value) {
    oc_destroy(&oc_CursorIconRequest, value);
}
static const OC_Field fields_CursorVisibleRequest[] = {
    {"visible", offsetof(OHAbility_CursorVisibleRequest, visible), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_CursorVisibleRequest = {OC_OBJECT, sizeof(OHAbility_CursorVisibleRequest),
                                                fields_CursorVisibleRequest, 1, NULL};
OHAbility_CursorVisibleRequest *
OHAbility_CursorVisibleRequest_Clone(const OHAbility_CursorVisibleRequest *value) {
    return oc_clone(&oc_CursorVisibleRequest, value);
}
void OHAbility_CursorVisibleRequest_Clear(OHAbility_CursorVisibleRequest *value) {
    oc_clear(&oc_CursorVisibleRequest, value);
}
void OHAbility_CursorVisibleRequest_Destroy(OHAbility_CursorVisibleRequest *value) {
    oc_destroy(&oc_CursorVisibleRequest, value);
}
static const OC_Field fields_CustomCursorRequest[] = {
    {"windowId", offsetof(OHAbility_CustomCursorRequest, window_id), OC_REQUIRED, &oc_i64},
    {"rgba", offsetof(OHAbility_CustomCursorRequest, rgba), OC_REQUIRED, &oc_bytes},
    {"width", offsetof(OHAbility_CustomCursorRequest, width), OC_REQUIRED, &oc_u32},
    {"height", offsetof(OHAbility_CustomCursorRequest, height), OC_REQUIRED, &oc_u32},
    {"hotspotX", offsetof(OHAbility_CustomCursorRequest, hotspot_x), OC_REQUIRED, &oc_u32},
    {"hotspotY", offsetof(OHAbility_CustomCursorRequest, hotspot_y), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_CustomCursorRequest = {OC_OBJECT, sizeof(OHAbility_CustomCursorRequest),
                                               fields_CustomCursorRequest, 6, NULL};
OHAbility_CustomCursorRequest *
OHAbility_CustomCursorRequest_Clone(const OHAbility_CustomCursorRequest *value) {
    return oc_clone(&oc_CustomCursorRequest, value);
}
void OHAbility_CustomCursorRequest_Clear(OHAbility_CustomCursorRequest *value) {
    oc_clear(&oc_CustomCursorRequest, value);
}
void OHAbility_CustomCursorRequest_Destroy(OHAbility_CustomCursorRequest *value) {
    oc_destroy(&oc_CustomCursorRequest, value);
}
static const OC_Field fields_DecorationFlagsRequest[] = {
    {"windowId", offsetof(OHAbility_DecorationFlagsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"flags", offsetof(OHAbility_DecorationFlagsRequest, flags), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_DecorationFlagsRequest = {
    OC_OBJECT, sizeof(OHAbility_DecorationFlagsRequest), fields_DecorationFlagsRequest, 2, NULL};
OHAbility_DecorationFlagsRequest *
OHAbility_DecorationFlagsRequest_Clone(const OHAbility_DecorationFlagsRequest *value) {
    return oc_clone(&oc_DecorationFlagsRequest, value);
}
void OHAbility_DecorationFlagsRequest_Clear(OHAbility_DecorationFlagsRequest *value) {
    oc_clear(&oc_DecorationFlagsRequest, value);
}
void OHAbility_DecorationFlagsRequest_Destroy(OHAbility_DecorationFlagsRequest *value) {
    oc_destroy(&oc_DecorationFlagsRequest, value);
}
static const OC_Field fields_ImePositionRequest[] = {
    {"windowId", offsetof(OHAbility_ImePositionRequest, window_id), OC_REQUIRED, &oc_i64},
    {"x", offsetof(OHAbility_ImePositionRequest, x), OC_REQUIRED, &oc_i64},
    {"y", offsetof(OHAbility_ImePositionRequest, y), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_ImePositionRequest = {OC_OBJECT, sizeof(OHAbility_ImePositionRequest),
                                              fields_ImePositionRequest, 3, NULL};
OHAbility_ImePositionRequest *
OHAbility_ImePositionRequest_Clone(const OHAbility_ImePositionRequest *value) {
    return oc_clone(&oc_ImePositionRequest, value);
}
void OHAbility_ImePositionRequest_Clear(OHAbility_ImePositionRequest *value) {
    oc_clear(&oc_ImePositionRequest, value);
}
void OHAbility_ImePositionRequest_Destroy(OHAbility_ImePositionRequest *value) {
    oc_destroy(&oc_ImePositionRequest, value);
}
static const OC_Field fields_ImePositionResponse[] = {
    {"ok", offsetof(OHAbility_ImePositionResponse, ok), OC_REQUIRED, &oc_bool},
    {"code", offsetof(OHAbility_ImePositionResponse, code), OC_REQUIRED, &oc_i32},
    {"message", offsetof(OHAbility_ImePositionResponse, message), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ImePositionResponse = {OC_OBJECT, sizeof(OHAbility_ImePositionResponse),
                                               fields_ImePositionResponse, 3, NULL};
OHAbility_ImePositionResponse *
OHAbility_ImePositionResponse_Clone(const OHAbility_ImePositionResponse *value) {
    return oc_clone(&oc_ImePositionResponse, value);
}
void OHAbility_ImePositionResponse_Clear(OHAbility_ImePositionResponse *value) {
    oc_clear(&oc_ImePositionResponse, value);
}
void OHAbility_ImePositionResponse_Destroy(OHAbility_ImePositionResponse *value) {
    oc_destroy(&oc_ImePositionResponse, value);
}
static const OC_Field fields_RawAvoidArea[] = {
    {"visible", offsetof(OHAbility_RawAvoidArea, visible), OC_REQUIRED, &oc_bool},
    {"leftRect", offsetof(OHAbility_RawAvoidArea, left_rect), OC_REQUIRED, &oc_RawRect},
    {"topRect", offsetof(OHAbility_RawAvoidArea, top_rect), OC_REQUIRED, &oc_RawRect},
    {"rightRect", offsetof(OHAbility_RawAvoidArea, right_rect), OC_REQUIRED, &oc_RawRect},
    {"bottomRect", offsetof(OHAbility_RawAvoidArea, bottom_rect), OC_REQUIRED, &oc_RawRect},
};
static const OC_Type oc_RawAvoidArea = {OC_OBJECT, sizeof(OHAbility_RawAvoidArea),
                                        fields_RawAvoidArea, 5, NULL};
OHAbility_RawAvoidArea *OHAbility_RawAvoidArea_Clone(const OHAbility_RawAvoidArea *value) {
    return oc_clone(&oc_RawAvoidArea, value);
}
void OHAbility_RawAvoidArea_Clear(OHAbility_RawAvoidArea *value) {
    oc_clear(&oc_RawAvoidArea, value);
}
void OHAbility_RawAvoidArea_Destroy(OHAbility_RawAvoidArea *value) {
    oc_destroy(&oc_RawAvoidArea, value);
}
static const OC_Field fields_RawRect[] = {
    {"top", offsetof(OHAbility_RawRect, top), OC_REQUIRED, &oc_i32},
    {"left", offsetof(OHAbility_RawRect, left), OC_REQUIRED, &oc_i32},
    {"width", offsetof(OHAbility_RawRect, width), OC_REQUIRED, &oc_i32},
    {"height", offsetof(OHAbility_RawRect, height), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_RawRect = {OC_OBJECT, sizeof(OHAbility_RawRect), fields_RawRect, 4, NULL};
OHAbility_RawRect *OHAbility_RawRect_Clone(const OHAbility_RawRect *value) {
    return oc_clone(&oc_RawRect, value);
}
void OHAbility_RawRect_Clear(OHAbility_RawRect *value) { oc_clear(&oc_RawRect, value); }
void OHAbility_RawRect_Destroy(OHAbility_RawRect *value) { oc_destroy(&oc_RawRect, value); }
static const OC_Field fields_RealWindowIdResponse[] = {
    {"windowId", offsetof(OHAbility_RealWindowIdResponse, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_RealWindowIdResponse = {OC_OBJECT, sizeof(OHAbility_RealWindowIdResponse),
                                                fields_RealWindowIdResponse, 1, NULL};
OHAbility_RealWindowIdResponse *
OHAbility_RealWindowIdResponse_Clone(const OHAbility_RealWindowIdResponse *value) {
    return oc_clone(&oc_RealWindowIdResponse, value);
}
void OHAbility_RealWindowIdResponse_Clear(OHAbility_RealWindowIdResponse *value) {
    oc_clear(&oc_RealWindowIdResponse, value);
}
void OHAbility_RealWindowIdResponse_Destroy(OHAbility_RealWindowIdResponse *value) {
    oc_destroy(&oc_RealWindowIdResponse, value);
}
static const OC_Field fields_WindowAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_WindowAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowAcknowledgement = {OC_OBJECT, sizeof(OHAbility_WindowAcknowledgement),
                                                 fields_WindowAcknowledgement, 1, NULL};
OHAbility_WindowAcknowledgement *
OHAbility_WindowAcknowledgement_Clone(const OHAbility_WindowAcknowledgement *value) {
    return oc_clone(&oc_WindowAcknowledgement, value);
}
void OHAbility_WindowAcknowledgement_Clear(OHAbility_WindowAcknowledgement *value) {
    oc_clear(&oc_WindowAcknowledgement, value);
}
void OHAbility_WindowAcknowledgement_Destroy(OHAbility_WindowAcknowledgement *value) {
    oc_destroy(&oc_WindowAcknowledgement, value);
}
static const OC_Field fields_WindowBlurRequest[] = {
    {"windowId", offsetof(OHAbility_WindowBlurRequest, window_id), OC_REQUIRED, &oc_i64},
    {"radius", offsetof(OHAbility_WindowBlurRequest, radius), OC_REQUIRED, &oc_f64},
};
static const OC_Type oc_WindowBlurRequest = {OC_OBJECT, sizeof(OHAbility_WindowBlurRequest),
                                             fields_WindowBlurRequest, 2, NULL};
OHAbility_WindowBlurRequest *
OHAbility_WindowBlurRequest_Clone(const OHAbility_WindowBlurRequest *value) {
    return oc_clone(&oc_WindowBlurRequest, value);
}
void OHAbility_WindowBlurRequest_Clear(OHAbility_WindowBlurRequest *value) {
    oc_clear(&oc_WindowBlurRequest, value);
}
void OHAbility_WindowBlurRequest_Destroy(OHAbility_WindowBlurRequest *value) {
    oc_destroy(&oc_WindowBlurRequest, value);
}
static const OC_Field fields_WindowCloseRequested[] = {
    {"windowId", offsetof(OHAbility_WindowCloseRequested, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowCloseRequested = {OC_OBJECT, sizeof(OHAbility_WindowCloseRequested),
                                                fields_WindowCloseRequested, 1, NULL};
OHAbility_WindowCloseRequested *
OHAbility_WindowCloseRequested_Clone(const OHAbility_WindowCloseRequested *value) {
    return oc_clone(&oc_WindowCloseRequested, value);
}
void OHAbility_WindowCloseRequested_Clear(OHAbility_WindowCloseRequested *value) {
    oc_clear(&oc_WindowCloseRequested, value);
}
void OHAbility_WindowCloseRequested_Destroy(OHAbility_WindowCloseRequested *value) {
    oc_destroy(&oc_WindowCloseRequested, value);
}
static const OC_Field fields_WindowCloseResponse[] = {
    {"preventClose", offsetof(OHAbility_WindowCloseResponse, prevent_close), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowCloseResponse = {OC_OBJECT, sizeof(OHAbility_WindowCloseResponse),
                                               fields_WindowCloseResponse, 1, NULL};
OHAbility_WindowCloseResponse *
OHAbility_WindowCloseResponse_Clone(const OHAbility_WindowCloseResponse *value) {
    return oc_clone(&oc_WindowCloseResponse, value);
}
void OHAbility_WindowCloseResponse_Clear(OHAbility_WindowCloseResponse *value) {
    oc_clear(&oc_WindowCloseResponse, value);
}
void OHAbility_WindowCloseResponse_Destroy(OHAbility_WindowCloseResponse *value) {
    oc_destroy(&oc_WindowCloseResponse, value);
}
static const OC_Field fields_WindowColorRequest[] = {
    {"windowId", offsetof(OHAbility_WindowColorRequest, window_id), OC_REQUIRED, &oc_i64},
    {"color", offsetof(OHAbility_WindowColorRequest, color), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WindowColorRequest = {OC_OBJECT, sizeof(OHAbility_WindowColorRequest),
                                              fields_WindowColorRequest, 2, NULL};
OHAbility_WindowColorRequest *
OHAbility_WindowColorRequest_Clone(const OHAbility_WindowColorRequest *value) {
    return oc_clone(&oc_WindowColorRequest, value);
}
void OHAbility_WindowColorRequest_Clear(OHAbility_WindowColorRequest *value) {
    oc_clear(&oc_WindowColorRequest, value);
}
void OHAbility_WindowColorRequest_Destroy(OHAbility_WindowColorRequest *value) {
    oc_destroy(&oc_WindowColorRequest, value);
}
static const OC_Field fields_WindowCreateRequest[] = {
    {"name", offsetof(OHAbility_WindowCreateRequest, name), OC_REQUIRED, &oc_string},
    {"width", offsetof(OHAbility_WindowCreateRequest, width), OC_REQUIRED, &oc_i32},
    {"height", offsetof(OHAbility_WindowCreateRequest, height), OC_REQUIRED, &oc_i32},
    {"x", offsetof(OHAbility_WindowCreateRequest, x), OC_REQUIRED, &oc_i32},
    {"y", offsetof(OHAbility_WindowCreateRequest, y), OC_REQUIRED, &oc_i32},
    {"decorations", offsetof(OHAbility_WindowCreateRequest, decorations), OC_REQUIRED, &oc_bool},
    {"transparent", offsetof(OHAbility_WindowCreateRequest, transparent), OC_REQUIRED, &oc_bool},
    {"backgroundColor", offsetof(OHAbility_WindowCreateRequest, background_color),
     offsetof(OHAbility_WindowCreateRequest, has_background_color), &oc_u32},
};
static const OC_Type oc_WindowCreateRequest = {OC_OBJECT, sizeof(OHAbility_WindowCreateRequest),
                                               fields_WindowCreateRequest, 8, NULL};
OHAbility_WindowCreateRequest *
OHAbility_WindowCreateRequest_Clone(const OHAbility_WindowCreateRequest *value) {
    return oc_clone(&oc_WindowCreateRequest, value);
}
void OHAbility_WindowCreateRequest_Clear(OHAbility_WindowCreateRequest *value) {
    oc_clear(&oc_WindowCreateRequest, value);
}
void OHAbility_WindowCreateRequest_Destroy(OHAbility_WindowCreateRequest *value) {
    oc_destroy(&oc_WindowCreateRequest, value);
}
static const OC_Field fields_WindowCreateResponse[] = {
    {"windowId", offsetof(OHAbility_WindowCreateResponse, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowCreateResponse = {OC_OBJECT, sizeof(OHAbility_WindowCreateResponse),
                                                fields_WindowCreateResponse, 1, NULL};
OHAbility_WindowCreateResponse *
OHAbility_WindowCreateResponse_Clone(const OHAbility_WindowCreateResponse *value) {
    return oc_clone(&oc_WindowCreateResponse, value);
}
void OHAbility_WindowCreateResponse_Clear(OHAbility_WindowCreateResponse *value) {
    oc_clear(&oc_WindowCreateResponse, value);
}
void OHAbility_WindowCreateResponse_Destroy(OHAbility_WindowCreateResponse *value) {
    oc_destroy(&oc_WindowCreateResponse, value);
}
static const OC_Field fields_WindowDecorationsRequest[] = {
    {"windowId", offsetof(OHAbility_WindowDecorationsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"decorations", offsetof(OHAbility_WindowDecorationsRequest, decorations), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_WindowDecorationsRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_WindowDecorationsRequest),
                                                    fields_WindowDecorationsRequest, 2, NULL};
OHAbility_WindowDecorationsRequest *
OHAbility_WindowDecorationsRequest_Clone(const OHAbility_WindowDecorationsRequest *value) {
    return oc_clone(&oc_WindowDecorationsRequest, value);
}
void OHAbility_WindowDecorationsRequest_Clear(OHAbility_WindowDecorationsRequest *value) {
    oc_clear(&oc_WindowDecorationsRequest, value);
}
void OHAbility_WindowDecorationsRequest_Destroy(OHAbility_WindowDecorationsRequest *value) {
    oc_destroy(&oc_WindowDecorationsRequest, value);
}
static const OC_Field fields_WindowDisplayBoundsRequest[] = {
    {"windowId", offsetof(OHAbility_WindowDisplayBoundsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"displayId", offsetof(OHAbility_WindowDisplayBoundsRequest, display_id), OC_REQUIRED, &oc_i64},
    {"x", offsetof(OHAbility_WindowDisplayBoundsRequest, x), OC_REQUIRED, &oc_i64},
    {"y", offsetof(OHAbility_WindowDisplayBoundsRequest, y), OC_REQUIRED, &oc_i64},
    {"width", offsetof(OHAbility_WindowDisplayBoundsRequest, width), OC_REQUIRED, &oc_i64},
    {"height", offsetof(OHAbility_WindowDisplayBoundsRequest, height), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowDisplayBoundsRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_WindowDisplayBoundsRequest),
                                                      fields_WindowDisplayBoundsRequest, 6, NULL};
OHAbility_WindowDisplayBoundsRequest *
OHAbility_WindowDisplayBoundsRequest_Clone(const OHAbility_WindowDisplayBoundsRequest *value) {
    return oc_clone(&oc_WindowDisplayBoundsRequest, value);
}
void OHAbility_WindowDisplayBoundsRequest_Clear(OHAbility_WindowDisplayBoundsRequest *value) {
    oc_clear(&oc_WindowDisplayBoundsRequest, value);
}
void OHAbility_WindowDisplayBoundsRequest_Destroy(OHAbility_WindowDisplayBoundsRequest *value) {
    oc_destroy(&oc_WindowDisplayBoundsRequest, value);
}
static const OC_Field fields_WindowDisplayGeometry[] = {
    {"displayId", offsetof(OHAbility_WindowDisplayGeometry, display_id), OC_REQUIRED, &oc_i64},
    {"bounds", offsetof(OHAbility_WindowDisplayGeometry, bounds), OC_REQUIRED, &oc_RawRect},
    {"contentBounds", offsetof(OHAbility_WindowDisplayGeometry, content_bounds), OC_REQUIRED,
     &oc_RawRect},
    {"componentBounds", offsetof(OHAbility_WindowDisplayGeometry, component_bounds),
     offsetof(OHAbility_WindowDisplayGeometry, has_component_bounds), &oc_RawRect},
};
static const OC_Type oc_WindowDisplayGeometry = {OC_OBJECT, sizeof(OHAbility_WindowDisplayGeometry),
                                                 fields_WindowDisplayGeometry, 4, NULL};
OHAbility_WindowDisplayGeometry *
OHAbility_WindowDisplayGeometry_Clone(const OHAbility_WindowDisplayGeometry *value) {
    return oc_clone(&oc_WindowDisplayGeometry, value);
}
void OHAbility_WindowDisplayGeometry_Clear(OHAbility_WindowDisplayGeometry *value) {
    oc_clear(&oc_WindowDisplayGeometry, value);
}
void OHAbility_WindowDisplayGeometry_Destroy(OHAbility_WindowDisplayGeometry *value) {
    oc_destroy(&oc_WindowDisplayGeometry, value);
}
static const OC_Field fields_WindowDraggableRequest[] = {
    {"windowId", offsetof(OHAbility_WindowDraggableRequest, window_id), OC_REQUIRED, &oc_i64},
    {"enable", offsetof(OHAbility_WindowDraggableRequest, enable), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowDraggableRequest = {
    OC_OBJECT, sizeof(OHAbility_WindowDraggableRequest), fields_WindowDraggableRequest, 2, NULL};
OHAbility_WindowDraggableRequest *
OHAbility_WindowDraggableRequest_Clone(const OHAbility_WindowDraggableRequest *value) {
    return oc_clone(&oc_WindowDraggableRequest, value);
}
void OHAbility_WindowDraggableRequest_Clear(OHAbility_WindowDraggableRequest *value) {
    oc_clear(&oc_WindowDraggableRequest, value);
}
void OHAbility_WindowDraggableRequest_Destroy(OHAbility_WindowDraggableRequest *value) {
    oc_destroy(&oc_WindowDraggableRequest, value);
}
static const OC_Field fields_WindowFocusableRequest[] = {
    {"windowId", offsetof(OHAbility_WindowFocusableRequest, window_id), OC_REQUIRED, &oc_i64},
    {"focusable", offsetof(OHAbility_WindowFocusableRequest, focusable), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowFocusableRequest = {
    OC_OBJECT, sizeof(OHAbility_WindowFocusableRequest), fields_WindowFocusableRequest, 2, NULL};
OHAbility_WindowFocusableRequest *
OHAbility_WindowFocusableRequest_Clone(const OHAbility_WindowFocusableRequest *value) {
    return oc_clone(&oc_WindowFocusableRequest, value);
}
void OHAbility_WindowFocusableRequest_Clear(OHAbility_WindowFocusableRequest *value) {
    oc_clear(&oc_WindowFocusableRequest, value);
}
void OHAbility_WindowFocusableRequest_Destroy(OHAbility_WindowFocusableRequest *value) {
    oc_destroy(&oc_WindowFocusableRequest, value);
}
static const OC_Field fields_WindowFullscreenRequest[] = {
    {"windowId", offsetof(OHAbility_WindowFullscreenRequest, window_id), OC_REQUIRED, &oc_i64},
    {"on", offsetof(OHAbility_WindowFullscreenRequest, on), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowFullscreenRequest = {
    OC_OBJECT, sizeof(OHAbility_WindowFullscreenRequest), fields_WindowFullscreenRequest, 2, NULL};
OHAbility_WindowFullscreenRequest *
OHAbility_WindowFullscreenRequest_Clone(const OHAbility_WindowFullscreenRequest *value) {
    return oc_clone(&oc_WindowFullscreenRequest, value);
}
void OHAbility_WindowFullscreenRequest_Clear(OHAbility_WindowFullscreenRequest *value) {
    oc_clear(&oc_WindowFullscreenRequest, value);
}
void OHAbility_WindowFullscreenRequest_Destroy(OHAbility_WindowFullscreenRequest *value) {
    oc_destroy(&oc_WindowFullscreenRequest, value);
}
static const OC_Field fields_WindowIconRequest[] = {
    {"windowId", offsetof(OHAbility_WindowIconRequest, window_id), OC_REQUIRED, &oc_i64},
    {"rgba", offsetof(OHAbility_WindowIconRequest, rgba), OC_REQUIRED, &oc_bytes},
    {"size", offsetof(OHAbility_WindowIconRequest, size), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WindowIconRequest = {OC_OBJECT, sizeof(OHAbility_WindowIconRequest),
                                             fields_WindowIconRequest, 3, NULL};
OHAbility_WindowIconRequest *
OHAbility_WindowIconRequest_Clone(const OHAbility_WindowIconRequest *value) {
    return oc_clone(&oc_WindowIconRequest, value);
}
void OHAbility_WindowIconRequest_Clear(OHAbility_WindowIconRequest *value) {
    oc_clear(&oc_WindowIconRequest, value);
}
void OHAbility_WindowIconRequest_Destroy(OHAbility_WindowIconRequest *value) {
    oc_destroy(&oc_WindowIconRequest, value);
}
static const OC_Field fields_WindowIdRequest[] = {
    {"windowId", offsetof(OHAbility_WindowIdRequest, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowIdRequest = {OC_OBJECT, sizeof(OHAbility_WindowIdRequest),
                                           fields_WindowIdRequest, 1, NULL};
OHAbility_WindowIdRequest *OHAbility_WindowIdRequest_Clone(const OHAbility_WindowIdRequest *value) {
    return oc_clone(&oc_WindowIdRequest, value);
}
void OHAbility_WindowIdRequest_Clear(OHAbility_WindowIdRequest *value) {
    oc_clear(&oc_WindowIdRequest, value);
}
void OHAbility_WindowIdRequest_Destroy(OHAbility_WindowIdRequest *value) {
    oc_destroy(&oc_WindowIdRequest, value);
}
static const OC_Field fields_WindowInputRegionRequest[] = {
    {"windowId", offsetof(OHAbility_WindowInputRegionRequest, window_id), OC_REQUIRED, &oc_i64},
    {"rects", offsetof(OHAbility_WindowInputRegionRequest, rects), OC_REQUIRED,
     &oc_list_VecRawRect},
    {"reset", offsetof(OHAbility_WindowInputRegionRequest, reset), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowInputRegionRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_WindowInputRegionRequest),
                                                    fields_WindowInputRegionRequest, 3, NULL};
OHAbility_WindowInputRegionRequest *
OHAbility_WindowInputRegionRequest_Clone(const OHAbility_WindowInputRegionRequest *value) {
    return oc_clone(&oc_WindowInputRegionRequest, value);
}
void OHAbility_WindowInputRegionRequest_Clear(OHAbility_WindowInputRegionRequest *value) {
    oc_clear(&oc_WindowInputRegionRequest, value);
}
void OHAbility_WindowInputRegionRequest_Destroy(OHAbility_WindowInputRegionRequest *value) {
    oc_destroy(&oc_WindowInputRegionRequest, value);
}
static const OC_Field fields_WindowKeepScreenOnRequest[] = {
    {"windowId", offsetof(OHAbility_WindowKeepScreenOnRequest, window_id), OC_REQUIRED, &oc_i64},
    {"on", offsetof(OHAbility_WindowKeepScreenOnRequest, on), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowKeepScreenOnRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_WindowKeepScreenOnRequest),
                                                     fields_WindowKeepScreenOnRequest, 2, NULL};
OHAbility_WindowKeepScreenOnRequest *
OHAbility_WindowKeepScreenOnRequest_Clone(const OHAbility_WindowKeepScreenOnRequest *value) {
    return oc_clone(&oc_WindowKeepScreenOnRequest, value);
}
void OHAbility_WindowKeepScreenOnRequest_Clear(OHAbility_WindowKeepScreenOnRequest *value) {
    oc_clear(&oc_WindowKeepScreenOnRequest, value);
}
void OHAbility_WindowKeepScreenOnRequest_Destroy(OHAbility_WindowKeepScreenOnRequest *value) {
    oc_destroy(&oc_WindowKeepScreenOnRequest, value);
}
static const OC_Field fields_WindowLimitsRequest[] = {
    {"windowId", offsetof(OHAbility_WindowLimitsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"minWidth", offsetof(OHAbility_WindowLimitsRequest, min_width), OC_REQUIRED, &oc_i64},
    {"minHeight", offsetof(OHAbility_WindowLimitsRequest, min_height), OC_REQUIRED, &oc_i64},
    {"maxWidth", offsetof(OHAbility_WindowLimitsRequest, max_width), OC_REQUIRED, &oc_i64},
    {"maxHeight", offsetof(OHAbility_WindowLimitsRequest, max_height), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowLimitsRequest = {OC_OBJECT, sizeof(OHAbility_WindowLimitsRequest),
                                               fields_WindowLimitsRequest, 5, NULL};
OHAbility_WindowLimitsRequest *
OHAbility_WindowLimitsRequest_Clone(const OHAbility_WindowLimitsRequest *value) {
    return oc_clone(&oc_WindowLimitsRequest, value);
}
void OHAbility_WindowLimitsRequest_Clear(OHAbility_WindowLimitsRequest *value) {
    oc_clear(&oc_WindowLimitsRequest, value);
}
void OHAbility_WindowLimitsRequest_Destroy(OHAbility_WindowLimitsRequest *value) {
    oc_destroy(&oc_WindowLimitsRequest, value);
}
static const OC_Field fields_WindowMoveRequest[] = {
    {"windowId", offsetof(OHAbility_WindowMoveRequest, window_id), OC_REQUIRED, &oc_i64},
    {"x", offsetof(OHAbility_WindowMoveRequest, x), OC_REQUIRED, &oc_i64},
    {"y", offsetof(OHAbility_WindowMoveRequest, y), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowMoveRequest = {OC_OBJECT, sizeof(OHAbility_WindowMoveRequest),
                                             fields_WindowMoveRequest, 3, NULL};
OHAbility_WindowMoveRequest *
OHAbility_WindowMoveRequest_Clone(const OHAbility_WindowMoveRequest *value) {
    return oc_clone(&oc_WindowMoveRequest, value);
}
void OHAbility_WindowMoveRequest_Clear(OHAbility_WindowMoveRequest *value) {
    oc_clear(&oc_WindowMoveRequest, value);
}
void OHAbility_WindowMoveRequest_Destroy(OHAbility_WindowMoveRequest *value) {
    oc_destroy(&oc_WindowMoveRequest, value);
}
static const OC_Field fields_WindowMoveRequested[] = {
    {"windowId", offsetof(OHAbility_WindowMoveRequested, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowMoveRequested = {OC_OBJECT, sizeof(OHAbility_WindowMoveRequested),
                                               fields_WindowMoveRequested, 1, NULL};
OHAbility_WindowMoveRequested *
OHAbility_WindowMoveRequested_Clone(const OHAbility_WindowMoveRequested *value) {
    return oc_clone(&oc_WindowMoveRequested, value);
}
void OHAbility_WindowMoveRequested_Clear(OHAbility_WindowMoveRequested *value) {
    oc_clear(&oc_WindowMoveRequested, value);
}
void OHAbility_WindowMoveRequested_Destroy(OHAbility_WindowMoveRequested *value) {
    oc_destroy(&oc_WindowMoveRequested, value);
}
static const OC_Field fields_WindowMoveResponse[] = {
    {"startMoving", offsetof(OHAbility_WindowMoveResponse, start_moving), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowMoveResponse = {OC_OBJECT, sizeof(OHAbility_WindowMoveResponse),
                                              fields_WindowMoveResponse, 1, NULL};
OHAbility_WindowMoveResponse *
OHAbility_WindowMoveResponse_Clone(const OHAbility_WindowMoveResponse *value) {
    return oc_clone(&oc_WindowMoveResponse, value);
}
void OHAbility_WindowMoveResponse_Clear(OHAbility_WindowMoveResponse *value) {
    oc_clear(&oc_WindowMoveResponse, value);
}
void OHAbility_WindowMoveResponse_Destroy(OHAbility_WindowMoveResponse *value) {
    oc_destroy(&oc_WindowMoveResponse, value);
}
static const OC_Field fields_WindowPrivacyRequest[] = {
    {"windowId", offsetof(OHAbility_WindowPrivacyRequest, window_id), OC_REQUIRED, &oc_i64},
    {"enabled", offsetof(OHAbility_WindowPrivacyRequest, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowPrivacyRequest = {OC_OBJECT, sizeof(OHAbility_WindowPrivacyRequest),
                                                fields_WindowPrivacyRequest, 2, NULL};
OHAbility_WindowPrivacyRequest *
OHAbility_WindowPrivacyRequest_Clone(const OHAbility_WindowPrivacyRequest *value) {
    return oc_clone(&oc_WindowPrivacyRequest, value);
}
void OHAbility_WindowPrivacyRequest_Clear(OHAbility_WindowPrivacyRequest *value) {
    oc_clear(&oc_WindowPrivacyRequest, value);
}
void OHAbility_WindowPrivacyRequest_Destroy(OHAbility_WindowPrivacyRequest *value) {
    oc_destroy(&oc_WindowPrivacyRequest, value);
}
static const OC_Field fields_WindowPromptChoiceRequest[] = {
    {"windowId", offsetof(OHAbility_WindowPromptChoiceRequest, window_id), OC_REQUIRED, &oc_i64},
    {"message", offsetof(OHAbility_WindowPromptChoiceRequest, message), OC_REQUIRED, &oc_string},
    {"detail", offsetof(OHAbility_WindowPromptChoiceRequest, detail),
     offsetof(OHAbility_WindowPromptChoiceRequest, has_detail), &oc_string},
    {"buttons", offsetof(OHAbility_WindowPromptChoiceRequest, buttons), OC_REQUIRED, &oc_strings},
    {"cancelIndex", offsetof(OHAbility_WindowPromptChoiceRequest, cancel_index),
     offsetof(OHAbility_WindowPromptChoiceRequest, has_cancel_index), &oc_u32},
    {"cancelOnTouchOutside", offsetof(OHAbility_WindowPromptChoiceRequest, cancel_on_touch_outside),
     OC_REQUIRED, &oc_bool},
    {"checkboxLabel", offsetof(OHAbility_WindowPromptChoiceRequest, checkbox_label), OC_REQUIRED,
     &oc_string},
    {"checkboxChecked", offsetof(OHAbility_WindowPromptChoiceRequest, checkbox_checked),
     OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowPromptChoiceRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_WindowPromptChoiceRequest),
                                                     fields_WindowPromptChoiceRequest, 8, NULL};
OHAbility_WindowPromptChoiceRequest *
OHAbility_WindowPromptChoiceRequest_Clone(const OHAbility_WindowPromptChoiceRequest *value) {
    return oc_clone(&oc_WindowPromptChoiceRequest, value);
}
void OHAbility_WindowPromptChoiceRequest_Clear(OHAbility_WindowPromptChoiceRequest *value) {
    oc_clear(&oc_WindowPromptChoiceRequest, value);
}
void OHAbility_WindowPromptChoiceRequest_Destroy(OHAbility_WindowPromptChoiceRequest *value) {
    oc_destroy(&oc_WindowPromptChoiceRequest, value);
}
static const OC_Field fields_WindowPromptChoiceResponse[] = {
    {"index", offsetof(OHAbility_WindowPromptChoiceResponse, index), OC_REQUIRED, &oc_u32},
    {"checked", offsetof(OHAbility_WindowPromptChoiceResponse, checked), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowPromptChoiceResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_WindowPromptChoiceResponse),
                                                      fields_WindowPromptChoiceResponse, 2, NULL};
OHAbility_WindowPromptChoiceResponse *
OHAbility_WindowPromptChoiceResponse_Clone(const OHAbility_WindowPromptChoiceResponse *value) {
    return oc_clone(&oc_WindowPromptChoiceResponse, value);
}
void OHAbility_WindowPromptChoiceResponse_Clear(OHAbility_WindowPromptChoiceResponse *value) {
    oc_clear(&oc_WindowPromptChoiceResponse, value);
}
void OHAbility_WindowPromptChoiceResponse_Destroy(OHAbility_WindowPromptChoiceResponse *value) {
    oc_destroy(&oc_WindowPromptChoiceResponse, value);
}
static const OC_Field fields_WindowPromptRequest[] = {
    {"windowId", offsetof(OHAbility_WindowPromptRequest, window_id), OC_REQUIRED, &oc_i64},
    {"message", offsetof(OHAbility_WindowPromptRequest, message), OC_REQUIRED, &oc_string},
    {"detail", offsetof(OHAbility_WindowPromptRequest, detail),
     offsetof(OHAbility_WindowPromptRequest, has_detail), &oc_string},
    {"buttons", offsetof(OHAbility_WindowPromptRequest, buttons), OC_REQUIRED, &oc_strings},
    {"cancelIndex", offsetof(OHAbility_WindowPromptRequest, cancel_index),
     offsetof(OHAbility_WindowPromptRequest, has_cancel_index), &oc_u32},
    {"cancelOnTouchOutside", offsetof(OHAbility_WindowPromptRequest, cancel_on_touch_outside),
     OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowPromptRequest = {OC_OBJECT, sizeof(OHAbility_WindowPromptRequest),
                                               fields_WindowPromptRequest, 6, NULL};
OHAbility_WindowPromptRequest *
OHAbility_WindowPromptRequest_Clone(const OHAbility_WindowPromptRequest *value) {
    return oc_clone(&oc_WindowPromptRequest, value);
}
void OHAbility_WindowPromptRequest_Clear(OHAbility_WindowPromptRequest *value) {
    oc_clear(&oc_WindowPromptRequest, value);
}
void OHAbility_WindowPromptRequest_Destroy(OHAbility_WindowPromptRequest *value) {
    oc_destroy(&oc_WindowPromptRequest, value);
}
static const OC_Field fields_WindowPromptResponse[] = {
    {"index", offsetof(OHAbility_WindowPromptResponse, index), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WindowPromptResponse = {OC_OBJECT, sizeof(OHAbility_WindowPromptResponse),
                                                fields_WindowPromptResponse, 1, NULL};
OHAbility_WindowPromptResponse *
OHAbility_WindowPromptResponse_Clone(const OHAbility_WindowPromptResponse *value) {
    return oc_clone(&oc_WindowPromptResponse, value);
}
void OHAbility_WindowPromptResponse_Clear(OHAbility_WindowPromptResponse *value) {
    oc_clear(&oc_WindowPromptResponse, value);
}
void OHAbility_WindowPromptResponse_Destroy(OHAbility_WindowPromptResponse *value) {
    oc_destroy(&oc_WindowPromptResponse, value);
}
static const OC_Field fields_WindowResizeRequest[] = {
    {"windowId", offsetof(OHAbility_WindowResizeRequest, window_id), OC_REQUIRED, &oc_i64},
    {"width", offsetof(OHAbility_WindowResizeRequest, width), OC_REQUIRED, &oc_i64},
    {"height", offsetof(OHAbility_WindowResizeRequest, height), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_WindowResizeRequest = {OC_OBJECT, sizeof(OHAbility_WindowResizeRequest),
                                               fields_WindowResizeRequest, 3, NULL};
OHAbility_WindowResizeRequest *
OHAbility_WindowResizeRequest_Clone(const OHAbility_WindowResizeRequest *value) {
    return oc_clone(&oc_WindowResizeRequest, value);
}
void OHAbility_WindowResizeRequest_Clear(OHAbility_WindowResizeRequest *value) {
    oc_clear(&oc_WindowResizeRequest, value);
}
void OHAbility_WindowResizeRequest_Destroy(OHAbility_WindowResizeRequest *value) {
    oc_destroy(&oc_WindowResizeRequest, value);
}
static const OC_Field fields_WindowShadowRequest[] = {
    {"windowId", offsetof(OHAbility_WindowShadowRequest, window_id), OC_REQUIRED, &oc_i64},
    {"enabled", offsetof(OHAbility_WindowShadowRequest, enabled), OC_REQUIRED, &oc_bool},
    {"radius", offsetof(OHAbility_WindowShadowRequest, radius), OC_REQUIRED, &oc_f64},
};
static const OC_Type oc_WindowShadowRequest = {OC_OBJECT, sizeof(OHAbility_WindowShadowRequest),
                                               fields_WindowShadowRequest, 3, NULL};
OHAbility_WindowShadowRequest *
OHAbility_WindowShadowRequest_Clone(const OHAbility_WindowShadowRequest *value) {
    return oc_clone(&oc_WindowShadowRequest, value);
}
void OHAbility_WindowShadowRequest_Clear(OHAbility_WindowShadowRequest *value) {
    oc_clear(&oc_WindowShadowRequest, value);
}
void OHAbility_WindowShadowRequest_Destroy(OHAbility_WindowShadowRequest *value) {
    oc_destroy(&oc_WindowShadowRequest, value);
}
static const OC_Field fields_WindowStackRequest[] = {
    {"displayId", offsetof(OHAbility_WindowStackRequest, display_id), OC_REQUIRED, &oc_i64},
    {"windowIds", offsetof(OHAbility_WindowStackRequest, window_ids), OC_REQUIRED, &oc_i64s},
};
static const OC_Type oc_WindowStackRequest = {OC_OBJECT, sizeof(OHAbility_WindowStackRequest),
                                              fields_WindowStackRequest, 2, NULL};
OHAbility_WindowStackRequest *
OHAbility_WindowStackRequest_Clone(const OHAbility_WindowStackRequest *value) {
    return oc_clone(&oc_WindowStackRequest, value);
}
void OHAbility_WindowStackRequest_Clear(OHAbility_WindowStackRequest *value) {
    oc_clear(&oc_WindowStackRequest, value);
}
void OHAbility_WindowStackRequest_Destroy(OHAbility_WindowStackRequest *value) {
    oc_destroy(&oc_WindowStackRequest, value);
}
static const OC_Field fields_WindowStackResponse[] = {
    {"windowIds", offsetof(OHAbility_WindowStackResponse, window_ids), OC_REQUIRED, &oc_i64s},
};
static const OC_Type oc_WindowStackResponse = {OC_OBJECT, sizeof(OHAbility_WindowStackResponse),
                                               fields_WindowStackResponse, 1, NULL};
OHAbility_WindowStackResponse *
OHAbility_WindowStackResponse_Clone(const OHAbility_WindowStackResponse *value) {
    return oc_clone(&oc_WindowStackResponse, value);
}
void OHAbility_WindowStackResponse_Clear(OHAbility_WindowStackResponse *value) {
    oc_clear(&oc_WindowStackResponse, value);
}
void OHAbility_WindowStackResponse_Destroy(OHAbility_WindowStackResponse *value) {
    oc_destroy(&oc_WindowStackResponse, value);
}
static const OC_Field fields_WindowStateResponse[] = {
    {"value", offsetof(OHAbility_WindowStateResponse, value), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowStateResponse = {OC_OBJECT, sizeof(OHAbility_WindowStateResponse),
                                               fields_WindowStateResponse, 1, NULL};
OHAbility_WindowStateResponse *
OHAbility_WindowStateResponse_Clone(const OHAbility_WindowStateResponse *value) {
    return oc_clone(&oc_WindowStateResponse, value);
}
void OHAbility_WindowStateResponse_Clear(OHAbility_WindowStateResponse *value) {
    oc_clear(&oc_WindowStateResponse, value);
}
void OHAbility_WindowStateResponse_Destroy(OHAbility_WindowStateResponse *value) {
    oc_destroy(&oc_WindowStateResponse, value);
}
static const OC_Field fields_WindowStatusBarRequest[] = {
    {"windowId", offsetof(OHAbility_WindowStatusBarRequest, window_id), OC_REQUIRED, &oc_i64},
    {"enabled", offsetof(OHAbility_WindowStatusBarRequest, enabled), OC_REQUIRED, &oc_bool},
    {"lightContent", offsetof(OHAbility_WindowStatusBarRequest, light_content), OC_REQUIRED,
     &oc_bool},
    {"background", offsetof(OHAbility_WindowStatusBarRequest, background),
     offsetof(OHAbility_WindowStatusBarRequest, has_background), &oc_u32},
    {"animated", offsetof(OHAbility_WindowStatusBarRequest, animated), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowStatusBarRequest = {
    OC_OBJECT, sizeof(OHAbility_WindowStatusBarRequest), fields_WindowStatusBarRequest, 5, NULL};
OHAbility_WindowStatusBarRequest *
OHAbility_WindowStatusBarRequest_Clone(const OHAbility_WindowStatusBarRequest *value) {
    return oc_clone(&oc_WindowStatusBarRequest, value);
}
void OHAbility_WindowStatusBarRequest_Clear(OHAbility_WindowStatusBarRequest *value) {
    oc_clear(&oc_WindowStatusBarRequest, value);
}
void OHAbility_WindowStatusBarRequest_Destroy(OHAbility_WindowStatusBarRequest *value) {
    oc_destroy(&oc_WindowStatusBarRequest, value);
}
static const OC_Field fields_WindowTitleButtonRectResponse[] = {
    {"available", offsetof(OHAbility_WindowTitleButtonRectResponse, available), OC_REQUIRED,
     &oc_bool},
    {"right", offsetof(OHAbility_WindowTitleButtonRectResponse, right), OC_REQUIRED, &oc_i32},
    {"top", offsetof(OHAbility_WindowTitleButtonRectResponse, top), OC_REQUIRED, &oc_i32},
    {"width", offsetof(OHAbility_WindowTitleButtonRectResponse, width), OC_REQUIRED, &oc_i32},
    {"height", offsetof(OHAbility_WindowTitleButtonRectResponse, height), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_WindowTitleButtonRectResponse = {
    OC_OBJECT, sizeof(OHAbility_WindowTitleButtonRectResponse),
    fields_WindowTitleButtonRectResponse, 5, NULL};
OHAbility_WindowTitleButtonRectResponse *OHAbility_WindowTitleButtonRectResponse_Clone(
    const OHAbility_WindowTitleButtonRectResponse *value) {
    return oc_clone(&oc_WindowTitleButtonRectResponse, value);
}
void OHAbility_WindowTitleButtonRectResponse_Clear(OHAbility_WindowTitleButtonRectResponse *value) {
    oc_clear(&oc_WindowTitleButtonRectResponse, value);
}
void OHAbility_WindowTitleButtonRectResponse_Destroy(
    OHAbility_WindowTitleButtonRectResponse *value) {
    oc_destroy(&oc_WindowTitleButtonRectResponse, value);
}
static const OC_Field fields_WindowTitleRequest[] = {
    {"windowId", offsetof(OHAbility_WindowTitleRequest, window_id), OC_REQUIRED, &oc_i64},
    {"title", offsetof(OHAbility_WindowTitleRequest, title), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WindowTitleRequest = {OC_OBJECT, sizeof(OHAbility_WindowTitleRequest),
                                              fields_WindowTitleRequest, 2, NULL};
OHAbility_WindowTitleRequest *
OHAbility_WindowTitleRequest_Clone(const OHAbility_WindowTitleRequest *value) {
    return oc_clone(&oc_WindowTitleRequest, value);
}
void OHAbility_WindowTitleRequest_Clear(OHAbility_WindowTitleRequest *value) {
    oc_clear(&oc_WindowTitleRequest, value);
}
void OHAbility_WindowTitleRequest_Destroy(OHAbility_WindowTitleRequest *value) {
    oc_destroy(&oc_WindowTitleRequest, value);
}
static const OC_Field fields_WindowTopmostRequest[] = {
    {"windowId", offsetof(OHAbility_WindowTopmostRequest, window_id), OC_REQUIRED, &oc_i64},
    {"topmost", offsetof(OHAbility_WindowTopmostRequest, topmost), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowTopmostRequest = {OC_OBJECT, sizeof(OHAbility_WindowTopmostRequest),
                                                fields_WindowTopmostRequest, 2, NULL};
OHAbility_WindowTopmostRequest *
OHAbility_WindowTopmostRequest_Clone(const OHAbility_WindowTopmostRequest *value) {
    return oc_clone(&oc_WindowTopmostRequest, value);
}
void OHAbility_WindowTopmostRequest_Clear(OHAbility_WindowTopmostRequest *value) {
    oc_clear(&oc_WindowTopmostRequest, value);
}
void OHAbility_WindowTopmostRequest_Destroy(OHAbility_WindowTopmostRequest *value) {
    oc_destroy(&oc_WindowTopmostRequest, value);
}
static const OC_Field fields_WindowTouchableRequest[] = {
    {"windowId", offsetof(OHAbility_WindowTouchableRequest, window_id), OC_REQUIRED, &oc_i64},
    {"touchable", offsetof(OHAbility_WindowTouchableRequest, touchable), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WindowTouchableRequest = {
    OC_OBJECT, sizeof(OHAbility_WindowTouchableRequest), fields_WindowTouchableRequest, 2, NULL};
OHAbility_WindowTouchableRequest *
OHAbility_WindowTouchableRequest_Clone(const OHAbility_WindowTouchableRequest *value) {
    return oc_clone(&oc_WindowTouchableRequest, value);
}
void OHAbility_WindowTouchableRequest_Clear(OHAbility_WindowTouchableRequest *value) {
    oc_clear(&oc_WindowTouchableRequest, value);
}
void OHAbility_WindowTouchableRequest_Destroy(OHAbility_WindowTouchableRequest *value) {
    oc_destroy(&oc_WindowTouchableRequest, value);
}
typedef struct {
    OHAbility_AvoidAreaResponse_Completion fn;
    void *data;
} Completion_AvoidAreaResponse;
static void completed_AvoidAreaResponse(int status, const void *value, const char *error,
                                        void *data) {
    Completion_AvoidAreaResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ImePositionResponse_Completion fn;
    void *data;
} Completion_ImePositionResponse;
static void completed_ImePositionResponse(int status, const void *value, const char *error,
                                          void *data) {
    Completion_ImePositionResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_RealWindowIdResponse_Completion fn;
    void *data;
} Completion_RealWindowIdResponse;
static void completed_RealWindowIdResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_RealWindowIdResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowAcknowledgement_Completion fn;
    void *data;
} Completion_WindowAcknowledgement;
static void completed_WindowAcknowledgement(int status, const void *value, const char *error,
                                            void *data) {
    Completion_WindowAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowCreateResponse_Completion fn;
    void *data;
} Completion_WindowCreateResponse;
static void completed_WindowCreateResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_WindowCreateResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowDisplayGeometry_Completion fn;
    void *data;
} Completion_WindowDisplayGeometry;
static void completed_WindowDisplayGeometry(int status, const void *value, const char *error,
                                            void *data) {
    Completion_WindowDisplayGeometry *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowPromptChoiceResponse_Completion fn;
    void *data;
} Completion_WindowPromptChoiceResponse;
static void completed_WindowPromptChoiceResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_WindowPromptChoiceResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowPromptResponse_Completion fn;
    void *data;
} Completion_WindowPromptResponse;
static void completed_WindowPromptResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_WindowPromptResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowStackResponse_Completion fn;
    void *data;
} Completion_WindowStackResponse;
static void completed_WindowStackResponse(int status, const void *value, const char *error,
                                          void *data) {
    Completion_WindowStackResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowStateResponse_Completion fn;
    void *data;
} Completion_WindowStateResponse;
static void completed_WindowStateResponse(int status, const void *value, const char *error,
                                          void *data) {
    Completion_WindowStateResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WindowTitleButtonRectResponse_Completion fn;
    void *data;
} Completion_WindowTitleButtonRectResponse;
static void completed_WindowTitleButtonRectResponse(int status, const void *value,
                                                    const char *error, void *data) {
    Completion_WindowTitleButtonRectResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_CreateOsWindow = {
    "ohos.window", "create-os-window", "ohos.window.CreateRequest", "ohos.window.CreateResponse"};
int OHAbility_Window_CreateOsWindow(const OHAbility_WindowCreateRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WindowCreateResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowCreateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_CreateOsWindow, &oc_WindowCreateRequest, &oc_WindowCreateResponse,
                          request, options, completed_WindowCreateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_CreateOsWindowPromise(napi_env env,
                                                  const OHAbility_WindowCreateRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CreateOsWindow, &oc_WindowCreateRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_DestroyWindow = {
    "ohos.window", "destroy-window", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_DestroyWindow(const OHAbility_WindowIdRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WindowAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DestroyWindow, &oc_WindowIdRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_DestroyWindowPromise(napi_env env,
                                                 const OHAbility_WindowIdRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DestroyWindow, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Focus = {
    "ohos.window", "focus", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Focus(const OHAbility_WindowIdRequest *request,
                           const OHAbility_CallOptions *options,
                           OHAbility_WindowAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Focus, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_FocusPromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Focus, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetAvoidArea = {"ohos.window", "get-avoid-area",
                                                           "ohos.window.AvoidAreaRequest",
                                                           "ohos.window.AvoidAreaResponse"};
int OHAbility_Window_GetAvoidArea(const OHAbility_AvoidAreaRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_AvoidAreaResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AvoidAreaResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetAvoidArea, &oc_AvoidAreaRequest, &oc_AvoidAreaResponse,
                          request, options, completed_AvoidAreaResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_GetAvoidAreaPromise(napi_env env,
                                                const OHAbility_AvoidAreaRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetAvoidArea, &oc_AvoidAreaRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetGeometryOnDisplay = {
    "ohos.window", "get-geometry-on-display", "ohos.window.WindowIdRequest",
    "ohos.window.DisplayGeometry"};
int OHAbility_Window_GetGeometryOnDisplay(const OHAbility_WindowIdRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_WindowDisplayGeometry_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowDisplayGeometry *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetGeometryOnDisplay, &oc_WindowIdRequest, &oc_WindowDisplayGeometry,
                 request, options, completed_WindowDisplayGeometry, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_GetGeometryOnDisplayPromise(napi_env env,
                                                        const OHAbility_WindowIdRequest *request,
                                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetGeometryOnDisplay, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetRealWindowId = {"ohos.window", "get-real-window-id",
                                                              "ohos.window.WindowIdRequest",
                                                              "ohos.window.RealWindowIdResponse"};
int OHAbility_Window_GetRealWindowId(const OHAbility_WindowIdRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_RealWindowIdResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_RealWindowIdResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetRealWindowId, &oc_WindowIdRequest, &oc_RealWindowIdResponse,
                          request, options, completed_RealWindowIdResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_GetRealWindowIdPromise(napi_env env,
                                                   const OHAbility_WindowIdRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetRealWindowId, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetTitleButtonRect = {
    "ohos.window", "get-title-button-rect", "ohos.window.WindowIdRequest",
    "ohos.window.TitleButtonRectResponse"};
int OHAbility_Window_GetTitleButtonRect(
    const OHAbility_WindowIdRequest *request, const OHAbility_CallOptions *options,
    OHAbility_WindowTitleButtonRectResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowTitleButtonRectResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetTitleButtonRect, &oc_WindowIdRequest, &oc_WindowTitleButtonRectResponse,
                 request, options, completed_WindowTitleButtonRectResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_GetTitleButtonRectPromise(napi_env env,
                                                      const OHAbility_WindowIdRequest *request,
                                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetTitleButtonRect, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetWindowStack = {
    "ohos.window", "get-window-stack", "ohos.window.StackRequest", "ohos.window.StackResponse"};
int OHAbility_Window_GetWindowStack(const OHAbility_WindowStackRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WindowStackResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowStackResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetWindowStack, &oc_WindowStackRequest, &oc_WindowStackResponse,
                          request, options, completed_WindowStackResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_GetWindowStackPromise(napi_env env,
                                                  const OHAbility_WindowStackRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetWindowStack, &oc_WindowStackRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_IsMaximized = {
    "ohos.window", "is-maximized", "ohos.window.WindowIdRequest", "ohos.window.StateResponse"};
int OHAbility_Window_IsMaximized(const OHAbility_WindowIdRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_WindowStateResponse_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowStateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_IsMaximized, &oc_WindowIdRequest, &oc_WindowStateResponse,
                          request, options, completed_WindowStateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_IsMaximizedPromise(napi_env env,
                                               const OHAbility_WindowIdRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_IsMaximized, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_IsMinimized = {
    "ohos.window", "is-minimized", "ohos.window.WindowIdRequest", "ohos.window.StateResponse"};
int OHAbility_Window_IsMinimized(const OHAbility_WindowIdRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_WindowStateResponse_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowStateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_IsMinimized, &oc_WindowIdRequest, &oc_WindowStateResponse,
                          request, options, completed_WindowStateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_IsMinimizedPromise(napi_env env,
                                               const OHAbility_WindowIdRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_IsMinimized, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Maximize = {
    "ohos.window", "maximize", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Maximize(const OHAbility_WindowIdRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_WindowAcknowledgement_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Maximize, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_MaximizePromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Maximize, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Minimize = {
    "ohos.window", "minimize", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Minimize(const OHAbility_WindowIdRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_WindowAcknowledgement_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Minimize, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_MinimizePromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Minimize, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_MoveTo = {
    "ohos.window", "move-to", "ohos.window.MoveRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_MoveTo(const OHAbility_WindowMoveRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_WindowAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_MoveTo, &oc_WindowMoveRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_MoveToPromise(napi_env env, const OHAbility_WindowMoveRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_MoveTo, &oc_WindowMoveRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Recover = {
    "ohos.window", "recover", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Recover(const OHAbility_WindowIdRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WindowAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Recover, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_RecoverPromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Recover, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_RequestUserAttention = {
    "ohos.window", "request-user-attention", "ohos.window.WindowIdRequest",
    "ohos.window.Acknowledgement"};
int OHAbility_Window_RequestUserAttention(const OHAbility_WindowIdRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_WindowAcknowledgement_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_RequestUserAttention, &oc_WindowIdRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_RequestUserAttentionPromise(napi_env env,
                                                        const OHAbility_WindowIdRequest *request,
                                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_RequestUserAttention, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Resize = {
    "ohos.window", "resize", "ohos.window.ResizeRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Resize(const OHAbility_WindowResizeRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_WindowAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Resize, &oc_WindowResizeRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_ResizePromise(napi_env env,
                                          const OHAbility_WindowResizeRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Resize, &oc_WindowResizeRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Restore = {
    "ohos.window", "restore", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Restore(const OHAbility_WindowIdRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WindowAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Restore, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_RestorePromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Restore, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetBackgroundColor = {
    "ohos.window", "set-background-color", "ohos.window.ColorRequest",
    "ohos.window.Acknowledgement"};
int OHAbility_Window_SetBackgroundColor(const OHAbility_WindowColorRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_WindowAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetBackgroundColor, &oc_WindowColorRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetBackgroundColorPromise(napi_env env,
                                                      const OHAbility_WindowColorRequest *request,
                                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBackgroundColor, &oc_WindowColorRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetBlur = {
    "ohos.window", "set-blur", "ohos.window.BlurRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetBlur(const OHAbility_WindowBlurRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WindowAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetBlur, &oc_WindowBlurRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetBlurPromise(napi_env env, const OHAbility_WindowBlurRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBlur, &oc_WindowBlurRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetBoundsOnDisplay = {
    "ohos.window", "set-bounds-on-display", "ohos.window.DisplayBoundsRequest",
    "ohos.window.Acknowledgement"};
int OHAbility_Window_SetBoundsOnDisplay(const OHAbility_WindowDisplayBoundsRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_WindowAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetBoundsOnDisplay, &oc_WindowDisplayBoundsRequest,
                          &oc_WindowAcknowledgement, request, options,
                          completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Window_SetBoundsOnDisplayPromise(napi_env env,
                                           const OHAbility_WindowDisplayBoundsRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBoundsOnDisplay, &oc_WindowDisplayBoundsRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_SetCursorIcon = {"ohos.window", "set-cursor-icon",
                                                            "ohos.window.CursorIconRequest",
                                                            "ohos.window.Acknowledgement"};
int OHAbility_Window_SetCursorIcon(const OHAbility_CursorIconRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WindowAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetCursorIcon, &oc_CursorIconRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetCursorIconPromise(napi_env env,
                                                 const OHAbility_CursorIconRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetCursorIcon, &oc_CursorIconRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetCursorVisible = {"ohos.window", "set-cursor-visible",
                                                               "ohos.window.CursorVisibleRequest",
                                                               "ohos.window.Acknowledgement"};
int OHAbility_Window_SetCursorVisible(const OHAbility_CursorVisibleRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WindowAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetCursorVisible, &oc_CursorVisibleRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetCursorVisiblePromise(napi_env env,
                                                    const OHAbility_CursorVisibleRequest *request,
                                                    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetCursorVisible, &oc_CursorVisibleRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetCustomCursor = {"ohos.window", "set-custom-cursor",
                                                              "ohos.window.CustomCursorRequest",
                                                              "ohos.window.Acknowledgement"};
int OHAbility_Window_SetCustomCursor(const OHAbility_CustomCursorRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WindowAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetCustomCursor, &oc_CustomCursorRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetCustomCursorPromise(napi_env env,
                                                   const OHAbility_CustomCursorRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetCustomCursor, &oc_CustomCursorRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetDecorationFlags = {
    "ohos.window", "set-decoration-flags", "ohos.window.DecorationFlagsRequest",
    "ohos.window.Acknowledgement"};
int OHAbility_Window_SetDecorationFlags(const OHAbility_DecorationFlagsRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_WindowAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetDecorationFlags, &oc_DecorationFlagsRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Window_SetDecorationFlagsPromise(napi_env env,
                                           const OHAbility_DecorationFlagsRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetDecorationFlags, &oc_DecorationFlagsRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetDecorations = {"ohos.window", "set-decorations",
                                                             "ohos.window.DecorationsRequest",
                                                             "ohos.window.Acknowledgement"};
int OHAbility_Window_SetDecorations(const OHAbility_WindowDecorationsRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WindowAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetDecorations, &oc_WindowDecorationsRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetDecorationsPromise(napi_env env,
                                                  const OHAbility_WindowDecorationsRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetDecorations, &oc_WindowDecorationsRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetDraggable = {
    "ohos.window", "set-draggable", "ohos.window.DraggableRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetDraggable(const OHAbility_WindowDraggableRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WindowAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetDraggable, &oc_WindowDraggableRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetDraggablePromise(napi_env env,
                                                const OHAbility_WindowDraggableRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetDraggable, &oc_WindowDraggableRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetFocusable = {
    "ohos.window", "set-focusable", "ohos.window.FocusableRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetFocusable(const OHAbility_WindowFocusableRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WindowAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetFocusable, &oc_WindowFocusableRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetFocusablePromise(napi_env env,
                                                const OHAbility_WindowFocusableRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetFocusable, &oc_WindowFocusableRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetFullscreen = {"ohos.window", "set-fullscreen",
                                                            "ohos.window.FullscreenRequest",
                                                            "ohos.window.Acknowledgement"};
int OHAbility_Window_SetFullscreen(const OHAbility_WindowFullscreenRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WindowAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetFullscreen, &oc_WindowFullscreenRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetFullscreenPromise(napi_env env,
                                                 const OHAbility_WindowFullscreenRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetFullscreen, &oc_WindowFullscreenRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetImePosition = {"ohos.window", "set-ime-position",
                                                             "ohos.window.ImePositionRequest",
                                                             "ohos.window.ImePositionResponse"};
int OHAbility_Window_SetImePosition(const OHAbility_ImePositionRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_ImePositionResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ImePositionResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetImePosition, &oc_ImePositionRequest, &oc_ImePositionResponse,
                          request, options, completed_ImePositionResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetImePositionPromise(napi_env env,
                                                  const OHAbility_ImePositionRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetImePosition, &oc_ImePositionRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetInputRegion = {"ohos.window", "set-input-region",
                                                             "ohos.window.InputRegionRequest",
                                                             "ohos.window.Acknowledgement"};
int OHAbility_Window_SetInputRegion(const OHAbility_WindowInputRegionRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WindowAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetInputRegion, &oc_WindowInputRegionRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetInputRegionPromise(napi_env env,
                                                  const OHAbility_WindowInputRegionRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetInputRegion, &oc_WindowInputRegionRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetKeepScreenOn = {"ohos.window", "set-keep-screen-on",
                                                              "ohos.window.KeepScreenOnRequest",
                                                              "ohos.window.Acknowledgement"};
int OHAbility_Window_SetKeepScreenOn(const OHAbility_WindowKeepScreenOnRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WindowAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetKeepScreenOn, &oc_WindowKeepScreenOnRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Window_SetKeepScreenOnPromise(napi_env env,
                                        const OHAbility_WindowKeepScreenOnRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetKeepScreenOn, &oc_WindowKeepScreenOnRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetLimits = {
    "ohos.window", "set-limits", "ohos.window.LimitsRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetLimits(const OHAbility_WindowLimitsRequest *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_WindowAcknowledgement_Completion completion,
                               void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetLimits, &oc_WindowLimitsRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetLimitsPromise(napi_env env,
                                             const OHAbility_WindowLimitsRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetLimits, &oc_WindowLimitsRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetPrivacyMode = {
    "ohos.window", "set-privacy-mode", "ohos.window.PrivacyRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetPrivacyMode(const OHAbility_WindowPrivacyRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WindowAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetPrivacyMode, &oc_WindowPrivacyRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetPrivacyModePromise(napi_env env,
                                                  const OHAbility_WindowPrivacyRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetPrivacyMode, &oc_WindowPrivacyRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetShadow = {
    "ohos.window", "set-shadow", "ohos.window.ShadowRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetShadow(const OHAbility_WindowShadowRequest *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_WindowAcknowledgement_Completion completion,
                               void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetShadow, &oc_WindowShadowRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetShadowPromise(napi_env env,
                                             const OHAbility_WindowShadowRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetShadow, &oc_WindowShadowRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetStatusBar = {
    "ohos.window", "set-status-bar", "ohos.window.StatusBarRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetStatusBar(const OHAbility_WindowStatusBarRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WindowAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetStatusBar, &oc_WindowStatusBarRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetStatusBarPromise(napi_env env,
                                                const OHAbility_WindowStatusBarRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetStatusBar, &oc_WindowStatusBarRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetTitle = {
    "ohos.window", "set-title", "ohos.window.TitleRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetTitle(const OHAbility_WindowTitleRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_WindowAcknowledgement_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetTitle, &oc_WindowTitleRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetTitlePromise(napi_env env,
                                            const OHAbility_WindowTitleRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTitle, &oc_WindowTitleRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetTopmost = {
    "ohos.window", "set-topmost", "ohos.window.TopmostRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetTopmost(const OHAbility_WindowTopmostRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WindowAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetTopmost, &oc_WindowTopmostRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetTopmostPromise(napi_env env,
                                              const OHAbility_WindowTopmostRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTopmost, &oc_WindowTopmostRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetTouchable = {
    "ohos.window", "set-touchable", "ohos.window.TouchableRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_SetTouchable(const OHAbility_WindowTouchableRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WindowAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetTouchable, &oc_WindowTouchableRequest, &oc_WindowAcknowledgement,
                 request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetTouchablePromise(napi_env env,
                                                const OHAbility_WindowTouchableRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTouchable, &oc_WindowTouchableRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetWindowIcon = {"ohos.window", "set-window-icon",
                                                            "ohos.window.WindowIconRequest",
                                                            "ohos.window.Acknowledgement"};
int OHAbility_Window_SetWindowIcon(const OHAbility_WindowIconRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WindowAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetWindowIcon, &oc_WindowIconRequest, &oc_WindowAcknowledgement,
                          request, options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_SetWindowIconPromise(napi_env env,
                                                 const OHAbility_WindowIconRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetWindowIcon, &oc_WindowIconRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Show = {
    "ohos.window", "show", "ohos.window.WindowIdRequest", "ohos.window.Acknowledgement"};
int OHAbility_Window_Show(const OHAbility_WindowIdRequest *request,
                          const OHAbility_CallOptions *options,
                          OHAbility_WindowAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Show, &oc_WindowIdRequest, &oc_WindowAcknowledgement, request,
                          options, completed_WindowAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_ShowPromise(napi_env env, const OHAbility_WindowIdRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Show, &oc_WindowIdRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ShowPrompt = {
    "ohos.window", "show-prompt", "ohos.window.PromptRequest", "ohos.window.PromptResponse"};
int OHAbility_Window_ShowPrompt(const OHAbility_WindowPromptRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WindowPromptResponse_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowPromptResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ShowPrompt, &oc_WindowPromptRequest, &oc_WindowPromptResponse,
                          request, options, completed_WindowPromptResponse, ctx, 300000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Window_ShowPromptPromise(napi_env env,
                                              const OHAbility_WindowPromptRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ShowPrompt, &oc_WindowPromptRequest, request, options, 300000);
}
static const OHAbility_BridgeMethod method_ShowPromptChoice = {"ohos.window", "show-prompt-choice",
                                                               "ohos.window.PromptChoiceRequest",
                                                               "ohos.window.PromptChoiceResponse"};
int OHAbility_Window_ShowPromptChoice(const OHAbility_WindowPromptChoiceRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WindowPromptChoiceResponse_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WindowPromptChoiceResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ShowPromptChoice, &oc_WindowPromptChoiceRequest,
                          &oc_WindowPromptChoiceResponse, request, options,
                          completed_WindowPromptChoiceResponse, ctx, 300000);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Window_ShowPromptChoicePromise(napi_env env,
                                         const OHAbility_WindowPromptChoiceRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ShowPromptChoice, &oc_WindowPromptChoiceRequest, request,
                      options, 300000);
}
static int reply_MoveRequested(const OHAbility_WindowMoveResponse *response, void *context) {
    return oc_reply(response, context);
}
static int reply_CloseRequested(const OHAbility_WindowCloseResponse *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_Window_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "move-requested")) {
        if (!oc_named(request_type, response_type, "ohos.window.MoveRequested",
                      "ohos.window.MoveResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WindowMoveRequested request = {0};
        int status = oc_decode(env, &oc_WindowMoveRequested, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WindowMoveResponse, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_move_requested)
            handlers.on_move_requested(&request, reply_MoveRequested, &reply, handler_data);
        else {
            OHAbility_WindowMoveResponse response = {0};
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WindowMoveRequested, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "close-requested")) {
        if (!oc_named(request_type, response_type, "ohos.window.CloseRequested",
                      "ohos.window.CloseResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WindowCloseRequested request = {0};
        int status = oc_decode(env, &oc_WindowCloseRequested, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WindowCloseResponse, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_close_requested)
            handlers.on_close_requested(&request, reply_CloseRequested, &reply, handler_data);
        else {
            OHAbility_WindowCloseResponse response = {0};
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WindowCloseRequested, &request);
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
int OHAbility_Window_RegisterPlugin(const OHAbility_Window_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_UI,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.window", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
