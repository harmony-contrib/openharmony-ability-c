/* Generated named-contract facade. */
#include "contract_internal.h"
#include "native_internal.h"
#include "oh_ability_webview.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_NativeWebviewControllerEvent;
static const OC_Type oc_NativeWebviewEvent;
static const OC_Type oc_NativeWebviewKeyEvent;
static const OC_Type oc_NativeWebviewSettings;
static const OC_Type oc_WebviewAcknowledgement;
static const OC_Type oc_WebviewAsyncScriptResponse;
static const OC_Type oc_WebviewAudioMutedRequest;
static const OC_Type oc_WebviewAudioStateEvent;
static const OC_Type oc_WebviewBooleanResponse;
static const OC_Type oc_WebviewCallbackOptions;
static const OC_Type oc_WebviewCaptureResponse;
static const OC_Type oc_WebviewControllerEvent;
static const OC_Type oc_WebviewControllerRequest;
static const OC_Type oc_WebviewCookie;
static const OC_Type oc_WebviewCookiesResponse;
static const OC_Type oc_WebviewCreateRequest;
static const OC_Type oc_WebviewCreateResponse;
static const OC_Type oc_WebviewDefaultSetCookieRequest;
static const OC_Type oc_WebviewDefaultStoreRequest;
static const OC_Type oc_WebviewDocumentOptionsRequest;
static const OC_Type oc_WebviewDownloadEndEvent;
static const OC_Type oc_WebviewDownloadStartRequest;
static const OC_Type oc_WebviewDownloadStartResponse;
static const OC_Type oc_WebviewDragEvent;
static const OC_Type oc_WebviewDropEvent;
static const OC_Type oc_WebviewEngineLifecycleEvent;
static const OC_Type oc_WebviewEngineLifecycleResponse;
static const OC_Type oc_WebviewEventAcknowledgement;
static const OC_Type oc_WebviewHttpAuthRequestEvent;
static const OC_Type oc_WebviewHttpsInterceptRequest;
static const OC_Type oc_WebviewHttpsInterceptResponse;
static const OC_Type oc_WebviewInitializationScript;
static const OC_Type oc_WebviewLoadErrorEvent;
static const OC_Type oc_WebviewNativeCreateRequest;
static const OC_Type oc_WebviewNavigationRequest;
static const OC_Type oc_WebviewNavigationResponse;
static const OC_Type oc_WebviewNewWindowRequest;
static const OC_Type oc_WebviewNewWindowResponse;
static const OC_Type oc_WebviewPageEvent;
static const OC_Type oc_WebviewPdfConfig;
static const OC_Type oc_WebviewPermissionRequestEvent;
static const OC_Type oc_WebviewPickColorResponse;
static const OC_Type oc_WebviewPointerEvent;
static const OC_Type oc_WebviewPointerEventsRequest;
static const OC_Type oc_WebviewPrintRequest;
static const OC_Type oc_WebviewPrintResponse;
static const OC_Type oc_WebviewPrintStateEvent;
static const OC_Type oc_WebviewRegion;
static const OC_Type oc_WebviewRegisterHttpsInterceptRequest;
static const OC_Type oc_WebviewRenderExitedEvent;
static const OC_Type oc_WebviewResolveDownloadRequest;
static const OC_Type oc_WebviewResolveHttpAuthRequest;
static const OC_Type oc_WebviewResolvePermissionRequest;
static const OC_Type oc_WebviewResolveSslErrorRequest;
static const OC_Type oc_WebviewRestoreStateRequest;
static const OC_Type oc_WebviewSchemeDeclaration;
static const OC_Type oc_WebviewScriptRequest;
static const OC_Type oc_WebviewScriptResponse;
static const OC_Type oc_WebviewSetCookieRequest;
static const OC_Type oc_WebviewSnapshotRequest;
static const OC_Type oc_WebviewSnapshotResponse;
static const OC_Type oc_WebviewSslErrorEvent;
static const OC_Type oc_WebviewStateResponse;
static const OC_Type oc_WebviewStringResponse;
static const OC_Type oc_WebviewStyle;
static const OC_Type oc_WebviewTitleChangeEvent;
static const OC_Type oc_WebviewUserAgentRequest;
static const OC_Type oc_WebviewViewportRequest;
static const OC_Type oc_list_VecWebviewCookie = {OC_LIST, sizeof(OHAbility_WebviewCookieList), NULL,
                                                 0, &oc_WebviewCookie};
static const OC_Type oc_list_VecWebviewInitializationScript = {
    OC_LIST, sizeof(OHAbility_WebviewInitializationScriptList), NULL, 0,
    &oc_WebviewInitializationScript};
static const OC_Type oc_list_VecWebviewSchemeDeclaration = {
    OC_LIST, sizeof(OHAbility_WebviewSchemeDeclarationList), NULL, 0, &oc_WebviewSchemeDeclaration};
static const OC_Type oc_list_VecWebviewRegion = {OC_LIST, sizeof(OHAbility_WebviewRegionList), NULL,
                                                 0, &oc_WebviewRegion};
static const OC_Field fields_NativeWebviewControllerEvent[] = {
    {"id", offsetof(OHAbility_NativeWebviewControllerEvent, id), OC_REQUIRED, &oc_string},
    {"targetId", offsetof(OHAbility_NativeWebviewControllerEvent, target_id), OC_REQUIRED, &oc_u32},
    {"nativeTag", offsetof(OHAbility_NativeWebviewControllerEvent, native_tag), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_NativeWebviewControllerEvent = {
    OC_OBJECT, sizeof(OHAbility_NativeWebviewControllerEvent), fields_NativeWebviewControllerEvent,
    3, NULL};
OHAbility_NativeWebviewControllerEvent *
OHAbility_NativeWebviewControllerEvent_Clone(const OHAbility_NativeWebviewControllerEvent *value) {
    return oc_clone(&oc_NativeWebviewControllerEvent, value);
}
void OHAbility_NativeWebviewControllerEvent_Clear(OHAbility_NativeWebviewControllerEvent *value) {
    oc_clear(&oc_NativeWebviewControllerEvent, value);
}
void OHAbility_NativeWebviewControllerEvent_Destroy(OHAbility_NativeWebviewControllerEvent *value) {
    oc_destroy(&oc_NativeWebviewControllerEvent, value);
}
static const OC_Field fields_NativeWebviewEvent[] = {
    {"id", offsetof(OHAbility_NativeWebviewEvent, id), OC_REQUIRED, &oc_string},
    {"targetId", offsetof(OHAbility_NativeWebviewEvent, target_id), OC_REQUIRED, &oc_u32},
    {"phase", offsetof(OHAbility_NativeWebviewEvent, phase), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_NativeWebviewEvent, url), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_NativeWebviewEvent, title), OC_REQUIRED, &oc_string},
    {"loading", offsetof(OHAbility_NativeWebviewEvent, loading), OC_REQUIRED, &oc_bool},
    {"canGoBack", offsetof(OHAbility_NativeWebviewEvent, can_go_back), OC_REQUIRED, &oc_bool},
    {"canGoForward", offsetof(OHAbility_NativeWebviewEvent, can_go_forward), OC_REQUIRED, &oc_bool},
    {"message", offsetof(OHAbility_NativeWebviewEvent, message),
     offsetof(OHAbility_NativeWebviewEvent, has_message), &oc_string},
    {"code", offsetof(OHAbility_NativeWebviewEvent, code),
     offsetof(OHAbility_NativeWebviewEvent, has_code), &oc_i32},
};
static const OC_Type oc_NativeWebviewEvent = {OC_OBJECT, sizeof(OHAbility_NativeWebviewEvent),
                                              fields_NativeWebviewEvent, 10, NULL};
OHAbility_NativeWebviewEvent *
OHAbility_NativeWebviewEvent_Clone(const OHAbility_NativeWebviewEvent *value) {
    return oc_clone(&oc_NativeWebviewEvent, value);
}
void OHAbility_NativeWebviewEvent_Clear(OHAbility_NativeWebviewEvent *value) {
    oc_clear(&oc_NativeWebviewEvent, value);
}
void OHAbility_NativeWebviewEvent_Destroy(OHAbility_NativeWebviewEvent *value) {
    oc_destroy(&oc_NativeWebviewEvent, value);
}
static const OC_Field fields_NativeWebviewKeyEvent[] = {
    {"id", offsetof(OHAbility_NativeWebviewKeyEvent, id), OC_REQUIRED, &oc_string},
    {"targetId", offsetof(OHAbility_NativeWebviewKeyEvent, target_id), OC_REQUIRED, &oc_u32},
    {"kind", offsetof(OHAbility_NativeWebviewKeyEvent, kind), OC_REQUIRED, &oc_string},
    {"key", offsetof(OHAbility_NativeWebviewKeyEvent, key), OC_REQUIRED, &oc_string},
    {"code", offsetof(OHAbility_NativeWebviewKeyEvent, code), OC_REQUIRED, &oc_string},
    {"keyCode", offsetof(OHAbility_NativeWebviewKeyEvent, key_code), OC_REQUIRED, &oc_i32},
    {"shift", offsetof(OHAbility_NativeWebviewKeyEvent, shift), OC_REQUIRED, &oc_bool},
    {"ctrl", offsetof(OHAbility_NativeWebviewKeyEvent, ctrl), OC_REQUIRED, &oc_bool},
    {"alt", offsetof(OHAbility_NativeWebviewKeyEvent, alt), OC_REQUIRED, &oc_bool},
    {"meta", offsetof(OHAbility_NativeWebviewKeyEvent, meta), OC_REQUIRED, &oc_bool},
    {"repeat", offsetof(OHAbility_NativeWebviewKeyEvent, repeat), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_NativeWebviewKeyEvent = {OC_OBJECT, sizeof(OHAbility_NativeWebviewKeyEvent),
                                                 fields_NativeWebviewKeyEvent, 11, NULL};
OHAbility_NativeWebviewKeyEvent *
OHAbility_NativeWebviewKeyEvent_Clone(const OHAbility_NativeWebviewKeyEvent *value) {
    return oc_clone(&oc_NativeWebviewKeyEvent, value);
}
void OHAbility_NativeWebviewKeyEvent_Clear(OHAbility_NativeWebviewKeyEvent *value) {
    oc_clear(&oc_NativeWebviewKeyEvent, value);
}
void OHAbility_NativeWebviewKeyEvent_Destroy(OHAbility_NativeWebviewKeyEvent *value) {
    oc_destroy(&oc_NativeWebviewKeyEvent, value);
}
static const OC_Field fields_NativeWebviewSettings[] = {
    {"id", offsetof(OHAbility_NativeWebviewSettings, id), OC_REQUIRED, &oc_string},
    {"scrollEnabled", offsetof(OHAbility_NativeWebviewSettings, scroll_enabled), OC_REQUIRED,
     &oc_bool},
    {"injectedJavascript", offsetof(OHAbility_NativeWebviewSettings, injected_javascript),
     offsetof(OHAbility_NativeWebviewSettings, has_injected_javascript), &oc_string},
    {"htmlBaseUrl", offsetof(OHAbility_NativeWebviewSettings, html_base_url),
     offsetof(OHAbility_NativeWebviewSettings, has_html_base_url), &oc_string},
};
static const OC_Type oc_NativeWebviewSettings = {OC_OBJECT, sizeof(OHAbility_NativeWebviewSettings),
                                                 fields_NativeWebviewSettings, 4, NULL};
OHAbility_NativeWebviewSettings *
OHAbility_NativeWebviewSettings_Clone(const OHAbility_NativeWebviewSettings *value) {
    return oc_clone(&oc_NativeWebviewSettings, value);
}
void OHAbility_NativeWebviewSettings_Clear(OHAbility_NativeWebviewSettings *value) {
    oc_clear(&oc_NativeWebviewSettings, value);
}
void OHAbility_NativeWebviewSettings_Destroy(OHAbility_NativeWebviewSettings *value) {
    oc_destroy(&oc_NativeWebviewSettings, value);
}
static const OC_Field fields_WebviewAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_WebviewAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_WebviewAcknowledgement), fields_WebviewAcknowledgement, 1, NULL};
OHAbility_WebviewAcknowledgement *
OHAbility_WebviewAcknowledgement_Clone(const OHAbility_WebviewAcknowledgement *value) {
    return oc_clone(&oc_WebviewAcknowledgement, value);
}
void OHAbility_WebviewAcknowledgement_Clear(OHAbility_WebviewAcknowledgement *value) {
    oc_clear(&oc_WebviewAcknowledgement, value);
}
void OHAbility_WebviewAcknowledgement_Destroy(OHAbility_WebviewAcknowledgement *value) {
    oc_destroy(&oc_WebviewAcknowledgement, value);
}
static const OC_Field fields_WebviewAsyncScriptResponse[] = {
    {"ok", offsetof(OHAbility_WebviewAsyncScriptResponse, ok), OC_REQUIRED, &oc_bool},
    {"value", offsetof(OHAbility_WebviewAsyncScriptResponse, value),
     offsetof(OHAbility_WebviewAsyncScriptResponse, has_value), &oc_string},
    {"error", offsetof(OHAbility_WebviewAsyncScriptResponse, error),
     offsetof(OHAbility_WebviewAsyncScriptResponse, has_error), &oc_string},
    {"isSyntaxError", offsetof(OHAbility_WebviewAsyncScriptResponse, is_syntax_error), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_WebviewAsyncScriptResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_WebviewAsyncScriptResponse),
                                                      fields_WebviewAsyncScriptResponse, 4, NULL};
OHAbility_WebviewAsyncScriptResponse *
OHAbility_WebviewAsyncScriptResponse_Clone(const OHAbility_WebviewAsyncScriptResponse *value) {
    return oc_clone(&oc_WebviewAsyncScriptResponse, value);
}
void OHAbility_WebviewAsyncScriptResponse_Clear(OHAbility_WebviewAsyncScriptResponse *value) {
    oc_clear(&oc_WebviewAsyncScriptResponse, value);
}
void OHAbility_WebviewAsyncScriptResponse_Destroy(OHAbility_WebviewAsyncScriptResponse *value) {
    oc_destroy(&oc_WebviewAsyncScriptResponse, value);
}
static const OC_Field fields_WebviewAudioMutedRequest[] = {
    {"id", offsetof(OHAbility_WebviewAudioMutedRequest, id), OC_REQUIRED, &oc_string},
    {"muted", offsetof(OHAbility_WebviewAudioMutedRequest, muted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewAudioMutedRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewAudioMutedRequest),
                                                    fields_WebviewAudioMutedRequest, 2, NULL};
OHAbility_WebviewAudioMutedRequest *
OHAbility_WebviewAudioMutedRequest_Clone(const OHAbility_WebviewAudioMutedRequest *value) {
    return oc_clone(&oc_WebviewAudioMutedRequest, value);
}
void OHAbility_WebviewAudioMutedRequest_Clear(OHAbility_WebviewAudioMutedRequest *value) {
    oc_clear(&oc_WebviewAudioMutedRequest, value);
}
void OHAbility_WebviewAudioMutedRequest_Destroy(OHAbility_WebviewAudioMutedRequest *value) {
    oc_destroy(&oc_WebviewAudioMutedRequest, value);
}
static const OC_Field fields_WebviewAudioStateEvent[] = {
    {"id", offsetof(OHAbility_WebviewAudioStateEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewAudioStateEvent, native_tag), OC_REQUIRED, &oc_string},
    {"playing", offsetof(OHAbility_WebviewAudioStateEvent, playing), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewAudioStateEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewAudioStateEvent), fields_WebviewAudioStateEvent, 3, NULL};
OHAbility_WebviewAudioStateEvent *
OHAbility_WebviewAudioStateEvent_Clone(const OHAbility_WebviewAudioStateEvent *value) {
    return oc_clone(&oc_WebviewAudioStateEvent, value);
}
void OHAbility_WebviewAudioStateEvent_Clear(OHAbility_WebviewAudioStateEvent *value) {
    oc_clear(&oc_WebviewAudioStateEvent, value);
}
void OHAbility_WebviewAudioStateEvent_Destroy(OHAbility_WebviewAudioStateEvent *value) {
    oc_destroy(&oc_WebviewAudioStateEvent, value);
}
static const OC_Field fields_WebviewBooleanResponse[] = {
    {"value", offsetof(OHAbility_WebviewBooleanResponse, value), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewBooleanResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewBooleanResponse), fields_WebviewBooleanResponse, 1, NULL};
OHAbility_WebviewBooleanResponse *
OHAbility_WebviewBooleanResponse_Clone(const OHAbility_WebviewBooleanResponse *value) {
    return oc_clone(&oc_WebviewBooleanResponse, value);
}
void OHAbility_WebviewBooleanResponse_Clear(OHAbility_WebviewBooleanResponse *value) {
    oc_clear(&oc_WebviewBooleanResponse, value);
}
void OHAbility_WebviewBooleanResponse_Destroy(OHAbility_WebviewBooleanResponse *value) {
    oc_destroy(&oc_WebviewBooleanResponse, value);
}
static const OC_Field fields_WebviewCallbackOptions[] = {
    {"navigationIntercept", offsetof(OHAbility_WebviewCallbackOptions, navigation_intercept),
     OC_REQUIRED, &oc_bool},
    {"downloadStart", offsetof(OHAbility_WebviewCallbackOptions, download_start), OC_REQUIRED,
     &oc_bool},
    {"downloadEnd", offsetof(OHAbility_WebviewCallbackOptions, download_end), OC_REQUIRED,
     &oc_bool},
    {"titleChange", offsetof(OHAbility_WebviewCallbackOptions, title_change), OC_REQUIRED,
     &oc_bool},
    {"dragDrop", offsetof(OHAbility_WebviewCallbackOptions, drag_drop), OC_REQUIRED, &oc_bool},
    {"newWindow", offsetof(OHAbility_WebviewCallbackOptions, new_window), OC_REQUIRED, &oc_bool},
    {"pageBegin", offsetof(OHAbility_WebviewCallbackOptions, page_begin), OC_REQUIRED, &oc_bool},
    {"pageEnd", offsetof(OHAbility_WebviewCallbackOptions, page_end), OC_REQUIRED, &oc_bool},
    {"loadError", offsetof(OHAbility_WebviewCallbackOptions, load_error), OC_REQUIRED, &oc_bool},
    {"keyEvent", offsetof(OHAbility_WebviewCallbackOptions, key_event), OC_REQUIRED, &oc_bool},
    {"audioState", offsetof(OHAbility_WebviewCallbackOptions, audio_state), OC_REQUIRED, &oc_bool},
    {"windowExit", offsetof(OHAbility_WebviewCallbackOptions, window_exit), OC_REQUIRED, &oc_bool},
    {"renderExited", offsetof(OHAbility_WebviewCallbackOptions, render_exited), OC_REQUIRED,
     &oc_bool},
    {"permissionRequest", offsetof(OHAbility_WebviewCallbackOptions, permission_request),
     OC_REQUIRED, &oc_bool},
    {"httpAuthRequest", offsetof(OHAbility_WebviewCallbackOptions, http_auth_request), OC_REQUIRED,
     &oc_bool},
    {"sslError", offsetof(OHAbility_WebviewCallbackOptions, ssl_error), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewCallbackOptions = {
    OC_OBJECT, sizeof(OHAbility_WebviewCallbackOptions), fields_WebviewCallbackOptions, 16, NULL};
OHAbility_WebviewCallbackOptions *
OHAbility_WebviewCallbackOptions_Clone(const OHAbility_WebviewCallbackOptions *value) {
    return oc_clone(&oc_WebviewCallbackOptions, value);
}
void OHAbility_WebviewCallbackOptions_Clear(OHAbility_WebviewCallbackOptions *value) {
    oc_clear(&oc_WebviewCallbackOptions, value);
}
void OHAbility_WebviewCallbackOptions_Destroy(OHAbility_WebviewCallbackOptions *value) {
    oc_destroy(&oc_WebviewCallbackOptions, value);
}
static const OC_Field fields_WebviewCaptureResponse[] = {
    {"pngBase64", offsetof(OHAbility_WebviewCaptureResponse, png_base64), OC_REQUIRED, &oc_string},
    {"width", offsetof(OHAbility_WebviewCaptureResponse, width), OC_REQUIRED, &oc_u32},
    {"height", offsetof(OHAbility_WebviewCaptureResponse, height), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WebviewCaptureResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewCaptureResponse), fields_WebviewCaptureResponse, 3, NULL};
OHAbility_WebviewCaptureResponse *
OHAbility_WebviewCaptureResponse_Clone(const OHAbility_WebviewCaptureResponse *value) {
    return oc_clone(&oc_WebviewCaptureResponse, value);
}
void OHAbility_WebviewCaptureResponse_Clear(OHAbility_WebviewCaptureResponse *value) {
    oc_clear(&oc_WebviewCaptureResponse, value);
}
void OHAbility_WebviewCaptureResponse_Destroy(OHAbility_WebviewCaptureResponse *value) {
    oc_destroy(&oc_WebviewCaptureResponse, value);
}
static const OC_Field fields_WebviewControllerEvent[] = {
    {"id", offsetof(OHAbility_WebviewControllerEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewControllerEvent, native_tag), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewControllerEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewControllerEvent), fields_WebviewControllerEvent, 2, NULL};
OHAbility_WebviewControllerEvent *
OHAbility_WebviewControllerEvent_Clone(const OHAbility_WebviewControllerEvent *value) {
    return oc_clone(&oc_WebviewControllerEvent, value);
}
void OHAbility_WebviewControllerEvent_Clear(OHAbility_WebviewControllerEvent *value) {
    oc_clear(&oc_WebviewControllerEvent, value);
}
void OHAbility_WebviewControllerEvent_Destroy(OHAbility_WebviewControllerEvent *value) {
    oc_destroy(&oc_WebviewControllerEvent, value);
}
static const OC_Field fields_WebviewControllerRequest[] = {
    {"id", offsetof(OHAbility_WebviewControllerRequest, id), OC_REQUIRED, &oc_string},
    {"visible", offsetof(OHAbility_WebviewControllerRequest, visible),
     offsetof(OHAbility_WebviewControllerRequest, has_visible), &oc_bool},
    {"color", offsetof(OHAbility_WebviewControllerRequest, color),
     offsetof(OHAbility_WebviewControllerRequest, has_color), &oc_string},
    {"url", offsetof(OHAbility_WebviewControllerRequest, url),
     offsetof(OHAbility_WebviewControllerRequest, has_url), &oc_string},
    {"html", offsetof(OHAbility_WebviewControllerRequest, html),
     offsetof(OHAbility_WebviewControllerRequest, has_html), &oc_string},
    {"headers", offsetof(OHAbility_WebviewControllerRequest, headers),
     offsetof(OHAbility_WebviewControllerRequest, has_headers), &oc_map},
    {"zoom", offsetof(OHAbility_WebviewControllerRequest, zoom),
     offsetof(OHAbility_WebviewControllerRequest, has_zoom), &oc_f64},
    {"x", offsetof(OHAbility_WebviewControllerRequest, x),
     offsetof(OHAbility_WebviewControllerRequest, has_x), &oc_f64},
    {"y", offsetof(OHAbility_WebviewControllerRequest, y),
     offsetof(OHAbility_WebviewControllerRequest, has_y), &oc_f64},
    {"width", offsetof(OHAbility_WebviewControllerRequest, width),
     offsetof(OHAbility_WebviewControllerRequest, has_width), &oc_f64},
    {"height", offsetof(OHAbility_WebviewControllerRequest, height),
     offsetof(OHAbility_WebviewControllerRequest, has_height), &oc_f64},
};
static const OC_Type oc_WebviewControllerRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewControllerRequest),
                                                    fields_WebviewControllerRequest, 11, NULL};
OHAbility_WebviewControllerRequest *
OHAbility_WebviewControllerRequest_Clone(const OHAbility_WebviewControllerRequest *value) {
    return oc_clone(&oc_WebviewControllerRequest, value);
}
void OHAbility_WebviewControllerRequest_Clear(OHAbility_WebviewControllerRequest *value) {
    oc_clear(&oc_WebviewControllerRequest, value);
}
void OHAbility_WebviewControllerRequest_Destroy(OHAbility_WebviewControllerRequest *value) {
    oc_destroy(&oc_WebviewControllerRequest, value);
}
static const OC_Field fields_WebviewCookie[] = {
    {"name", offsetof(OHAbility_WebviewCookie, name), OC_REQUIRED, &oc_string},
    {"value", offsetof(OHAbility_WebviewCookie, value), OC_REQUIRED, &oc_string},
    {"domain", offsetof(OHAbility_WebviewCookie, domain), OC_REQUIRED, &oc_string},
    {"path", offsetof(OHAbility_WebviewCookie, path), OC_REQUIRED, &oc_string},
    {"secure", offsetof(OHAbility_WebviewCookie, secure), OC_REQUIRED, &oc_bool},
    {"httpOnly", offsetof(OHAbility_WebviewCookie, http_only), OC_REQUIRED, &oc_bool},
    {"sameSite", offsetof(OHAbility_WebviewCookie, same_site), OC_REQUIRED, &oc_string},
    {"expires", offsetof(OHAbility_WebviewCookie, expires),
     offsetof(OHAbility_WebviewCookie, has_expires), &oc_f64},
};
static const OC_Type oc_WebviewCookie = {OC_OBJECT, sizeof(OHAbility_WebviewCookie),
                                         fields_WebviewCookie, 8, NULL};
OHAbility_WebviewCookie *OHAbility_WebviewCookie_Clone(const OHAbility_WebviewCookie *value) {
    return oc_clone(&oc_WebviewCookie, value);
}
void OHAbility_WebviewCookie_Clear(OHAbility_WebviewCookie *value) {
    oc_clear(&oc_WebviewCookie, value);
}
void OHAbility_WebviewCookie_Destroy(OHAbility_WebviewCookie *value) {
    oc_destroy(&oc_WebviewCookie, value);
}
static const OC_Field fields_WebviewCookiesResponse[] = {
    {"cookies", offsetof(OHAbility_WebviewCookiesResponse, cookies), OC_REQUIRED,
     &oc_list_VecWebviewCookie},
};
static const OC_Type oc_WebviewCookiesResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewCookiesResponse), fields_WebviewCookiesResponse, 1, NULL};
OHAbility_WebviewCookiesResponse *
OHAbility_WebviewCookiesResponse_Clone(const OHAbility_WebviewCookiesResponse *value) {
    return oc_clone(&oc_WebviewCookiesResponse, value);
}
void OHAbility_WebviewCookiesResponse_Clear(OHAbility_WebviewCookiesResponse *value) {
    oc_clear(&oc_WebviewCookiesResponse, value);
}
void OHAbility_WebviewCookiesResponse_Destroy(OHAbility_WebviewCookiesResponse *value) {
    oc_destroy(&oc_WebviewCookiesResponse, value);
}
static const OC_Field fields_WebviewCreateRequest[] = {
    {"id", offsetof(OHAbility_WebviewCreateRequest, id), OC_REQUIRED, &oc_string},
    {"parentHandle", offsetof(OHAbility_WebviewCreateRequest, parent_handle),
     offsetof(OHAbility_WebviewCreateRequest, has_parent_handle), &oc_u32},
    {"windowId", offsetof(OHAbility_WebviewCreateRequest, window_id),
     offsetof(OHAbility_WebviewCreateRequest, has_window_id), &oc_i64},
    {"url", offsetof(OHAbility_WebviewCreateRequest, url),
     offsetof(OHAbility_WebviewCreateRequest, has_url), &oc_string},
    {"html", offsetof(OHAbility_WebviewCreateRequest, html),
     offsetof(OHAbility_WebviewCreateRequest, has_html), &oc_string},
    {"style", offsetof(OHAbility_WebviewCreateRequest, style), OC_REQUIRED, &oc_WebviewStyle},
    {"javascriptEnabled", offsetof(OHAbility_WebviewCreateRequest, javascript_enabled),
     offsetof(OHAbility_WebviewCreateRequest, has_javascript_enabled), &oc_bool},
    {"devtools", offsetof(OHAbility_WebviewCreateRequest, devtools),
     offsetof(OHAbility_WebviewCreateRequest, has_devtools), &oc_bool},
    {"domStorageAccess", offsetof(OHAbility_WebviewCreateRequest, dom_storage_access),
     offsetof(OHAbility_WebviewCreateRequest, has_dom_storage_access), &oc_bool},
    {"userAgent", offsetof(OHAbility_WebviewCreateRequest, user_agent),
     offsetof(OHAbility_WebviewCreateRequest, has_user_agent), &oc_string},
    {"autoplay", offsetof(OHAbility_WebviewCreateRequest, autoplay),
     offsetof(OHAbility_WebviewCreateRequest, has_autoplay), &oc_bool},
    {"initializationScripts", offsetof(OHAbility_WebviewCreateRequest, initialization_scripts),
     offsetof(OHAbility_WebviewCreateRequest, has_initialization_scripts),
     &oc_list_VecWebviewInitializationScript},
    {"headers", offsetof(OHAbility_WebviewCreateRequest, headers),
     offsetof(OHAbility_WebviewCreateRequest, has_headers), &oc_map},
    {"transparent", offsetof(OHAbility_WebviewCreateRequest, transparent),
     offsetof(OHAbility_WebviewCreateRequest, has_transparent), &oc_bool},
    {"clipboard", offsetof(OHAbility_WebviewCreateRequest, clipboard),
     offsetof(OHAbility_WebviewCreateRequest, has_clipboard), &oc_bool},
    {"zoomHotkeys", offsetof(OHAbility_WebviewCreateRequest, zoom_hotkeys),
     offsetof(OHAbility_WebviewCreateRequest, has_zoom_hotkeys), &oc_bool},
    {"dragDropOverlay", offsetof(OHAbility_WebviewCreateRequest, drag_drop_overlay),
     offsetof(OHAbility_WebviewCreateRequest, has_drag_drop_overlay), &oc_bool},
    {"httpsInterceptProtocolList",
     offsetof(OHAbility_WebviewCreateRequest, https_intercept_protocol_list),
     offsetof(OHAbility_WebviewCreateRequest, has_https_intercept_protocol_list), &oc_strings},
    {"incognito", offsetof(OHAbility_WebviewCreateRequest, incognito),
     offsetof(OHAbility_WebviewCreateRequest, has_incognito), &oc_bool},
    {"eventOptions", offsetof(OHAbility_WebviewCreateRequest, event_options), OC_REQUIRED,
     &oc_WebviewCallbackOptions},
};
static const OC_Type oc_WebviewCreateRequest = {OC_OBJECT, sizeof(OHAbility_WebviewCreateRequest),
                                                fields_WebviewCreateRequest, 20, NULL};
OHAbility_WebviewCreateRequest *
OHAbility_WebviewCreateRequest_Clone(const OHAbility_WebviewCreateRequest *value) {
    return oc_clone(&oc_WebviewCreateRequest, value);
}
void OHAbility_WebviewCreateRequest_Clear(OHAbility_WebviewCreateRequest *value) {
    oc_clear(&oc_WebviewCreateRequest, value);
}
void OHAbility_WebviewCreateRequest_Destroy(OHAbility_WebviewCreateRequest *value) {
    oc_destroy(&oc_WebviewCreateRequest, value);
}
static const OC_Field fields_WebviewCreateResponse[] = {
    {"id", offsetof(OHAbility_WebviewCreateResponse, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewCreateResponse = {OC_OBJECT, sizeof(OHAbility_WebviewCreateResponse),
                                                 fields_WebviewCreateResponse, 1, NULL};
OHAbility_WebviewCreateResponse *
OHAbility_WebviewCreateResponse_Clone(const OHAbility_WebviewCreateResponse *value) {
    return oc_clone(&oc_WebviewCreateResponse, value);
}
void OHAbility_WebviewCreateResponse_Clear(OHAbility_WebviewCreateResponse *value) {
    oc_clear(&oc_WebviewCreateResponse, value);
}
void OHAbility_WebviewCreateResponse_Destroy(OHAbility_WebviewCreateResponse *value) {
    oc_destroy(&oc_WebviewCreateResponse, value);
}
static const OC_Field fields_WebviewDefaultSetCookieRequest[] = {
    {"url", offsetof(OHAbility_WebviewDefaultSetCookieRequest, url), OC_REQUIRED, &oc_string},
    {"value", offsetof(OHAbility_WebviewDefaultSetCookieRequest, value), OC_REQUIRED, &oc_string},
    {"incognito", offsetof(OHAbility_WebviewDefaultSetCookieRequest, incognito),
     offsetof(OHAbility_WebviewDefaultSetCookieRequest, has_incognito), &oc_bool},
};
static const OC_Type oc_WebviewDefaultSetCookieRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewDefaultSetCookieRequest),
    fields_WebviewDefaultSetCookieRequest, 3, NULL};
OHAbility_WebviewDefaultSetCookieRequest *OHAbility_WebviewDefaultSetCookieRequest_Clone(
    const OHAbility_WebviewDefaultSetCookieRequest *value) {
    return oc_clone(&oc_WebviewDefaultSetCookieRequest, value);
}
void OHAbility_WebviewDefaultSetCookieRequest_Clear(
    OHAbility_WebviewDefaultSetCookieRequest *value) {
    oc_clear(&oc_WebviewDefaultSetCookieRequest, value);
}
void OHAbility_WebviewDefaultSetCookieRequest_Destroy(
    OHAbility_WebviewDefaultSetCookieRequest *value) {
    oc_destroy(&oc_WebviewDefaultSetCookieRequest, value);
}
static const OC_Field fields_WebviewDefaultStoreRequest[] = {
    {"incognito", offsetof(OHAbility_WebviewDefaultStoreRequest, incognito),
     offsetof(OHAbility_WebviewDefaultStoreRequest, has_incognito), &oc_bool},
};
static const OC_Type oc_WebviewDefaultStoreRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_WebviewDefaultStoreRequest),
                                                      fields_WebviewDefaultStoreRequest, 1, NULL};
OHAbility_WebviewDefaultStoreRequest *
OHAbility_WebviewDefaultStoreRequest_Clone(const OHAbility_WebviewDefaultStoreRequest *value) {
    return oc_clone(&oc_WebviewDefaultStoreRequest, value);
}
void OHAbility_WebviewDefaultStoreRequest_Clear(OHAbility_WebviewDefaultStoreRequest *value) {
    oc_clear(&oc_WebviewDefaultStoreRequest, value);
}
void OHAbility_WebviewDefaultStoreRequest_Destroy(OHAbility_WebviewDefaultStoreRequest *value) {
    oc_destroy(&oc_WebviewDefaultStoreRequest, value);
}
static const OC_Field fields_WebviewDocumentOptionsRequest[] = {
    {"id", offsetof(OHAbility_WebviewDocumentOptionsRequest, id), OC_REQUIRED, &oc_string},
    {"javascriptEnabled", offsetof(OHAbility_WebviewDocumentOptionsRequest, javascript_enabled),
     offsetof(OHAbility_WebviewDocumentOptionsRequest, has_javascript_enabled), &oc_bool},
    {"initializationScripts",
     offsetof(OHAbility_WebviewDocumentOptionsRequest, initialization_scripts),
     offsetof(OHAbility_WebviewDocumentOptionsRequest, has_initialization_scripts),
     &oc_list_VecWebviewInitializationScript},
};
static const OC_Type oc_WebviewDocumentOptionsRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewDocumentOptionsRequest),
    fields_WebviewDocumentOptionsRequest, 3, NULL};
OHAbility_WebviewDocumentOptionsRequest *OHAbility_WebviewDocumentOptionsRequest_Clone(
    const OHAbility_WebviewDocumentOptionsRequest *value) {
    return oc_clone(&oc_WebviewDocumentOptionsRequest, value);
}
void OHAbility_WebviewDocumentOptionsRequest_Clear(OHAbility_WebviewDocumentOptionsRequest *value) {
    oc_clear(&oc_WebviewDocumentOptionsRequest, value);
}
void OHAbility_WebviewDocumentOptionsRequest_Destroy(
    OHAbility_WebviewDocumentOptionsRequest *value) {
    oc_destroy(&oc_WebviewDocumentOptionsRequest, value);
}
static const OC_Field fields_WebviewDownloadEndEvent[] = {
    {"id", offsetof(OHAbility_WebviewDownloadEndEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewDownloadEndEvent, native_tag), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_WebviewDownloadEndEvent, url), OC_REQUIRED, &oc_string},
    {"tempPath", offsetof(OHAbility_WebviewDownloadEndEvent, temp_path),
     offsetof(OHAbility_WebviewDownloadEndEvent, has_temp_path), &oc_string},
    {"success", offsetof(OHAbility_WebviewDownloadEndEvent, success), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewDownloadEndEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewDownloadEndEvent), fields_WebviewDownloadEndEvent, 5, NULL};
OHAbility_WebviewDownloadEndEvent *
OHAbility_WebviewDownloadEndEvent_Clone(const OHAbility_WebviewDownloadEndEvent *value) {
    return oc_clone(&oc_WebviewDownloadEndEvent, value);
}
void OHAbility_WebviewDownloadEndEvent_Clear(OHAbility_WebviewDownloadEndEvent *value) {
    oc_clear(&oc_WebviewDownloadEndEvent, value);
}
void OHAbility_WebviewDownloadEndEvent_Destroy(OHAbility_WebviewDownloadEndEvent *value) {
    oc_destroy(&oc_WebviewDownloadEndEvent, value);
}
static const OC_Field fields_WebviewDownloadStartRequest[] = {
    {"id", offsetof(OHAbility_WebviewDownloadStartRequest, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewDownloadStartRequest, native_tag), OC_REQUIRED,
     &oc_string},
    {"url", offsetof(OHAbility_WebviewDownloadStartRequest, url), OC_REQUIRED, &oc_string},
    {"tempPath", offsetof(OHAbility_WebviewDownloadStartRequest, temp_path),
     offsetof(OHAbility_WebviewDownloadStartRequest, has_temp_path), &oc_string},
    {"suggestedName", offsetof(OHAbility_WebviewDownloadStartRequest, suggested_name),
     offsetof(OHAbility_WebviewDownloadStartRequest, has_suggested_name), &oc_string},
    {"downloadId", offsetof(OHAbility_WebviewDownloadStartRequest, download_id),
     offsetof(OHAbility_WebviewDownloadStartRequest, has_download_id), &oc_string},
};
static const OC_Type oc_WebviewDownloadStartRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewDownloadStartRequest), fields_WebviewDownloadStartRequest, 6,
    NULL};
OHAbility_WebviewDownloadStartRequest *
OHAbility_WebviewDownloadStartRequest_Clone(const OHAbility_WebviewDownloadStartRequest *value) {
    return oc_clone(&oc_WebviewDownloadStartRequest, value);
}
void OHAbility_WebviewDownloadStartRequest_Clear(OHAbility_WebviewDownloadStartRequest *value) {
    oc_clear(&oc_WebviewDownloadStartRequest, value);
}
void OHAbility_WebviewDownloadStartRequest_Destroy(OHAbility_WebviewDownloadStartRequest *value) {
    oc_destroy(&oc_WebviewDownloadStartRequest, value);
}
static const OC_Field fields_WebviewDownloadStartResponse[] = {
    {"allow", offsetof(OHAbility_WebviewDownloadStartResponse, allow), OC_REQUIRED, &oc_bool},
    {"tempPath", offsetof(OHAbility_WebviewDownloadStartResponse, temp_path),
     offsetof(OHAbility_WebviewDownloadStartResponse, has_temp_path), &oc_string},
    {"deferStart", offsetof(OHAbility_WebviewDownloadStartResponse, defer_start),
     offsetof(OHAbility_WebviewDownloadStartResponse, has_defer_start), &oc_bool},
};
static const OC_Type oc_WebviewDownloadStartResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewDownloadStartResponse), fields_WebviewDownloadStartResponse,
    3, NULL};
OHAbility_WebviewDownloadStartResponse *
OHAbility_WebviewDownloadStartResponse_Clone(const OHAbility_WebviewDownloadStartResponse *value) {
    return oc_clone(&oc_WebviewDownloadStartResponse, value);
}
void OHAbility_WebviewDownloadStartResponse_Clear(OHAbility_WebviewDownloadStartResponse *value) {
    oc_clear(&oc_WebviewDownloadStartResponse, value);
}
void OHAbility_WebviewDownloadStartResponse_Destroy(OHAbility_WebviewDownloadStartResponse *value) {
    oc_destroy(&oc_WebviewDownloadStartResponse, value);
}
static const OC_Field fields_WebviewDragEvent[] = {
    {"id", offsetof(OHAbility_WebviewDragEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewDragEvent, native_tag), OC_REQUIRED, &oc_string},
    {"x", offsetof(OHAbility_WebviewDragEvent, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_WebviewDragEvent, y), OC_REQUIRED, &oc_f64},
};
static const OC_Type oc_WebviewDragEvent = {OC_OBJECT, sizeof(OHAbility_WebviewDragEvent),
                                            fields_WebviewDragEvent, 4, NULL};
OHAbility_WebviewDragEvent *
OHAbility_WebviewDragEvent_Clone(const OHAbility_WebviewDragEvent *value) {
    return oc_clone(&oc_WebviewDragEvent, value);
}
void OHAbility_WebviewDragEvent_Clear(OHAbility_WebviewDragEvent *value) {
    oc_clear(&oc_WebviewDragEvent, value);
}
void OHAbility_WebviewDragEvent_Destroy(OHAbility_WebviewDragEvent *value) {
    oc_destroy(&oc_WebviewDragEvent, value);
}
static const OC_Field fields_WebviewDropEvent[] = {
    {"id", offsetof(OHAbility_WebviewDropEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewDropEvent, native_tag), OC_REQUIRED, &oc_string},
    {"x", offsetof(OHAbility_WebviewDropEvent, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_WebviewDropEvent, y), OC_REQUIRED, &oc_f64},
    {"paths", offsetof(OHAbility_WebviewDropEvent, paths), OC_REQUIRED, &oc_strings},
};
static const OC_Type oc_WebviewDropEvent = {OC_OBJECT, sizeof(OHAbility_WebviewDropEvent),
                                            fields_WebviewDropEvent, 5, NULL};
OHAbility_WebviewDropEvent *
OHAbility_WebviewDropEvent_Clone(const OHAbility_WebviewDropEvent *value) {
    return oc_clone(&oc_WebviewDropEvent, value);
}
void OHAbility_WebviewDropEvent_Clear(OHAbility_WebviewDropEvent *value) {
    oc_clear(&oc_WebviewDropEvent, value);
}
void OHAbility_WebviewDropEvent_Destroy(OHAbility_WebviewDropEvent *value) {
    oc_destroy(&oc_WebviewDropEvent, value);
}
static const OC_Field fields_WebviewEngineLifecycleEvent[] = {
    {"phase", offsetof(OHAbility_WebviewEngineLifecycleEvent, phase), OC_REQUIRED, &oc_string},
    {"schemes", offsetof(OHAbility_WebviewEngineLifecycleEvent, schemes), OC_REQUIRED,
     &oc_list_VecWebviewSchemeDeclaration},
};
static const OC_Type oc_WebviewEngineLifecycleEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewEngineLifecycleEvent), fields_WebviewEngineLifecycleEvent, 2,
    NULL};
OHAbility_WebviewEngineLifecycleEvent *
OHAbility_WebviewEngineLifecycleEvent_Clone(const OHAbility_WebviewEngineLifecycleEvent *value) {
    return oc_clone(&oc_WebviewEngineLifecycleEvent, value);
}
void OHAbility_WebviewEngineLifecycleEvent_Clear(OHAbility_WebviewEngineLifecycleEvent *value) {
    oc_clear(&oc_WebviewEngineLifecycleEvent, value);
}
void OHAbility_WebviewEngineLifecycleEvent_Destroy(OHAbility_WebviewEngineLifecycleEvent *value) {
    oc_destroy(&oc_WebviewEngineLifecycleEvent, value);
}
static const OC_Field fields_WebviewEngineLifecycleResponse[] = {
    {"accepted", offsetof(OHAbility_WebviewEngineLifecycleResponse, accepted), OC_REQUIRED,
     &oc_bool},
    {"schemes", offsetof(OHAbility_WebviewEngineLifecycleResponse, schemes), OC_REQUIRED,
     &oc_list_VecWebviewSchemeDeclaration},
};
static const OC_Type oc_WebviewEngineLifecycleResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewEngineLifecycleResponse),
    fields_WebviewEngineLifecycleResponse, 2, NULL};
OHAbility_WebviewEngineLifecycleResponse *OHAbility_WebviewEngineLifecycleResponse_Clone(
    const OHAbility_WebviewEngineLifecycleResponse *value) {
    return oc_clone(&oc_WebviewEngineLifecycleResponse, value);
}
void OHAbility_WebviewEngineLifecycleResponse_Clear(
    OHAbility_WebviewEngineLifecycleResponse *value) {
    oc_clear(&oc_WebviewEngineLifecycleResponse, value);
}
void OHAbility_WebviewEngineLifecycleResponse_Destroy(
    OHAbility_WebviewEngineLifecycleResponse *value) {
    oc_destroy(&oc_WebviewEngineLifecycleResponse, value);
}
static const OC_Field fields_WebviewEventAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_WebviewEventAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewEventAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_WebviewEventAcknowledgement), fields_WebviewEventAcknowledgement, 1,
    NULL};
OHAbility_WebviewEventAcknowledgement *
OHAbility_WebviewEventAcknowledgement_Clone(const OHAbility_WebviewEventAcknowledgement *value) {
    return oc_clone(&oc_WebviewEventAcknowledgement, value);
}
void OHAbility_WebviewEventAcknowledgement_Clear(OHAbility_WebviewEventAcknowledgement *value) {
    oc_clear(&oc_WebviewEventAcknowledgement, value);
}
void OHAbility_WebviewEventAcknowledgement_Destroy(OHAbility_WebviewEventAcknowledgement *value) {
    oc_destroy(&oc_WebviewEventAcknowledgement, value);
}
static const OC_Field fields_WebviewHttpAuthRequestEvent[] = {
    {"id", offsetof(OHAbility_WebviewHttpAuthRequestEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewHttpAuthRequestEvent, native_tag), OC_REQUIRED,
     &oc_string},
    {"requestId", offsetof(OHAbility_WebviewHttpAuthRequestEvent, request_id), OC_REQUIRED,
     &oc_string},
    {"host", offsetof(OHAbility_WebviewHttpAuthRequestEvent, host), OC_REQUIRED, &oc_string},
    {"realm", offsetof(OHAbility_WebviewHttpAuthRequestEvent, realm), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewHttpAuthRequestEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewHttpAuthRequestEvent), fields_WebviewHttpAuthRequestEvent, 5,
    NULL};
OHAbility_WebviewHttpAuthRequestEvent *
OHAbility_WebviewHttpAuthRequestEvent_Clone(const OHAbility_WebviewHttpAuthRequestEvent *value) {
    return oc_clone(&oc_WebviewHttpAuthRequestEvent, value);
}
void OHAbility_WebviewHttpAuthRequestEvent_Clear(OHAbility_WebviewHttpAuthRequestEvent *value) {
    oc_clear(&oc_WebviewHttpAuthRequestEvent, value);
}
void OHAbility_WebviewHttpAuthRequestEvent_Destroy(OHAbility_WebviewHttpAuthRequestEvent *value) {
    oc_destroy(&oc_WebviewHttpAuthRequestEvent, value);
}
static const OC_Field fields_WebviewHttpsInterceptRequest[] = {
    {"id", offsetof(OHAbility_WebviewHttpsInterceptRequest, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewHttpsInterceptRequest, native_tag), OC_REQUIRED,
     &oc_string},
    {"url", offsetof(OHAbility_WebviewHttpsInterceptRequest, url), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewHttpsInterceptRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewHttpsInterceptRequest), fields_WebviewHttpsInterceptRequest,
    3, NULL};
OHAbility_WebviewHttpsInterceptRequest *
OHAbility_WebviewHttpsInterceptRequest_Clone(const OHAbility_WebviewHttpsInterceptRequest *value) {
    return oc_clone(&oc_WebviewHttpsInterceptRequest, value);
}
void OHAbility_WebviewHttpsInterceptRequest_Clear(OHAbility_WebviewHttpsInterceptRequest *value) {
    oc_clear(&oc_WebviewHttpsInterceptRequest, value);
}
void OHAbility_WebviewHttpsInterceptRequest_Destroy(OHAbility_WebviewHttpsInterceptRequest *value) {
    oc_destroy(&oc_WebviewHttpsInterceptRequest, value);
}
static const OC_Field fields_WebviewHttpsInterceptResponse[] = {
    {"handled", offsetof(OHAbility_WebviewHttpsInterceptResponse, handled), OC_REQUIRED, &oc_bool},
    {"status", offsetof(OHAbility_WebviewHttpsInterceptResponse, status), OC_REQUIRED, &oc_u16},
    {"mimeType", offsetof(OHAbility_WebviewHttpsInterceptResponse, mime_type), OC_REQUIRED,
     &oc_string},
    {"body", offsetof(OHAbility_WebviewHttpsInterceptResponse, body), OC_REQUIRED, &oc_bytes},
};
static const OC_Type oc_WebviewHttpsInterceptResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewHttpsInterceptResponse),
    fields_WebviewHttpsInterceptResponse, 4, NULL};
OHAbility_WebviewHttpsInterceptResponse *OHAbility_WebviewHttpsInterceptResponse_Clone(
    const OHAbility_WebviewHttpsInterceptResponse *value) {
    return oc_clone(&oc_WebviewHttpsInterceptResponse, value);
}
void OHAbility_WebviewHttpsInterceptResponse_Clear(OHAbility_WebviewHttpsInterceptResponse *value) {
    oc_clear(&oc_WebviewHttpsInterceptResponse, value);
}
void OHAbility_WebviewHttpsInterceptResponse_Destroy(
    OHAbility_WebviewHttpsInterceptResponse *value) {
    oc_destroy(&oc_WebviewHttpsInterceptResponse, value);
}
static const OC_Field fields_WebviewInitializationScript[] = {
    {"script", offsetof(OHAbility_WebviewInitializationScript, script), OC_REQUIRED, &oc_string},
    {"scriptRules", offsetof(OHAbility_WebviewInitializationScript, script_rules), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_WebviewInitializationScript = {
    OC_OBJECT, sizeof(OHAbility_WebviewInitializationScript), fields_WebviewInitializationScript, 2,
    NULL};
OHAbility_WebviewInitializationScript *
OHAbility_WebviewInitializationScript_Clone(const OHAbility_WebviewInitializationScript *value) {
    return oc_clone(&oc_WebviewInitializationScript, value);
}
void OHAbility_WebviewInitializationScript_Clear(OHAbility_WebviewInitializationScript *value) {
    oc_clear(&oc_WebviewInitializationScript, value);
}
void OHAbility_WebviewInitializationScript_Destroy(OHAbility_WebviewInitializationScript *value) {
    oc_destroy(&oc_WebviewInitializationScript, value);
}
static const OC_Field fields_WebviewLoadErrorEvent[] = {
    {"id", offsetof(OHAbility_WebviewLoadErrorEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewLoadErrorEvent, native_tag), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_WebviewLoadErrorEvent, url), OC_REQUIRED, &oc_string},
    {"code", offsetof(OHAbility_WebviewLoadErrorEvent, code), OC_REQUIRED, &oc_i32},
    {"description", offsetof(OHAbility_WebviewLoadErrorEvent, description), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_WebviewLoadErrorEvent = {OC_OBJECT, sizeof(OHAbility_WebviewLoadErrorEvent),
                                                 fields_WebviewLoadErrorEvent, 5, NULL};
OHAbility_WebviewLoadErrorEvent *
OHAbility_WebviewLoadErrorEvent_Clone(const OHAbility_WebviewLoadErrorEvent *value) {
    return oc_clone(&oc_WebviewLoadErrorEvent, value);
}
void OHAbility_WebviewLoadErrorEvent_Clear(OHAbility_WebviewLoadErrorEvent *value) {
    oc_clear(&oc_WebviewLoadErrorEvent, value);
}
void OHAbility_WebviewLoadErrorEvent_Destroy(OHAbility_WebviewLoadErrorEvent *value) {
    oc_destroy(&oc_WebviewLoadErrorEvent, value);
}
static const OC_Field fields_WebviewNativeCreateRequest[] = {
    {"targetId", offsetof(OHAbility_WebviewNativeCreateRequest, target_id), OC_REQUIRED, &oc_u32},
    {"webview", offsetof(OHAbility_WebviewNativeCreateRequest, webview), OC_REQUIRED,
     &oc_WebviewCreateRequest},
    {"settings", offsetof(OHAbility_WebviewNativeCreateRequest, settings), OC_REQUIRED,
     &oc_NativeWebviewSettings},
};
static const OC_Type oc_WebviewNativeCreateRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_WebviewNativeCreateRequest),
                                                      fields_WebviewNativeCreateRequest, 3, NULL};
OHAbility_WebviewNativeCreateRequest *
OHAbility_WebviewNativeCreateRequest_Clone(const OHAbility_WebviewNativeCreateRequest *value) {
    return oc_clone(&oc_WebviewNativeCreateRequest, value);
}
void OHAbility_WebviewNativeCreateRequest_Clear(OHAbility_WebviewNativeCreateRequest *value) {
    oc_clear(&oc_WebviewNativeCreateRequest, value);
}
void OHAbility_WebviewNativeCreateRequest_Destroy(OHAbility_WebviewNativeCreateRequest *value) {
    oc_destroy(&oc_WebviewNativeCreateRequest, value);
}
static const OC_Field fields_WebviewNavigationRequest[] = {
    {"id", offsetof(OHAbility_WebviewNavigationRequest, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewNavigationRequest, native_tag), OC_REQUIRED,
     &oc_string},
    {"url", offsetof(OHAbility_WebviewNavigationRequest, url), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewNavigationRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewNavigationRequest),
                                                    fields_WebviewNavigationRequest, 3, NULL};
OHAbility_WebviewNavigationRequest *
OHAbility_WebviewNavigationRequest_Clone(const OHAbility_WebviewNavigationRequest *value) {
    return oc_clone(&oc_WebviewNavigationRequest, value);
}
void OHAbility_WebviewNavigationRequest_Clear(OHAbility_WebviewNavigationRequest *value) {
    oc_clear(&oc_WebviewNavigationRequest, value);
}
void OHAbility_WebviewNavigationRequest_Destroy(OHAbility_WebviewNavigationRequest *value) {
    oc_destroy(&oc_WebviewNavigationRequest, value);
}
static const OC_Field fields_WebviewNavigationResponse[] = {
    {"intercept", offsetof(OHAbility_WebviewNavigationResponse, intercept), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewNavigationResponse = {OC_OBJECT,
                                                     sizeof(OHAbility_WebviewNavigationResponse),
                                                     fields_WebviewNavigationResponse, 1, NULL};
OHAbility_WebviewNavigationResponse *
OHAbility_WebviewNavigationResponse_Clone(const OHAbility_WebviewNavigationResponse *value) {
    return oc_clone(&oc_WebviewNavigationResponse, value);
}
void OHAbility_WebviewNavigationResponse_Clear(OHAbility_WebviewNavigationResponse *value) {
    oc_clear(&oc_WebviewNavigationResponse, value);
}
void OHAbility_WebviewNavigationResponse_Destroy(OHAbility_WebviewNavigationResponse *value) {
    oc_destroy(&oc_WebviewNavigationResponse, value);
}
static const OC_Field fields_WebviewNewWindowRequest[] = {
    {"id", offsetof(OHAbility_WebviewNewWindowRequest, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewNewWindowRequest, native_tag), OC_REQUIRED, &oc_string},
    {"targetUrl", offsetof(OHAbility_WebviewNewWindowRequest, target_url), OC_REQUIRED, &oc_string},
    {"isAlert", offsetof(OHAbility_WebviewNewWindowRequest, is_alert), OC_REQUIRED, &oc_bool},
    {"isUserTrigger", offsetof(OHAbility_WebviewNewWindowRequest, is_user_trigger), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_WebviewNewWindowRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewNewWindowRequest), fields_WebviewNewWindowRequest, 5, NULL};
OHAbility_WebviewNewWindowRequest *
OHAbility_WebviewNewWindowRequest_Clone(const OHAbility_WebviewNewWindowRequest *value) {
    return oc_clone(&oc_WebviewNewWindowRequest, value);
}
void OHAbility_WebviewNewWindowRequest_Clear(OHAbility_WebviewNewWindowRequest *value) {
    oc_clear(&oc_WebviewNewWindowRequest, value);
}
void OHAbility_WebviewNewWindowRequest_Destroy(OHAbility_WebviewNewWindowRequest *value) {
    oc_destroy(&oc_WebviewNewWindowRequest, value);
}
static const OC_Field fields_WebviewNewWindowResponse[] = {
    {"allow", offsetof(OHAbility_WebviewNewWindowResponse, allow), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewNewWindowResponse = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewNewWindowResponse),
                                                    fields_WebviewNewWindowResponse, 1, NULL};
OHAbility_WebviewNewWindowResponse *
OHAbility_WebviewNewWindowResponse_Clone(const OHAbility_WebviewNewWindowResponse *value) {
    return oc_clone(&oc_WebviewNewWindowResponse, value);
}
void OHAbility_WebviewNewWindowResponse_Clear(OHAbility_WebviewNewWindowResponse *value) {
    oc_clear(&oc_WebviewNewWindowResponse, value);
}
void OHAbility_WebviewNewWindowResponse_Destroy(OHAbility_WebviewNewWindowResponse *value) {
    oc_destroy(&oc_WebviewNewWindowResponse, value);
}
static const OC_Field fields_WebviewPageEvent[] = {
    {"id", offsetof(OHAbility_WebviewPageEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewPageEvent, native_tag), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_WebviewPageEvent, url), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewPageEvent = {OC_OBJECT, sizeof(OHAbility_WebviewPageEvent),
                                            fields_WebviewPageEvent, 3, NULL};
OHAbility_WebviewPageEvent *
OHAbility_WebviewPageEvent_Clone(const OHAbility_WebviewPageEvent *value) {
    return oc_clone(&oc_WebviewPageEvent, value);
}
void OHAbility_WebviewPageEvent_Clear(OHAbility_WebviewPageEvent *value) {
    oc_clear(&oc_WebviewPageEvent, value);
}
void OHAbility_WebviewPageEvent_Destroy(OHAbility_WebviewPageEvent *value) {
    oc_destroy(&oc_WebviewPageEvent, value);
}
static const OC_Field fields_WebviewPdfConfig[] = {
    {"width", offsetof(OHAbility_WebviewPdfConfig, width),
     offsetof(OHAbility_WebviewPdfConfig, has_width), &oc_f64},
    {"height", offsetof(OHAbility_WebviewPdfConfig, height),
     offsetof(OHAbility_WebviewPdfConfig, has_height), &oc_f64},
    {"marginTop", offsetof(OHAbility_WebviewPdfConfig, margin_top),
     offsetof(OHAbility_WebviewPdfConfig, has_margin_top), &oc_f64},
    {"marginBottom", offsetof(OHAbility_WebviewPdfConfig, margin_bottom),
     offsetof(OHAbility_WebviewPdfConfig, has_margin_bottom), &oc_f64},
    {"marginLeft", offsetof(OHAbility_WebviewPdfConfig, margin_left),
     offsetof(OHAbility_WebviewPdfConfig, has_margin_left), &oc_f64},
    {"marginRight", offsetof(OHAbility_WebviewPdfConfig, margin_right),
     offsetof(OHAbility_WebviewPdfConfig, has_margin_right), &oc_f64},
    {"scale", offsetof(OHAbility_WebviewPdfConfig, scale),
     offsetof(OHAbility_WebviewPdfConfig, has_scale), &oc_f64},
    {"shouldPrintBackground", offsetof(OHAbility_WebviewPdfConfig, should_print_background),
     offsetof(OHAbility_WebviewPdfConfig, has_should_print_background), &oc_bool},
};
static const OC_Type oc_WebviewPdfConfig = {OC_OBJECT, sizeof(OHAbility_WebviewPdfConfig),
                                            fields_WebviewPdfConfig, 8, NULL};
OHAbility_WebviewPdfConfig *
OHAbility_WebviewPdfConfig_Clone(const OHAbility_WebviewPdfConfig *value) {
    return oc_clone(&oc_WebviewPdfConfig, value);
}
void OHAbility_WebviewPdfConfig_Clear(OHAbility_WebviewPdfConfig *value) {
    oc_clear(&oc_WebviewPdfConfig, value);
}
void OHAbility_WebviewPdfConfig_Destroy(OHAbility_WebviewPdfConfig *value) {
    oc_destroy(&oc_WebviewPdfConfig, value);
}
static const OC_Field fields_WebviewPermissionRequestEvent[] = {
    {"id", offsetof(OHAbility_WebviewPermissionRequestEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewPermissionRequestEvent, native_tag), OC_REQUIRED,
     &oc_string},
    {"requestId", offsetof(OHAbility_WebviewPermissionRequestEvent, request_id), OC_REQUIRED,
     &oc_string},
    {"origin", offsetof(OHAbility_WebviewPermissionRequestEvent, origin), OC_REQUIRED, &oc_string},
    {"resources", offsetof(OHAbility_WebviewPermissionRequestEvent, resources), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_WebviewPermissionRequestEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewPermissionRequestEvent),
    fields_WebviewPermissionRequestEvent, 5, NULL};
OHAbility_WebviewPermissionRequestEvent *OHAbility_WebviewPermissionRequestEvent_Clone(
    const OHAbility_WebviewPermissionRequestEvent *value) {
    return oc_clone(&oc_WebviewPermissionRequestEvent, value);
}
void OHAbility_WebviewPermissionRequestEvent_Clear(OHAbility_WebviewPermissionRequestEvent *value) {
    oc_clear(&oc_WebviewPermissionRequestEvent, value);
}
void OHAbility_WebviewPermissionRequestEvent_Destroy(
    OHAbility_WebviewPermissionRequestEvent *value) {
    oc_destroy(&oc_WebviewPermissionRequestEvent, value);
}
static const OC_Field fields_WebviewPickColorResponse[] = {
    {"r", offsetof(OHAbility_WebviewPickColorResponse, r), OC_REQUIRED, &oc_u32},
    {"g", offsetof(OHAbility_WebviewPickColorResponse, g), OC_REQUIRED, &oc_u32},
    {"b", offsetof(OHAbility_WebviewPickColorResponse, b), OC_REQUIRED, &oc_u32},
    {"a", offsetof(OHAbility_WebviewPickColorResponse, a), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WebviewPickColorResponse = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewPickColorResponse),
                                                    fields_WebviewPickColorResponse, 4, NULL};
OHAbility_WebviewPickColorResponse *
OHAbility_WebviewPickColorResponse_Clone(const OHAbility_WebviewPickColorResponse *value) {
    return oc_clone(&oc_WebviewPickColorResponse, value);
}
void OHAbility_WebviewPickColorResponse_Clear(OHAbility_WebviewPickColorResponse *value) {
    oc_clear(&oc_WebviewPickColorResponse, value);
}
void OHAbility_WebviewPickColorResponse_Destroy(OHAbility_WebviewPickColorResponse *value) {
    oc_destroy(&oc_WebviewPickColorResponse, value);
}
static const OC_Field fields_WebviewPointerEvent[] = {
    {"id", offsetof(OHAbility_WebviewPointerEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewPointerEvent, native_tag), OC_REQUIRED, &oc_string},
    {"x", offsetof(OHAbility_WebviewPointerEvent, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_WebviewPointerEvent, y), OC_REQUIRED, &oc_f64},
    {"button", offsetof(OHAbility_WebviewPointerEvent, button), OC_REQUIRED, &oc_i32},
    {"modifiers", offsetof(OHAbility_WebviewPointerEvent, modifiers), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WebviewPointerEvent = {OC_OBJECT, sizeof(OHAbility_WebviewPointerEvent),
                                               fields_WebviewPointerEvent, 6, NULL};
OHAbility_WebviewPointerEvent *
OHAbility_WebviewPointerEvent_Clone(const OHAbility_WebviewPointerEvent *value) {
    return oc_clone(&oc_WebviewPointerEvent, value);
}
void OHAbility_WebviewPointerEvent_Clear(OHAbility_WebviewPointerEvent *value) {
    oc_clear(&oc_WebviewPointerEvent, value);
}
void OHAbility_WebviewPointerEvent_Destroy(OHAbility_WebviewPointerEvent *value) {
    oc_destroy(&oc_WebviewPointerEvent, value);
}
static const OC_Field fields_WebviewPointerEventsRequest[] = {
    {"id", offsetof(OHAbility_WebviewPointerEventsRequest, id), OC_REQUIRED, &oc_string},
    {"enabled", offsetof(OHAbility_WebviewPointerEventsRequest, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewPointerEventsRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewPointerEventsRequest), fields_WebviewPointerEventsRequest, 2,
    NULL};
OHAbility_WebviewPointerEventsRequest *
OHAbility_WebviewPointerEventsRequest_Clone(const OHAbility_WebviewPointerEventsRequest *value) {
    return oc_clone(&oc_WebviewPointerEventsRequest, value);
}
void OHAbility_WebviewPointerEventsRequest_Clear(OHAbility_WebviewPointerEventsRequest *value) {
    oc_clear(&oc_WebviewPointerEventsRequest, value);
}
void OHAbility_WebviewPointerEventsRequest_Destroy(OHAbility_WebviewPointerEventsRequest *value) {
    oc_destroy(&oc_WebviewPointerEventsRequest, value);
}
static const OC_Field fields_WebviewPrintRequest[] = {
    {"id", offsetof(OHAbility_WebviewPrintRequest, id), OC_REQUIRED, &oc_string},
    {"path", offsetof(OHAbility_WebviewPrintRequest, path), OC_REQUIRED, &oc_string},
    {"pdfConfig", offsetof(OHAbility_WebviewPrintRequest, pdf_config),
     offsetof(OHAbility_WebviewPrintRequest, has_pdf_config), &oc_WebviewPdfConfig},
};
static const OC_Type oc_WebviewPrintRequest = {OC_OBJECT, sizeof(OHAbility_WebviewPrintRequest),
                                               fields_WebviewPrintRequest, 3, NULL};
OHAbility_WebviewPrintRequest *
OHAbility_WebviewPrintRequest_Clone(const OHAbility_WebviewPrintRequest *value) {
    return oc_clone(&oc_WebviewPrintRequest, value);
}
void OHAbility_WebviewPrintRequest_Clear(OHAbility_WebviewPrintRequest *value) {
    oc_clear(&oc_WebviewPrintRequest, value);
}
void OHAbility_WebviewPrintRequest_Destroy(OHAbility_WebviewPrintRequest *value) {
    oc_destroy(&oc_WebviewPrintRequest, value);
}
static const OC_Field fields_WebviewPrintResponse[] = {
    {"success", offsetof(OHAbility_WebviewPrintResponse, success), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewPrintResponse = {OC_OBJECT, sizeof(OHAbility_WebviewPrintResponse),
                                                fields_WebviewPrintResponse, 1, NULL};
OHAbility_WebviewPrintResponse *
OHAbility_WebviewPrintResponse_Clone(const OHAbility_WebviewPrintResponse *value) {
    return oc_clone(&oc_WebviewPrintResponse, value);
}
void OHAbility_WebviewPrintResponse_Clear(OHAbility_WebviewPrintResponse *value) {
    oc_clear(&oc_WebviewPrintResponse, value);
}
void OHAbility_WebviewPrintResponse_Destroy(OHAbility_WebviewPrintResponse *value) {
    oc_destroy(&oc_WebviewPrintResponse, value);
}
static const OC_Field fields_WebviewPrintStateEvent[] = {
    {"id", offsetof(OHAbility_WebviewPrintStateEvent, id), OC_REQUIRED, &oc_string},
    {"state", offsetof(OHAbility_WebviewPrintStateEvent, state), OC_REQUIRED, &oc_string},
    {"error", offsetof(OHAbility_WebviewPrintStateEvent, error),
     offsetof(OHAbility_WebviewPrintStateEvent, has_error), &oc_string},
};
static const OC_Type oc_WebviewPrintStateEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewPrintStateEvent), fields_WebviewPrintStateEvent, 3, NULL};
OHAbility_WebviewPrintStateEvent *
OHAbility_WebviewPrintStateEvent_Clone(const OHAbility_WebviewPrintStateEvent *value) {
    return oc_clone(&oc_WebviewPrintStateEvent, value);
}
void OHAbility_WebviewPrintStateEvent_Clear(OHAbility_WebviewPrintStateEvent *value) {
    oc_clear(&oc_WebviewPrintStateEvent, value);
}
void OHAbility_WebviewPrintStateEvent_Destroy(OHAbility_WebviewPrintStateEvent *value) {
    oc_destroy(&oc_WebviewPrintStateEvent, value);
}
static const OC_Field fields_WebviewRegion[] = {
    {"x", offsetof(OHAbility_WebviewRegion, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_WebviewRegion, y), OC_REQUIRED, &oc_f64},
    {"width", offsetof(OHAbility_WebviewRegion, width), OC_REQUIRED, &oc_f64},
    {"height", offsetof(OHAbility_WebviewRegion, height), OC_REQUIRED, &oc_f64},
};
static const OC_Type oc_WebviewRegion = {OC_OBJECT, sizeof(OHAbility_WebviewRegion),
                                         fields_WebviewRegion, 4, NULL};
OHAbility_WebviewRegion *OHAbility_WebviewRegion_Clone(const OHAbility_WebviewRegion *value) {
    return oc_clone(&oc_WebviewRegion, value);
}
void OHAbility_WebviewRegion_Clear(OHAbility_WebviewRegion *value) {
    oc_clear(&oc_WebviewRegion, value);
}
void OHAbility_WebviewRegion_Destroy(OHAbility_WebviewRegion *value) {
    oc_destroy(&oc_WebviewRegion, value);
}
static const OC_Field fields_WebviewRegisterHttpsInterceptRequest[] = {
    {"id", offsetof(OHAbility_WebviewRegisterHttpsInterceptRequest, id), OC_REQUIRED, &oc_string},
    {"protocols", offsetof(OHAbility_WebviewRegisterHttpsInterceptRequest, protocols), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_WebviewRegisterHttpsInterceptRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewRegisterHttpsInterceptRequest),
    fields_WebviewRegisterHttpsInterceptRequest, 2, NULL};
OHAbility_WebviewRegisterHttpsInterceptRequest *
OHAbility_WebviewRegisterHttpsInterceptRequest_Clone(
    const OHAbility_WebviewRegisterHttpsInterceptRequest *value) {
    return oc_clone(&oc_WebviewRegisterHttpsInterceptRequest, value);
}
void OHAbility_WebviewRegisterHttpsInterceptRequest_Clear(
    OHAbility_WebviewRegisterHttpsInterceptRequest *value) {
    oc_clear(&oc_WebviewRegisterHttpsInterceptRequest, value);
}
void OHAbility_WebviewRegisterHttpsInterceptRequest_Destroy(
    OHAbility_WebviewRegisterHttpsInterceptRequest *value) {
    oc_destroy(&oc_WebviewRegisterHttpsInterceptRequest, value);
}
static const OC_Field fields_WebviewRenderExitedEvent[] = {
    {"id", offsetof(OHAbility_WebviewRenderExitedEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewRenderExitedEvent, native_tag), OC_REQUIRED,
     &oc_string},
    {"reason", offsetof(OHAbility_WebviewRenderExitedEvent, reason), OC_REQUIRED, &oc_string},
    {"reasonCode", offsetof(OHAbility_WebviewRenderExitedEvent, reason_code), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_WebviewRenderExitedEvent = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewRenderExitedEvent),
                                                    fields_WebviewRenderExitedEvent, 4, NULL};
OHAbility_WebviewRenderExitedEvent *
OHAbility_WebviewRenderExitedEvent_Clone(const OHAbility_WebviewRenderExitedEvent *value) {
    return oc_clone(&oc_WebviewRenderExitedEvent, value);
}
void OHAbility_WebviewRenderExitedEvent_Clear(OHAbility_WebviewRenderExitedEvent *value) {
    oc_clear(&oc_WebviewRenderExitedEvent, value);
}
void OHAbility_WebviewRenderExitedEvent_Destroy(OHAbility_WebviewRenderExitedEvent *value) {
    oc_destroy(&oc_WebviewRenderExitedEvent, value);
}
static const OC_Field fields_WebviewResolveDownloadRequest[] = {
    {"id", offsetof(OHAbility_WebviewResolveDownloadRequest, id), OC_REQUIRED, &oc_string},
    {"downloadId", offsetof(OHAbility_WebviewResolveDownloadRequest, download_id), OC_REQUIRED,
     &oc_string},
    {"allow", offsetof(OHAbility_WebviewResolveDownloadRequest, allow), OC_REQUIRED, &oc_bool},
    {"path", offsetof(OHAbility_WebviewResolveDownloadRequest, path),
     offsetof(OHAbility_WebviewResolveDownloadRequest, has_path), &oc_string},
};
static const OC_Type oc_WebviewResolveDownloadRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewResolveDownloadRequest),
    fields_WebviewResolveDownloadRequest, 4, NULL};
OHAbility_WebviewResolveDownloadRequest *OHAbility_WebviewResolveDownloadRequest_Clone(
    const OHAbility_WebviewResolveDownloadRequest *value) {
    return oc_clone(&oc_WebviewResolveDownloadRequest, value);
}
void OHAbility_WebviewResolveDownloadRequest_Clear(OHAbility_WebviewResolveDownloadRequest *value) {
    oc_clear(&oc_WebviewResolveDownloadRequest, value);
}
void OHAbility_WebviewResolveDownloadRequest_Destroy(
    OHAbility_WebviewResolveDownloadRequest *value) {
    oc_destroy(&oc_WebviewResolveDownloadRequest, value);
}
static const OC_Field fields_WebviewResolveHttpAuthRequest[] = {
    {"id", offsetof(OHAbility_WebviewResolveHttpAuthRequest, id), OC_REQUIRED, &oc_string},
    {"requestId", offsetof(OHAbility_WebviewResolveHttpAuthRequest, request_id), OC_REQUIRED,
     &oc_string},
    {"action", offsetof(OHAbility_WebviewResolveHttpAuthRequest, action), OC_REQUIRED, &oc_string},
    {"username", offsetof(OHAbility_WebviewResolveHttpAuthRequest, username),
     offsetof(OHAbility_WebviewResolveHttpAuthRequest, has_username), &oc_string},
    {"password", offsetof(OHAbility_WebviewResolveHttpAuthRequest, password),
     offsetof(OHAbility_WebviewResolveHttpAuthRequest, has_password), &oc_string},
};
static const OC_Type oc_WebviewResolveHttpAuthRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewResolveHttpAuthRequest),
    fields_WebviewResolveHttpAuthRequest, 5, NULL};
OHAbility_WebviewResolveHttpAuthRequest *OHAbility_WebviewResolveHttpAuthRequest_Clone(
    const OHAbility_WebviewResolveHttpAuthRequest *value) {
    return oc_clone(&oc_WebviewResolveHttpAuthRequest, value);
}
void OHAbility_WebviewResolveHttpAuthRequest_Clear(OHAbility_WebviewResolveHttpAuthRequest *value) {
    oc_clear(&oc_WebviewResolveHttpAuthRequest, value);
}
void OHAbility_WebviewResolveHttpAuthRequest_Destroy(
    OHAbility_WebviewResolveHttpAuthRequest *value) {
    oc_destroy(&oc_WebviewResolveHttpAuthRequest, value);
}
static const OC_Field fields_WebviewResolvePermissionRequest[] = {
    {"id", offsetof(OHAbility_WebviewResolvePermissionRequest, id), OC_REQUIRED, &oc_string},
    {"requestId", offsetof(OHAbility_WebviewResolvePermissionRequest, request_id), OC_REQUIRED,
     &oc_string},
    {"allow", offsetof(OHAbility_WebviewResolvePermissionRequest, allow), OC_REQUIRED, &oc_bool},
    {"resources", offsetof(OHAbility_WebviewResolvePermissionRequest, resources), OC_REQUIRED,
     &oc_strings},
};
static const OC_Type oc_WebviewResolvePermissionRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewResolvePermissionRequest),
    fields_WebviewResolvePermissionRequest, 4, NULL};
OHAbility_WebviewResolvePermissionRequest *OHAbility_WebviewResolvePermissionRequest_Clone(
    const OHAbility_WebviewResolvePermissionRequest *value) {
    return oc_clone(&oc_WebviewResolvePermissionRequest, value);
}
void OHAbility_WebviewResolvePermissionRequest_Clear(
    OHAbility_WebviewResolvePermissionRequest *value) {
    oc_clear(&oc_WebviewResolvePermissionRequest, value);
}
void OHAbility_WebviewResolvePermissionRequest_Destroy(
    OHAbility_WebviewResolvePermissionRequest *value) {
    oc_destroy(&oc_WebviewResolvePermissionRequest, value);
}
static const OC_Field fields_WebviewResolveSslErrorRequest[] = {
    {"id", offsetof(OHAbility_WebviewResolveSslErrorRequest, id), OC_REQUIRED, &oc_string},
    {"requestId", offsetof(OHAbility_WebviewResolveSslErrorRequest, request_id), OC_REQUIRED,
     &oc_string},
    {"allow", offsetof(OHAbility_WebviewResolveSslErrorRequest, allow), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_WebviewResolveSslErrorRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewResolveSslErrorRequest),
    fields_WebviewResolveSslErrorRequest, 3, NULL};
OHAbility_WebviewResolveSslErrorRequest *OHAbility_WebviewResolveSslErrorRequest_Clone(
    const OHAbility_WebviewResolveSslErrorRequest *value) {
    return oc_clone(&oc_WebviewResolveSslErrorRequest, value);
}
void OHAbility_WebviewResolveSslErrorRequest_Clear(OHAbility_WebviewResolveSslErrorRequest *value) {
    oc_clear(&oc_WebviewResolveSslErrorRequest, value);
}
void OHAbility_WebviewResolveSslErrorRequest_Destroy(
    OHAbility_WebviewResolveSslErrorRequest *value) {
    oc_destroy(&oc_WebviewResolveSslErrorRequest, value);
}
static const OC_Field fields_WebviewRestoreStateRequest[] = {
    {"id", offsetof(OHAbility_WebviewRestoreStateRequest, id), OC_REQUIRED, &oc_string},
    {"stateBase64", offsetof(OHAbility_WebviewRestoreStateRequest, state_base64), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_WebviewRestoreStateRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_WebviewRestoreStateRequest),
                                                      fields_WebviewRestoreStateRequest, 2, NULL};
OHAbility_WebviewRestoreStateRequest *
OHAbility_WebviewRestoreStateRequest_Clone(const OHAbility_WebviewRestoreStateRequest *value) {
    return oc_clone(&oc_WebviewRestoreStateRequest, value);
}
void OHAbility_WebviewRestoreStateRequest_Clear(OHAbility_WebviewRestoreStateRequest *value) {
    oc_clear(&oc_WebviewRestoreStateRequest, value);
}
void OHAbility_WebviewRestoreStateRequest_Destroy(OHAbility_WebviewRestoreStateRequest *value) {
    oc_destroy(&oc_WebviewRestoreStateRequest, value);
}
static const OC_Field fields_WebviewSchemeDeclaration[] = {
    {"scheme", offsetof(OHAbility_WebviewSchemeDeclaration, scheme), OC_REQUIRED, &oc_string},
    {"options", offsetof(OHAbility_WebviewSchemeDeclaration, options), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WebviewSchemeDeclaration = {OC_OBJECT,
                                                    sizeof(OHAbility_WebviewSchemeDeclaration),
                                                    fields_WebviewSchemeDeclaration, 2, NULL};
OHAbility_WebviewSchemeDeclaration *
OHAbility_WebviewSchemeDeclaration_Clone(const OHAbility_WebviewSchemeDeclaration *value) {
    return oc_clone(&oc_WebviewSchemeDeclaration, value);
}
void OHAbility_WebviewSchemeDeclaration_Clear(OHAbility_WebviewSchemeDeclaration *value) {
    oc_clear(&oc_WebviewSchemeDeclaration, value);
}
void OHAbility_WebviewSchemeDeclaration_Destroy(OHAbility_WebviewSchemeDeclaration *value) {
    oc_destroy(&oc_WebviewSchemeDeclaration, value);
}
static const OC_Field fields_WebviewScriptRequest[] = {
    {"id", offsetof(OHAbility_WebviewScriptRequest, id), OC_REQUIRED, &oc_string},
    {"script", offsetof(OHAbility_WebviewScriptRequest, script), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewScriptRequest = {OC_OBJECT, sizeof(OHAbility_WebviewScriptRequest),
                                                fields_WebviewScriptRequest, 2, NULL};
OHAbility_WebviewScriptRequest *
OHAbility_WebviewScriptRequest_Clone(const OHAbility_WebviewScriptRequest *value) {
    return oc_clone(&oc_WebviewScriptRequest, value);
}
void OHAbility_WebviewScriptRequest_Clear(OHAbility_WebviewScriptRequest *value) {
    oc_clear(&oc_WebviewScriptRequest, value);
}
void OHAbility_WebviewScriptRequest_Destroy(OHAbility_WebviewScriptRequest *value) {
    oc_destroy(&oc_WebviewScriptRequest, value);
}
static const OC_Field fields_WebviewScriptResponse[] = {
    {"result", offsetof(OHAbility_WebviewScriptResponse, result),
     offsetof(OHAbility_WebviewScriptResponse, has_result), &oc_string},
};
static const OC_Type oc_WebviewScriptResponse = {OC_OBJECT, sizeof(OHAbility_WebviewScriptResponse),
                                                 fields_WebviewScriptResponse, 1, NULL};
OHAbility_WebviewScriptResponse *
OHAbility_WebviewScriptResponse_Clone(const OHAbility_WebviewScriptResponse *value) {
    return oc_clone(&oc_WebviewScriptResponse, value);
}
void OHAbility_WebviewScriptResponse_Clear(OHAbility_WebviewScriptResponse *value) {
    oc_clear(&oc_WebviewScriptResponse, value);
}
void OHAbility_WebviewScriptResponse_Destroy(OHAbility_WebviewScriptResponse *value) {
    oc_destroy(&oc_WebviewScriptResponse, value);
}
static const OC_Field fields_WebviewSetCookieRequest[] = {
    {"id", offsetof(OHAbility_WebviewSetCookieRequest, id), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_WebviewSetCookieRequest, url), OC_REQUIRED, &oc_string},
    {"value", offsetof(OHAbility_WebviewSetCookieRequest, value), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewSetCookieRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewSetCookieRequest), fields_WebviewSetCookieRequest, 3, NULL};
OHAbility_WebviewSetCookieRequest *
OHAbility_WebviewSetCookieRequest_Clone(const OHAbility_WebviewSetCookieRequest *value) {
    return oc_clone(&oc_WebviewSetCookieRequest, value);
}
void OHAbility_WebviewSetCookieRequest_Clear(OHAbility_WebviewSetCookieRequest *value) {
    oc_clear(&oc_WebviewSetCookieRequest, value);
}
void OHAbility_WebviewSetCookieRequest_Destroy(OHAbility_WebviewSetCookieRequest *value) {
    oc_destroy(&oc_WebviewSetCookieRequest, value);
}
static const OC_Field fields_WebviewSnapshotRequest[] = {
    {"id", offsetof(OHAbility_WebviewSnapshotRequest, id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewSnapshotRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewSnapshotRequest), fields_WebviewSnapshotRequest, 1, NULL};
OHAbility_WebviewSnapshotRequest *
OHAbility_WebviewSnapshotRequest_Clone(const OHAbility_WebviewSnapshotRequest *value) {
    return oc_clone(&oc_WebviewSnapshotRequest, value);
}
void OHAbility_WebviewSnapshotRequest_Clear(OHAbility_WebviewSnapshotRequest *value) {
    oc_clear(&oc_WebviewSnapshotRequest, value);
}
void OHAbility_WebviewSnapshotRequest_Destroy(OHAbility_WebviewSnapshotRequest *value) {
    oc_destroy(&oc_WebviewSnapshotRequest, value);
}
static const OC_Field fields_WebviewSnapshotResponse[] = {
    {"success", offsetof(OHAbility_WebviewSnapshotResponse, success), OC_REQUIRED, &oc_bool},
    {"width", offsetof(OHAbility_WebviewSnapshotResponse, width), OC_REQUIRED, &oc_u32},
    {"height", offsetof(OHAbility_WebviewSnapshotResponse, height), OC_REQUIRED, &oc_u32},
    {"rgbaLen", offsetof(OHAbility_WebviewSnapshotResponse, rgba_len), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_WebviewSnapshotResponse = {
    OC_OBJECT, sizeof(OHAbility_WebviewSnapshotResponse), fields_WebviewSnapshotResponse, 4, NULL};
OHAbility_WebviewSnapshotResponse *
OHAbility_WebviewSnapshotResponse_Clone(const OHAbility_WebviewSnapshotResponse *value) {
    return oc_clone(&oc_WebviewSnapshotResponse, value);
}
void OHAbility_WebviewSnapshotResponse_Clear(OHAbility_WebviewSnapshotResponse *value) {
    oc_clear(&oc_WebviewSnapshotResponse, value);
}
void OHAbility_WebviewSnapshotResponse_Destroy(OHAbility_WebviewSnapshotResponse *value) {
    oc_destroy(&oc_WebviewSnapshotResponse, value);
}
static const OC_Field fields_WebviewSslErrorEvent[] = {
    {"id", offsetof(OHAbility_WebviewSslErrorEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewSslErrorEvent, native_tag), OC_REQUIRED, &oc_string},
    {"requestId", offsetof(OHAbility_WebviewSslErrorEvent, request_id), OC_REQUIRED, &oc_string},
    {"url", offsetof(OHAbility_WebviewSslErrorEvent, url), OC_REQUIRED, &oc_string},
    {"errorCode", offsetof(OHAbility_WebviewSslErrorEvent, error_code), OC_REQUIRED, &oc_i32},
    {"errorName", offsetof(OHAbility_WebviewSslErrorEvent, error_name), OC_REQUIRED, &oc_string},
    {"isMainFrame", offsetof(OHAbility_WebviewSslErrorEvent, is_main_frame), OC_REQUIRED, &oc_bool},
    {"certDerBase64", offsetof(OHAbility_WebviewSslErrorEvent, cert_der_base64),
     offsetof(OHAbility_WebviewSslErrorEvent, has_cert_der_base64), &oc_string},
};
static const OC_Type oc_WebviewSslErrorEvent = {OC_OBJECT, sizeof(OHAbility_WebviewSslErrorEvent),
                                                fields_WebviewSslErrorEvent, 8, NULL};
OHAbility_WebviewSslErrorEvent *
OHAbility_WebviewSslErrorEvent_Clone(const OHAbility_WebviewSslErrorEvent *value) {
    return oc_clone(&oc_WebviewSslErrorEvent, value);
}
void OHAbility_WebviewSslErrorEvent_Clear(OHAbility_WebviewSslErrorEvent *value) {
    oc_clear(&oc_WebviewSslErrorEvent, value);
}
void OHAbility_WebviewSslErrorEvent_Destroy(OHAbility_WebviewSslErrorEvent *value) {
    oc_destroy(&oc_WebviewSslErrorEvent, value);
}
static const OC_Field fields_WebviewStateResponse[] = {
    {"stateBase64", offsetof(OHAbility_WebviewStateResponse, state_base64),
     offsetof(OHAbility_WebviewStateResponse, has_state_base64), &oc_string},
};
static const OC_Type oc_WebviewStateResponse = {OC_OBJECT, sizeof(OHAbility_WebviewStateResponse),
                                                fields_WebviewStateResponse, 1, NULL};
OHAbility_WebviewStateResponse *
OHAbility_WebviewStateResponse_Clone(const OHAbility_WebviewStateResponse *value) {
    return oc_clone(&oc_WebviewStateResponse, value);
}
void OHAbility_WebviewStateResponse_Clear(OHAbility_WebviewStateResponse *value) {
    oc_clear(&oc_WebviewStateResponse, value);
}
void OHAbility_WebviewStateResponse_Destroy(OHAbility_WebviewStateResponse *value) {
    oc_destroy(&oc_WebviewStateResponse, value);
}
static const OC_Field fields_WebviewStringResponse[] = {
    {"value", offsetof(OHAbility_WebviewStringResponse, value),
     offsetof(OHAbility_WebviewStringResponse, has_value), &oc_string},
};
static const OC_Type oc_WebviewStringResponse = {OC_OBJECT, sizeof(OHAbility_WebviewStringResponse),
                                                 fields_WebviewStringResponse, 1, NULL};
OHAbility_WebviewStringResponse *
OHAbility_WebviewStringResponse_Clone(const OHAbility_WebviewStringResponse *value) {
    return oc_clone(&oc_WebviewStringResponse, value);
}
void OHAbility_WebviewStringResponse_Clear(OHAbility_WebviewStringResponse *value) {
    oc_clear(&oc_WebviewStringResponse, value);
}
void OHAbility_WebviewStringResponse_Destroy(OHAbility_WebviewStringResponse *value) {
    oc_destroy(&oc_WebviewStringResponse, value);
}
static const OC_Field fields_WebviewStyle[] = {
    {"x", offsetof(OHAbility_WebviewStyle, x), offsetof(OHAbility_WebviewStyle, has_x), &oc_length},
    {"y", offsetof(OHAbility_WebviewStyle, y), offsetof(OHAbility_WebviewStyle, has_y), &oc_length},
    {"width", offsetof(OHAbility_WebviewStyle, width), offsetof(OHAbility_WebviewStyle, has_width),
     &oc_length},
    {"height", offsetof(OHAbility_WebviewStyle, height),
     offsetof(OHAbility_WebviewStyle, has_height), &oc_length},
    {"visible", offsetof(OHAbility_WebviewStyle, visible),
     offsetof(OHAbility_WebviewStyle, has_visible), &oc_bool},
    {"backgroundColor", offsetof(OHAbility_WebviewStyle, background_color),
     offsetof(OHAbility_WebviewStyle, has_background_color), &oc_string},
};
static const OC_Type oc_WebviewStyle = {OC_OBJECT, sizeof(OHAbility_WebviewStyle),
                                        fields_WebviewStyle, 6, NULL};
OHAbility_WebviewStyle *OHAbility_WebviewStyle_Clone(const OHAbility_WebviewStyle *value) {
    return oc_clone(&oc_WebviewStyle, value);
}
void OHAbility_WebviewStyle_Clear(OHAbility_WebviewStyle *value) {
    oc_clear(&oc_WebviewStyle, value);
}
void OHAbility_WebviewStyle_Destroy(OHAbility_WebviewStyle *value) {
    oc_destroy(&oc_WebviewStyle, value);
}
static const OC_Field fields_WebviewTitleChangeEvent[] = {
    {"id", offsetof(OHAbility_WebviewTitleChangeEvent, id), OC_REQUIRED, &oc_string},
    {"nativeTag", offsetof(OHAbility_WebviewTitleChangeEvent, native_tag), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_WebviewTitleChangeEvent, title), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewTitleChangeEvent = {
    OC_OBJECT, sizeof(OHAbility_WebviewTitleChangeEvent), fields_WebviewTitleChangeEvent, 3, NULL};
OHAbility_WebviewTitleChangeEvent *
OHAbility_WebviewTitleChangeEvent_Clone(const OHAbility_WebviewTitleChangeEvent *value) {
    return oc_clone(&oc_WebviewTitleChangeEvent, value);
}
void OHAbility_WebviewTitleChangeEvent_Clear(OHAbility_WebviewTitleChangeEvent *value) {
    oc_clear(&oc_WebviewTitleChangeEvent, value);
}
void OHAbility_WebviewTitleChangeEvent_Destroy(OHAbility_WebviewTitleChangeEvent *value) {
    oc_destroy(&oc_WebviewTitleChangeEvent, value);
}
static const OC_Field fields_WebviewUserAgentRequest[] = {
    {"id", offsetof(OHAbility_WebviewUserAgentRequest, id), OC_REQUIRED, &oc_string},
    {"userAgent", offsetof(OHAbility_WebviewUserAgentRequest, user_agent), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_WebviewUserAgentRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewUserAgentRequest), fields_WebviewUserAgentRequest, 2, NULL};
OHAbility_WebviewUserAgentRequest *
OHAbility_WebviewUserAgentRequest_Clone(const OHAbility_WebviewUserAgentRequest *value) {
    return oc_clone(&oc_WebviewUserAgentRequest, value);
}
void OHAbility_WebviewUserAgentRequest_Clear(OHAbility_WebviewUserAgentRequest *value) {
    oc_clear(&oc_WebviewUserAgentRequest, value);
}
void OHAbility_WebviewUserAgentRequest_Destroy(OHAbility_WebviewUserAgentRequest *value) {
    oc_destroy(&oc_WebviewUserAgentRequest, value);
}
static const OC_Field fields_WebviewViewportRequest[] = {
    {"id", offsetof(OHAbility_WebviewViewportRequest, id), OC_REQUIRED, &oc_string},
    {"frame", offsetof(OHAbility_WebviewViewportRequest, frame), OC_REQUIRED, &oc_WebviewRegion},
    {"clip", offsetof(OHAbility_WebviewViewportRequest, clip), OC_REQUIRED, &oc_WebviewRegion},
    {"inputRegions", offsetof(OHAbility_WebviewViewportRequest, input_regions), OC_REQUIRED,
     &oc_list_VecWebviewRegion},
};
static const OC_Type oc_WebviewViewportRequest = {
    OC_OBJECT, sizeof(OHAbility_WebviewViewportRequest), fields_WebviewViewportRequest, 4, NULL};
OHAbility_WebviewViewportRequest *
OHAbility_WebviewViewportRequest_Clone(const OHAbility_WebviewViewportRequest *value) {
    return oc_clone(&oc_WebviewViewportRequest, value);
}
void OHAbility_WebviewViewportRequest_Clear(OHAbility_WebviewViewportRequest *value) {
    oc_clear(&oc_WebviewViewportRequest, value);
}
void OHAbility_WebviewViewportRequest_Destroy(OHAbility_WebviewViewportRequest *value) {
    oc_destroy(&oc_WebviewViewportRequest, value);
}
typedef struct {
    OHAbility_WebviewAcknowledgement_Completion fn;
    void *data;
} Completion_WebviewAcknowledgement;
static void completed_WebviewAcknowledgement(int status, const void *value, const char *error,
                                             void *data) {
    Completion_WebviewAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewAsyncScriptResponse_Completion fn;
    void *data;
} Completion_WebviewAsyncScriptResponse;
static void completed_WebviewAsyncScriptResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_WebviewAsyncScriptResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewBooleanResponse_Completion fn;
    void *data;
} Completion_WebviewBooleanResponse;
static void completed_WebviewBooleanResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_WebviewBooleanResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewCaptureResponse_Completion fn;
    void *data;
} Completion_WebviewCaptureResponse;
static void completed_WebviewCaptureResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_WebviewCaptureResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewCookiesResponse_Completion fn;
    void *data;
} Completion_WebviewCookiesResponse;
static void completed_WebviewCookiesResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_WebviewCookiesResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewCreateResponse_Completion fn;
    void *data;
} Completion_WebviewCreateResponse;
static void completed_WebviewCreateResponse(int status, const void *value, const char *error,
                                            void *data) {
    Completion_WebviewCreateResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewPickColorResponse_Completion fn;
    void *data;
} Completion_WebviewPickColorResponse;
static void completed_WebviewPickColorResponse(int status, const void *value, const char *error,
                                               void *data) {
    Completion_WebviewPickColorResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewPrintResponse_Completion fn;
    void *data;
} Completion_WebviewPrintResponse;
static void completed_WebviewPrintResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_WebviewPrintResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewScriptResponse_Completion fn;
    void *data;
} Completion_WebviewScriptResponse;
static void completed_WebviewScriptResponse(int status, const void *value, const char *error,
                                            void *data) {
    Completion_WebviewScriptResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewSnapshotResponse_Completion fn;
    void *data;
} Completion_WebviewSnapshotResponse;
static void completed_WebviewSnapshotResponse(int status, const void *value, const char *error,
                                              void *data) {
    Completion_WebviewSnapshotResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewStateResponse_Completion fn;
    void *data;
} Completion_WebviewStateResponse;
static void completed_WebviewStateResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_WebviewStateResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_WebviewStringResponse_Completion fn;
    void *data;
} Completion_WebviewStringResponse;
static void completed_WebviewStringResponse(int status, const void *value, const char *error,
                                            void *data) {
    Completion_WebviewStringResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_CanGoBack = {"ohos.webview", "can-go-back",
                                                        "ohos.webview.ControllerRequest",
                                                        "ohos.webview.BooleanResponse"};
int OHAbility_Webview_CanGoBack(const OHAbility_WebviewControllerRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewBooleanResponse_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewBooleanResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CanGoBack, &oc_WebviewControllerRequest, &oc_WebviewBooleanResponse,
                 request, options, completed_WebviewBooleanResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_CanGoBackPromise(napi_env env,
                                              const OHAbility_WebviewControllerRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CanGoBack, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_CanGoForward = {"ohos.webview", "can-go-forward",
                                                           "ohos.webview.ControllerRequest",
                                                           "ohos.webview.BooleanResponse"};
int OHAbility_Webview_CanGoForward(const OHAbility_WebviewControllerRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewBooleanResponse_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewBooleanResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CanGoForward, &oc_WebviewControllerRequest, &oc_WebviewBooleanResponse,
                 request, options, completed_WebviewBooleanResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_CanGoForwardPromise(napi_env env,
                                                 const OHAbility_WebviewControllerRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CanGoForward, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_CaptureWebview = {"ohos.webview", "capture-webview",
                                                             "ohos.webview.ControllerRequest",
                                                             "ohos.webview.CaptureResponse"};
int OHAbility_Webview_CaptureWebview(const OHAbility_WebviewControllerRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewCaptureResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCaptureResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CaptureWebview, &oc_WebviewControllerRequest, &oc_WebviewCaptureResponse,
                 request, options, completed_WebviewCaptureResponse, ctx, 60000);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_CaptureWebviewPromise(napi_env env,
                                        const OHAbility_WebviewControllerRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CaptureWebview, &oc_WebviewControllerRequest, request, options,
                      60000);
}
static const OHAbility_BridgeMethod method_ClearAllBrowsingData = {
    "ohos.webview", "clear-all-browsing-data", "ohos.webview.ControllerRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ClearAllBrowsingData(const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_WebviewAcknowledgement_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ClearAllBrowsingData, &oc_WebviewControllerRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_ClearAllBrowsingDataPromise(napi_env env,
                                              const OHAbility_WebviewControllerRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ClearAllBrowsingData, &oc_WebviewControllerRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_ClearCookies = {"ohos.webview", "clear-cookies",
                                                           "ohos.webview.ControllerRequest",
                                                           "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ClearCookies(const OHAbility_WebviewControllerRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_ClearCookies, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_ClearCookiesPromise(napi_env env,
                                                 const OHAbility_WebviewControllerRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ClearCookies, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ConfigureNative = {"ohos.webview", "configure-native",
                                                              "ohos.webview.NativeSettings",
                                                              "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ConfigureNative(const OHAbility_NativeWebviewSettings *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WebviewAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_ConfigureNative, &oc_NativeWebviewSettings, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_ConfigureNativePromise(napi_env env,
                                                    const OHAbility_NativeWebviewSettings *request,
                                                    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ConfigureNative, &oc_NativeWebviewSettings, request, options, 0);
}
static const OHAbility_BridgeMethod method_CookiesDetails = {"ohos.webview", "cookies-details",
                                                             "ohos.webview.ControllerRequest",
                                                             "ohos.webview.CookiesResponse"};
int OHAbility_Webview_CookiesDetails(const OHAbility_WebviewControllerRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewCookiesResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCookiesResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CookiesDetails, &oc_WebviewControllerRequest, &oc_WebviewCookiesResponse,
                 request, options, completed_WebviewCookiesResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_CookiesDetailsPromise(napi_env env,
                                        const OHAbility_WebviewControllerRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CookiesDetails, &oc_WebviewControllerRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_CookiesWithUrl = {"ohos.webview", "cookies-with-url",
                                                             "ohos.webview.ControllerRequest",
                                                             "ohos.webview.StringResponse"};
int OHAbility_Webview_CookiesWithUrl(const OHAbility_WebviewControllerRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewStringResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewStringResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CookiesWithUrl, &oc_WebviewControllerRequest, &oc_WebviewStringResponse,
                 request, options, completed_WebviewStringResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_CookiesWithUrlPromise(napi_env env,
                                        const OHAbility_WebviewControllerRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CookiesWithUrl, &oc_WebviewControllerRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_Create = {
    "ohos.webview", "create", "ohos.webview.CreateRequest", "ohos.webview.CreateResponse"};
int OHAbility_Webview_Create(const OHAbility_WebviewCreateRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WebviewCreateResponse_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCreateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Create, &oc_WebviewCreateRequest, &oc_WebviewCreateResponse,
                          request, options, completed_WebviewCreateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_CreatePromise(napi_env env,
                                           const OHAbility_WebviewCreateRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Create, &oc_WebviewCreateRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_CreateNative = {"ohos.webview", "create-native",
                                                           "ohos.webview.NativeCreateRequest",
                                                           "ohos.webview.CreateResponse"};
int OHAbility_Webview_CreateNative(const OHAbility_WebviewNativeCreateRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewCreateResponse_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCreateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CreateNative, &oc_WebviewNativeCreateRequest, &oc_WebviewCreateResponse,
                 request, options, completed_WebviewCreateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_CreateNativePromise(napi_env env,
                                      const OHAbility_WebviewNativeCreateRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CreateNative, &oc_WebviewNativeCreateRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_CreatePdf = {
    "ohos.webview", "create-pdf", "ohos.webview.PrintRequest", "ohos.webview.PrintResponse"};
int OHAbility_Webview_CreatePdf(const OHAbility_WebviewPrintRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewPrintResponse_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewPrintResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_CreatePdf, &oc_WebviewPrintRequest, &oc_WebviewPrintResponse,
                          request, options, completed_WebviewPrintResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_CreatePdfPromise(napi_env env,
                                              const OHAbility_WebviewPrintRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CreatePdf, &oc_WebviewPrintRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_CreateWithNativeKeyboard = {
    "ohos.webview", "create-with-native-keyboard", "ohos.webview.CreateRequest",
    "ohos.webview.CreateResponse"};
int OHAbility_Webview_CreateWithNativeKeyboard(
    const OHAbility_WebviewCreateRequest *request, const OHAbility_CallOptions *options,
    OHAbility_WebviewCreateResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCreateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_CreateWithNativeKeyboard, &oc_WebviewCreateRequest,
                          &oc_WebviewCreateResponse, request, options,
                          completed_WebviewCreateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_CreateWithNativeKeyboardPromise(napi_env env,
                                                  const OHAbility_WebviewCreateRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CreateWithNativeKeyboard, &oc_WebviewCreateRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_DefaultClearCookies = {
    "ohos.webview", "default-clear-cookies", "ohos.webview.DefaultStoreRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_DefaultClearCookies(const OHAbility_WebviewDefaultStoreRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_WebviewAcknowledgement_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DefaultClearCookies, &oc_WebviewDefaultStoreRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_DefaultClearCookiesPromise(napi_env env,
                                             const OHAbility_WebviewDefaultStoreRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultClearCookies, &oc_WebviewDefaultStoreRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_DefaultClearHttpAuth = {
    "ohos.webview", "default-clear-http-auth", "ohos.webview.DefaultStoreRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_DefaultClearHttpAuth(const OHAbility_WebviewDefaultStoreRequest *request,
                                           const OHAbility_CallOptions *options,
                                           OHAbility_WebviewAcknowledgement_Completion completion,
                                           void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DefaultClearHttpAuth, &oc_WebviewDefaultStoreRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_DefaultClearHttpAuthPromise(napi_env env,
                                              const OHAbility_WebviewDefaultStoreRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultClearHttpAuth, &oc_WebviewDefaultStoreRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_DefaultClearResourceCache = {
    "ohos.webview", "default-clear-resource-cache", "ohos.webview.DefaultStoreRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_DefaultClearResourceCache(
    const OHAbility_WebviewDefaultStoreRequest *request, const OHAbility_CallOptions *options,
    OHAbility_WebviewAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DefaultClearResourceCache, &oc_WebviewDefaultStoreRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_DefaultClearResourceCachePromise(
    napi_env env, const OHAbility_WebviewDefaultStoreRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultClearResourceCache, &oc_WebviewDefaultStoreRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_DefaultClearWebStorage = {
    "ohos.webview", "default-clear-web-storage", "ohos.webview.DefaultStoreRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_DefaultClearWebStorage(const OHAbility_WebviewDefaultStoreRequest *request,
                                             const OHAbility_CallOptions *options,
                                             OHAbility_WebviewAcknowledgement_Completion completion,
                                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DefaultClearWebStorage, &oc_WebviewDefaultStoreRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_DefaultClearWebStoragePromise(napi_env env,
                                                const OHAbility_WebviewDefaultStoreRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultClearWebStorage, &oc_WebviewDefaultStoreRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_DefaultCookies = {"ohos.webview", "default-cookies",
                                                             "ohos.webview.DefaultStoreRequest",
                                                             "ohos.webview.CookiesResponse"};
int OHAbility_Webview_DefaultCookies(const OHAbility_WebviewDefaultStoreRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewCookiesResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewCookiesResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_DefaultCookies, &oc_WebviewDefaultStoreRequest, &oc_WebviewCookiesResponse,
                 request, options, completed_WebviewCookiesResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_DefaultCookiesPromise(napi_env env,
                                        const OHAbility_WebviewDefaultStoreRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultCookies, &oc_WebviewDefaultStoreRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_DefaultSetCookie = {
    "ohos.webview", "default-set-cookie", "ohos.webview.DefaultSetCookieRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_DefaultSetCookie(const OHAbility_WebviewDefaultSetCookieRequest *request,
                                       const OHAbility_CallOptions *options,
                                       OHAbility_WebviewAcknowledgement_Completion completion,
                                       void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DefaultSetCookie, &oc_WebviewDefaultSetCookieRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_DefaultSetCookiePromise(napi_env env,
                                          const OHAbility_WebviewDefaultSetCookieRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DefaultSetCookie, &oc_WebviewDefaultSetCookieRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_EvaluateAsyncScript = {
    "ohos.webview", "evaluate-async-script", "ohos.webview.ScriptRequest",
    "ohos.webview.AsyncScriptResponse"};
int OHAbility_Webview_EvaluateAsyncScript(
    const OHAbility_WebviewScriptRequest *request, const OHAbility_CallOptions *options,
    OHAbility_WebviewAsyncScriptResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAsyncScriptResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_EvaluateAsyncScript, &oc_WebviewScriptRequest,
                          &oc_WebviewAsyncScriptResponse, request, options,
                          completed_WebviewAsyncScriptResponse, ctx, 60000);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_EvaluateAsyncScriptPromise(napi_env env,
                                             const OHAbility_WebviewScriptRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_EvaluateAsyncScript, &oc_WebviewScriptRequest, request, options,
                      60000);
}
static const OHAbility_BridgeMethod method_EvaluateScript = {
    "ohos.webview", "evaluate-script", "ohos.webview.ScriptRequest", "ohos.webview.ScriptResponse"};
int OHAbility_Webview_EvaluateScript(const OHAbility_WebviewScriptRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewScriptResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewScriptResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_EvaluateScript, &oc_WebviewScriptRequest, &oc_WebviewScriptResponse,
                 request, options, completed_WebviewScriptResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_EvaluateScriptPromise(napi_env env,
                                                   const OHAbility_WebviewScriptRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_EvaluateScript, &oc_WebviewScriptRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Focus = {
    "ohos.webview", "focus", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_Focus(const OHAbility_WebviewControllerRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_WebviewAcknowledgement_Completion completion,
                            void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Focus, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_FocusPromise(napi_env env,
                                          const OHAbility_WebviewControllerRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Focus, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetUrl = {
    "ohos.webview", "get-url", "ohos.webview.ControllerRequest", "ohos.webview.StringResponse"};
int OHAbility_Webview_GetUrl(const OHAbility_WebviewControllerRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WebviewStringResponse_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewStringResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GetUrl, &oc_WebviewControllerRequest, &oc_WebviewStringResponse,
                          request, options, completed_WebviewStringResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_GetUrlPromise(napi_env env,
                                           const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetUrl, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GoBack = {
    "ohos.webview", "go-back", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_GoBack(const OHAbility_WebviewControllerRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WebviewAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_GoBack, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_GoBackPromise(napi_env env,
                                           const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GoBack, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GoForward = {
    "ohos.webview", "go-forward", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_GoForward(const OHAbility_WebviewControllerRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GoForward, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_GoForwardPromise(napi_env env,
                                              const OHAbility_WebviewControllerRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GoForward, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_LoadHtml = {
    "ohos.webview", "load-html", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_LoadHtml(const OHAbility_WebviewControllerRequest *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_WebviewAcknowledgement_Completion completion,
                               void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_LoadHtml, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_LoadHtmlPromise(napi_env env,
                                             const OHAbility_WebviewControllerRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_LoadHtml, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_LoadUrl = {
    "ohos.webview", "load-url", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_LoadUrl(const OHAbility_WebviewControllerRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_WebviewAcknowledgement_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_LoadUrl, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_LoadUrlPromise(napi_env env,
                                            const OHAbility_WebviewControllerRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_LoadUrl, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_PickColor = {"ohos.webview", "pick-color",
                                                        "ohos.webview.ControllerRequest",
                                                        "ohos.webview.PickColorResponse"};
int OHAbility_Webview_PickColor(const OHAbility_WebviewControllerRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewPickColorResponse_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewPickColorResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_PickColor, &oc_WebviewControllerRequest, &oc_WebviewPickColorResponse,
                 request, options, completed_WebviewPickColorResponse, ctx, 60000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_PickColorPromise(napi_env env,
                                              const OHAbility_WebviewControllerRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PickColor, &oc_WebviewControllerRequest, request, options,
                      60000);
}
static const OHAbility_BridgeMethod method_Print = {
    "ohos.webview", "print", "ohos.webview.PrintRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_Print(const OHAbility_WebviewPrintRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_WebviewAcknowledgement_Completion completion,
                            void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Print, &oc_WebviewPrintRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_PrintPromise(napi_env env,
                                          const OHAbility_WebviewPrintRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Print, &oc_WebviewPrintRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_RegisterHttpsIntercept = {
    "ohos.webview", "register-https-intercept", "ohos.webview.RegisterHttpsInterceptRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_RegisterHttpsIntercept(
    const OHAbility_WebviewRegisterHttpsInterceptRequest *request,
    const OHAbility_CallOptions *options, OHAbility_WebviewAcknowledgement_Completion completion,
    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_RegisterHttpsIntercept, &oc_WebviewRegisterHttpsInterceptRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_RegisterHttpsInterceptPromise(
    napi_env env, const OHAbility_WebviewRegisterHttpsInterceptRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_RegisterHttpsIntercept, &oc_WebviewRegisterHttpsInterceptRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_Reload = {
    "ohos.webview", "reload", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_Reload(const OHAbility_WebviewControllerRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WebviewAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Reload, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_ReloadPromise(napi_env env,
                                           const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Reload, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ReloadIgnoreCache = {
    "ohos.webview", "reload-ignore-cache", "ohos.webview.ControllerRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ReloadIgnoreCache(const OHAbility_WebviewControllerRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_WebviewAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ReloadIgnoreCache, &oc_WebviewControllerRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_ReloadIgnoreCachePromise(napi_env env,
                                           const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ReloadIgnoreCache, &oc_WebviewControllerRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_Remove = {
    "ohos.webview", "remove", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_Remove(const OHAbility_WebviewControllerRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_WebviewAcknowledgement_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Remove, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_RemovePromise(napi_env env,
                                           const OHAbility_WebviewControllerRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Remove, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ResolveDownload = {"ohos.webview", "resolve-download",
                                                              "ohos.webview.ResolveDownloadRequest",
                                                              "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ResolveDownload(const OHAbility_WebviewResolveDownloadRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WebviewAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ResolveDownload, &oc_WebviewResolveDownloadRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_ResolveDownloadPromise(napi_env env,
                                         const OHAbility_WebviewResolveDownloadRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ResolveDownload, &oc_WebviewResolveDownloadRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_ResolveHttpAuth = {"ohos.webview", "resolve-http-auth",
                                                              "ohos.webview.ResolveHttpAuthRequest",
                                                              "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ResolveHttpAuth(const OHAbility_WebviewResolveHttpAuthRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WebviewAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ResolveHttpAuth, &oc_WebviewResolveHttpAuthRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_ResolveHttpAuthPromise(napi_env env,
                                         const OHAbility_WebviewResolveHttpAuthRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ResolveHttpAuth, &oc_WebviewResolveHttpAuthRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_ResolvePermissionRequest = {
    "ohos.webview", "resolve-permission-request", "ohos.webview.ResolvePermissionRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ResolvePermissionRequest(
    const OHAbility_WebviewResolvePermissionRequest *request, const OHAbility_CallOptions *options,
    OHAbility_WebviewAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ResolvePermissionRequest, &oc_WebviewResolvePermissionRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_ResolvePermissionRequestPromise(
    napi_env env, const OHAbility_WebviewResolvePermissionRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ResolvePermissionRequest, &oc_WebviewResolvePermissionRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_ResolveSslError = {"ohos.webview", "resolve-ssl-error",
                                                              "ohos.webview.ResolveSslErrorRequest",
                                                              "ohos.webview.Acknowledgement"};
int OHAbility_Webview_ResolveSslError(const OHAbility_WebviewResolveSslErrorRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WebviewAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ResolveSslError, &oc_WebviewResolveSslErrorRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_ResolveSslErrorPromise(napi_env env,
                                         const OHAbility_WebviewResolveSslErrorRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ResolveSslError, &oc_WebviewResolveSslErrorRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_RestoreState = {"ohos.webview", "restore-state",
                                                           "ohos.webview.RestoreStateRequest",
                                                           "ohos.webview.BooleanResponse"};
int OHAbility_Webview_RestoreState(const OHAbility_WebviewRestoreStateRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewBooleanResponse_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewBooleanResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_RestoreState, &oc_WebviewRestoreStateRequest, &oc_WebviewBooleanResponse,
                 request, options, completed_WebviewBooleanResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_RestoreStatePromise(napi_env env,
                                      const OHAbility_WebviewRestoreStateRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_RestoreState, &oc_WebviewRestoreStateRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SerializeState = {"ohos.webview", "serialize-state",
                                                             "ohos.webview.ControllerRequest",
                                                             "ohos.webview.StateResponse"};
int OHAbility_Webview_SerializeState(const OHAbility_WebviewControllerRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_WebviewStateResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewStateResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SerializeState, &oc_WebviewControllerRequest, &oc_WebviewStateResponse,
                 request, options, completed_WebviewStateResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_SerializeStatePromise(napi_env env,
                                        const OHAbility_WebviewControllerRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SerializeState, &oc_WebviewControllerRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetAudioMuted = {"ohos.webview", "set-audio-muted",
                                                            "ohos.webview.AudioMutedRequest",
                                                            "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetAudioMuted(const OHAbility_WebviewAudioMutedRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_WebviewAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetAudioMuted, &oc_WebviewAudioMutedRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetAudioMutedPromise(napi_env env,
                                                  const OHAbility_WebviewAudioMutedRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetAudioMuted, &oc_WebviewAudioMutedRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetBackgroundColor = {
    "ohos.webview", "set-background-color", "ohos.webview.ControllerRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetBackgroundColor(const OHAbility_WebviewControllerRequest *request,
                                         const OHAbility_CallOptions *options,
                                         OHAbility_WebviewAcknowledgement_Completion completion,
                                         void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetBackgroundColor, &oc_WebviewControllerRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_SetBackgroundColorPromise(napi_env env,
                                            const OHAbility_WebviewControllerRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBackgroundColor, &oc_WebviewControllerRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_SetBounds = {
    "ohos.webview", "set-bounds", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetBounds(const OHAbility_WebviewControllerRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetBounds, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetBoundsPromise(napi_env env,
                                              const OHAbility_WebviewControllerRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBounds, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetCookie = {
    "ohos.webview", "set-cookie", "ohos.webview.SetCookieRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetCookie(const OHAbility_WebviewSetCookieRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_WebviewAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetCookie, &oc_WebviewSetCookieRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetCookiePromise(napi_env env,
                                              const OHAbility_WebviewSetCookieRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetCookie, &oc_WebviewSetCookieRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetPointerEvents = {"ohos.webview", "set-pointer-events",
                                                               "ohos.webview.PointerEventsRequest",
                                                               "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetPointerEvents(const OHAbility_WebviewPointerEventsRequest *request,
                                       const OHAbility_CallOptions *options,
                                       OHAbility_WebviewAcknowledgement_Completion completion,
                                       void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetPointerEvents, &oc_WebviewPointerEventsRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_SetPointerEventsPromise(napi_env env,
                                          const OHAbility_WebviewPointerEventsRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetPointerEvents, &oc_WebviewPointerEventsRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_SetUserAgent = {"ohos.webview", "set-user-agent",
                                                           "ohos.webview.UserAgentRequest",
                                                           "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetUserAgent(const OHAbility_WebviewUserAgentRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetUserAgent, &oc_WebviewUserAgentRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetUserAgentPromise(napi_env env,
                                                 const OHAbility_WebviewUserAgentRequest *request,
                                                 const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetUserAgent, &oc_WebviewUserAgentRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetViewport = {
    "ohos.webview", "set-viewport", "ohos.webview.ViewportRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetViewport(const OHAbility_WebviewViewportRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WebviewAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetViewport, &oc_WebviewViewportRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetViewportPromise(napi_env env,
                                                const OHAbility_WebviewViewportRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetViewport, &oc_WebviewViewportRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetVisible = {"ohos.webview", "set-visible",
                                                         "ohos.webview.ControllerRequest",
                                                         "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetVisible(const OHAbility_WebviewControllerRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_WebviewAcknowledgement_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetVisible, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetVisiblePromise(napi_env env,
                                               const OHAbility_WebviewControllerRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetVisible, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetWebDebuggingAccess = {
    "ohos.webview", "set-web-debugging-access", "ohos.webview.ControllerRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetWebDebuggingAccess(const OHAbility_WebviewControllerRequest *request,
                                            const OHAbility_CallOptions *options,
                                            OHAbility_WebviewAcknowledgement_Completion completion,
                                            void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetWebDebuggingAccess, &oc_WebviewControllerRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Webview_SetWebDebuggingAccessPromise(napi_env env,
                                               const OHAbility_WebviewControllerRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetWebDebuggingAccess, &oc_WebviewControllerRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_SetZoom = {
    "ohos.webview", "set-zoom", "ohos.webview.ControllerRequest", "ohos.webview.Acknowledgement"};
int OHAbility_Webview_SetZoom(const OHAbility_WebviewControllerRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_WebviewAcknowledgement_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetZoom, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                          request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_SetZoomPromise(napi_env env,
                                            const OHAbility_WebviewControllerRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetZoom, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_StopLoading = {"ohos.webview", "stop-loading",
                                                          "ohos.webview.ControllerRequest",
                                                          "ohos.webview.Acknowledgement"};
int OHAbility_Webview_StopLoading(const OHAbility_WebviewControllerRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_WebviewAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_StopLoading, &oc_WebviewControllerRequest, &oc_WebviewAcknowledgement,
                 request, options, completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_StopLoadingPromise(napi_env env,
                                                const OHAbility_WebviewControllerRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_StopLoading, &oc_WebviewControllerRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_UpdateDocumentOptions = {
    "ohos.webview", "update-document-options", "ohos.webview.DocumentOptionsRequest",
    "ohos.webview.Acknowledgement"};
int OHAbility_Webview_UpdateDocumentOptions(const OHAbility_WebviewDocumentOptionsRequest *request,
                                            const OHAbility_CallOptions *options,
                                            OHAbility_WebviewAcknowledgement_Completion completion,
                                            void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_UpdateDocumentOptions, &oc_WebviewDocumentOptionsRequest,
                          &oc_WebviewAcknowledgement, request, options,
                          completed_WebviewAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_UpdateDocumentOptionsPromise(
    napi_env env, const OHAbility_WebviewDocumentOptionsRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UpdateDocumentOptions, &oc_WebviewDocumentOptionsRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_WebPageSnapshot = {"ohos.webview", "web-page-snapshot",
                                                              "ohos.webview.SnapshotRequest",
                                                              "ohos.webview.SnapshotResponse"};
int OHAbility_Webview_WebPageSnapshot(const OHAbility_WebviewSnapshotRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_WebviewSnapshotResponse_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_WebviewSnapshotResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_WebPageSnapshot, &oc_WebviewSnapshotRequest, &oc_WebviewSnapshotResponse,
                 request, options, completed_WebviewSnapshotResponse, ctx, 60000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Webview_WebPageSnapshotPromise(napi_env env,
                                                    const OHAbility_WebviewSnapshotRequest *request,
                                                    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WebPageSnapshot, &oc_WebviewSnapshotRequest, request, options,
                      60000);
}
static int reply_SealEngineSchemes(const OHAbility_WebviewEngineLifecycleResponse *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_BeforeEngineInit(const OHAbility_WebviewEngineLifecycleResponse *response,
                                  void *context) {
    return oc_reply(response, context);
}
static int reply_EngineInitialized(const OHAbility_WebviewEngineLifecycleResponse *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_NativeControllerAttached(const OHAbility_WebviewEventAcknowledgement *response,
                                          void *context) {
    return oc_reply(response, context);
}
static int reply_NativeControllerRemoved(const OHAbility_WebviewEventAcknowledgement *response,
                                         void *context) {
    return oc_reply(response, context);
}
static int reply_NativeEvent(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_NativeKeyEvent(const OHAbility_WebviewEventAcknowledgement *response,
                                void *context) {
    return oc_reply(response, context);
}
static int reply_ControllerAttached(const OHAbility_WebviewEventAcknowledgement *response,
                                    void *context) {
    return oc_reply(response, context);
}
static int reply_ControllerRemoved(const OHAbility_WebviewEventAcknowledgement *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_NavigationRequest(const OHAbility_WebviewNavigationResponse *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_NewWindowRequest(const OHAbility_WebviewNewWindowResponse *response,
                                  void *context) {
    return oc_reply(response, context);
}
static int reply_DragEnter(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_DragOver(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_DragLeave(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_DragDrop(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_PointerDown(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_PageBegin(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_PageEnd(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_LoadError(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_DownloadStart(const OHAbility_WebviewDownloadStartResponse *response,
                               void *context) {
    return oc_reply(response, context);
}
static int reply_DownloadEnd(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_TitleChange(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_PrintState(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_HttpsIntercept(const OHAbility_WebviewHttpsInterceptResponse *response,
                                void *context) {
    return oc_reply(response, context);
}
static int reply_AudioStateChanged(const OHAbility_WebviewEventAcknowledgement *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_WindowExit(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static int reply_RenderExited(const OHAbility_WebviewEventAcknowledgement *response,
                              void *context) {
    return oc_reply(response, context);
}
static int reply_PermissionRequest(const OHAbility_WebviewEventAcknowledgement *response,
                                   void *context) {
    return oc_reply(response, context);
}
static int reply_HttpAuthRequest(const OHAbility_WebviewEventAcknowledgement *response,
                                 void *context) {
    return oc_reply(response, context);
}
static int reply_SslError(const OHAbility_WebviewEventAcknowledgement *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_Webview_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "seal-engine-schemes")) {
        if (!oc_named(request_type, response_type, "ohos.webview.EngineLifecycleEvent",
                      "ohos.webview.EngineLifecycleResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewEngineLifecycleEvent request = {0};
        int status = oc_decode(env, &oc_WebviewEngineLifecycleEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_WebviewEngineLifecycleResponse,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        OHAbility_WebviewEngineLifecycleResponse *native_response = NULL;
        status = oc_webview_engine(event, &request, &native_response);
        if (status) {
            oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
            return status;
        }
        bool dispatch = true;
        if (dispatch && handlers.on_seal_engine_schemes)
            handlers.on_seal_engine_schemes(&request, reply_SealEngineSchemes, &reply,
                                            handler_data);
        else {
            OHAbility_WebviewEngineLifecycleResponse response = {0};
            response.accepted = true;
            oc_reply(native_response, &reply);
            (void)response;
        }
        OHAbility_WebviewEngineLifecycleResponse_Destroy(native_response);
        oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "before-engine-init")) {
        if (!oc_named(request_type, response_type, "ohos.webview.EngineLifecycleEvent",
                      "ohos.webview.EngineLifecycleResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewEngineLifecycleEvent request = {0};
        int status = oc_decode(env, &oc_WebviewEngineLifecycleEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_WebviewEngineLifecycleResponse,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        OHAbility_WebviewEngineLifecycleResponse *native_response = NULL;
        status = oc_webview_engine(event, &request, &native_response);
        if (status) {
            oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
            return status;
        }
        bool dispatch = true;
        if (dispatch && handlers.on_before_engine_init)
            handlers.on_before_engine_init(&request, reply_BeforeEngineInit, &reply, handler_data);
        else {
            OHAbility_WebviewEngineLifecycleResponse response = {0};
            response.accepted = true;
            oc_reply(native_response, &reply);
            (void)response;
        }
        OHAbility_WebviewEngineLifecycleResponse_Destroy(native_response);
        oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "engine-initialized")) {
        if (!oc_named(request_type, response_type, "ohos.webview.EngineLifecycleEvent",
                      "ohos.webview.EngineLifecycleResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewEngineLifecycleEvent request = {0};
        int status = oc_decode(env, &oc_WebviewEngineLifecycleEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_WebviewEngineLifecycleResponse,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        OHAbility_WebviewEngineLifecycleResponse *native_response = NULL;
        status = oc_webview_engine(event, &request, &native_response);
        if (status) {
            oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
            return status;
        }
        bool dispatch = true;
        if (dispatch && handlers.on_engine_initialized)
            handlers.on_engine_initialized(&request, reply_EngineInitialized, &reply, handler_data);
        else {
            OHAbility_WebviewEngineLifecycleResponse response = {0};
            response.accepted = true;
            oc_reply(native_response, &reply);
            (void)response;
        }
        OHAbility_WebviewEngineLifecycleResponse_Destroy(native_response);
        oc_clear(&oc_WebviewEngineLifecycleEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "native-controller-attached")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NativeControllerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NativeWebviewControllerEvent request = {0};
        int status = oc_decode(env, &oc_NativeWebviewControllerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_native_controller_attached)
            handlers.on_native_controller_attached(&request, reply_NativeControllerAttached, &reply,
                                                   handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NativeWebviewControllerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "native-controller-removed")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NativeControllerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NativeWebviewControllerEvent request = {0};
        int status = oc_decode(env, &oc_NativeWebviewControllerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_native_controller_removed)
            handlers.on_native_controller_removed(&request, reply_NativeControllerRemoved, &reply,
                                                  handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NativeWebviewControllerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "native-event")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NativeEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NativeWebviewEvent request = {0};
        int status = oc_decode(env, &oc_NativeWebviewEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_native_event)
            handlers.on_native_event(&request, reply_NativeEvent, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NativeWebviewEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "native-key-event")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NativeKeyEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NativeWebviewKeyEvent request = {0};
        int status = oc_decode(env, &oc_NativeWebviewKeyEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_native_key_event)
            handlers.on_native_key_event(&request, reply_NativeKeyEvent, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NativeWebviewKeyEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "controller-attached")) {
        if (!oc_named(request_type, response_type, "ohos.webview.ControllerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewControllerEvent request = {0};
        int status = oc_decode(env, &oc_WebviewControllerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        status = oc_webview_controller(event, &request);
        if (status < 0) {
            oc_clear(&oc_WebviewControllerEvent, &request);
            return status;
        }
        bool dispatch = status == 0;
        if (dispatch && handlers.on_controller_attached)
            handlers.on_controller_attached(&request, reply_ControllerAttached, &reply,
                                            handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewControllerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "controller-removed")) {
        if (!oc_named(request_type, response_type, "ohos.webview.ControllerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewControllerEvent request = {0};
        int status = oc_decode(env, &oc_WebviewControllerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        status = oc_webview_controller(event, &request);
        if (status < 0) {
            oc_clear(&oc_WebviewControllerEvent, &request);
            return status;
        }
        bool dispatch = status == 0;
        if (dispatch && handlers.on_controller_removed)
            handlers.on_controller_removed(&request, reply_ControllerRemoved, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewControllerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "navigation-request")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NavigationRequest",
                      "ohos.webview.NavigationResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewNavigationRequest request = {0};
        int status = oc_decode(env, &oc_WebviewNavigationRequest, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewNavigationResponse, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_navigation_request)
            handlers.on_navigation_request(&request, reply_NavigationRequest, &reply, handler_data);
        else {
            OHAbility_WebviewNavigationResponse response = {0};
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewNavigationRequest, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "new-window-request")) {
        if (!oc_named(request_type, response_type, "ohos.webview.NewWindowRequest",
                      "ohos.webview.NewWindowResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewNewWindowRequest request = {0};
        int status = oc_decode(env, &oc_WebviewNewWindowRequest, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewNewWindowResponse, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_new_window_request)
            handlers.on_new_window_request(&request, reply_NewWindowRequest, &reply, handler_data);
        else {
            OHAbility_WebviewNewWindowResponse response = {0};
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewNewWindowRequest, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "drag-enter")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DragEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDragEvent request = {0};
        int status = oc_decode(env, &oc_WebviewDragEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_drag_enter)
            handlers.on_drag_enter(&request, reply_DragEnter, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDragEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "drag-over")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DragEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDragEvent request = {0};
        int status = oc_decode(env, &oc_WebviewDragEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_drag_over)
            handlers.on_drag_over(&request, reply_DragOver, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDragEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "drag-leave")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DragEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDragEvent request = {0};
        int status = oc_decode(env, &oc_WebviewDragEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_drag_leave)
            handlers.on_drag_leave(&request, reply_DragLeave, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDragEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "drag-drop")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DropEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDropEvent request = {0};
        int status = oc_decode(env, &oc_WebviewDropEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_drag_drop)
            handlers.on_drag_drop(&request, reply_DragDrop, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDropEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "pointer-down")) {
        if (!oc_named(request_type, response_type, "ohos.webview.PointerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewPointerEvent request = {0};
        int status = oc_decode(env, &oc_WebviewPointerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_pointer_down)
            handlers.on_pointer_down(&request, reply_PointerDown, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewPointerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "page-begin")) {
        if (!oc_named(request_type, response_type, "ohos.webview.PageEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewPageEvent request = {0};
        int status = oc_decode(env, &oc_WebviewPageEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_page_begin)
            handlers.on_page_begin(&request, reply_PageBegin, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewPageEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "page-end")) {
        if (!oc_named(request_type, response_type, "ohos.webview.PageEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewPageEvent request = {0};
        int status = oc_decode(env, &oc_WebviewPageEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_page_end)
            handlers.on_page_end(&request, reply_PageEnd, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewPageEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "load-error")) {
        if (!oc_named(request_type, response_type, "ohos.webview.LoadErrorEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewLoadErrorEvent request = {0};
        int status = oc_decode(env, &oc_WebviewLoadErrorEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_load_error)
            handlers.on_load_error(&request, reply_LoadError, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewLoadErrorEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "download-start")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DownloadStartRequest",
                      "ohos.webview.DownloadStartResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDownloadStartRequest request = {0};
        int status = oc_decode(env, &oc_WebviewDownloadStartRequest, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_WebviewDownloadStartResponse,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_download_start)
            handlers.on_download_start(&request, reply_DownloadStart, &reply, handler_data);
        else {
            OHAbility_WebviewDownloadStartResponse response = {0};
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDownloadStartRequest, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "download-end")) {
        if (!oc_named(request_type, response_type, "ohos.webview.DownloadEndEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewDownloadEndEvent request = {0};
        int status = oc_decode(env, &oc_WebviewDownloadEndEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_download_end)
            handlers.on_download_end(&request, reply_DownloadEnd, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewDownloadEndEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "title-change")) {
        if (!oc_named(request_type, response_type, "ohos.webview.TitleChangeEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewTitleChangeEvent request = {0};
        int status = oc_decode(env, &oc_WebviewTitleChangeEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_title_change)
            handlers.on_title_change(&request, reply_TitleChange, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewTitleChangeEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "print-state")) {
        if (!oc_named(request_type, response_type, "ohos.webview.PrintStateEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewPrintStateEvent request = {0};
        int status = oc_decode(env, &oc_WebviewPrintStateEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_print_state)
            handlers.on_print_state(&request, reply_PrintState, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewPrintStateEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "https-intercept")) {
        if (!oc_named(request_type, response_type, "ohos.webview.HttpsInterceptRequest",
                      "ohos.webview.HttpsInterceptResponse"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewHttpsInterceptRequest request = {0};
        int status = oc_decode(env, &oc_WebviewHttpsInterceptRequest, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_WebviewHttpsInterceptResponse,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_https_intercept)
            handlers.on_https_intercept(&request, reply_HttpsIntercept, &reply, handler_data);
        else {
            OHAbility_WebviewHttpsInterceptResponse response = {0};
            response.mime_type = "";
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewHttpsInterceptRequest, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "audio-state-changed")) {
        if (!oc_named(request_type, response_type, "ohos.webview.AudioStateEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewAudioStateEvent request = {0};
        int status = oc_decode(env, &oc_WebviewAudioStateEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_audio_state_changed)
            handlers.on_audio_state_changed(&request, reply_AudioStateChanged, &reply,
                                            handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewAudioStateEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "window-exit")) {
        if (!oc_named(request_type, response_type, "ohos.webview.ControllerEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewControllerEvent request = {0};
        int status = oc_decode(env, &oc_WebviewControllerEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_window_exit)
            handlers.on_window_exit(&request, reply_WindowExit, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewControllerEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "render-exited")) {
        if (!oc_named(request_type, response_type, "ohos.webview.RenderExitedEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewRenderExitedEvent request = {0};
        int status = oc_decode(env, &oc_WebviewRenderExitedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_render_exited)
            handlers.on_render_exited(&request, reply_RenderExited, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewRenderExitedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "permission-request")) {
        if (!oc_named(request_type, response_type, "ohos.webview.PermissionRequestEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewPermissionRequestEvent request = {0};
        int status = oc_decode(env, &oc_WebviewPermissionRequestEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_permission_request)
            handlers.on_permission_request(&request, reply_PermissionRequest, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewPermissionRequestEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "http-auth-request")) {
        if (!oc_named(request_type, response_type, "ohos.webview.HttpAuthRequestEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewHttpAuthRequestEvent request = {0};
        int status = oc_decode(env, &oc_WebviewHttpAuthRequestEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_http_auth_request)
            handlers.on_http_auth_request(&request, reply_HttpAuthRequest, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewHttpAuthRequestEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "ssl-error")) {
        if (!oc_named(request_type, response_type, "ohos.webview.SslErrorEvent",
                      "ohos.webview.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_WebviewSslErrorEvent request = {0};
        int status = oc_decode(env, &oc_WebviewSslErrorEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {
            .env = env, .type = &oc_WebviewEventAcknowledgement, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = oc_webview_is_current(request.id, request.native_tag);
        if (dispatch && handlers.on_ssl_error)
            handlers.on_ssl_error(&request, reply_SslError, &reply, handler_data);
        else {
            OHAbility_WebviewEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_WebviewSslErrorEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    return OH_ABILITY_ERROR_NOT_FOUND;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    oc_webview_lifecycle(event);
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Webview_RegisterPlugin(const OHAbility_Webview_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_UI,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.webview", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
