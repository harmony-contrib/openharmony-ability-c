/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_screenshot.h"
int OHAbility_Screenshot_Capture(const char *id, const OHAbility_CallOptions *options,
                                 OHAbility_WebviewCaptureResponse_Completion completion,
                                 void *userdata) {
    OHAbility_WebviewControllerRequest request = {.id = id};
    return OHAbility_Webview_CaptureWebview(&request, options, completion, userdata);
}
int OHAbility_Screenshot_PickColor(const char *id, uint32_t x, uint32_t y,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewPickColorResponse_Completion completion,
                                   void *userdata) {
    OHAbility_WebviewControllerRequest request = {
        .id = id, .has_x = true, .x = x, .has_y = true, .y = y};
    return OHAbility_Webview_PickColor(&request, options, completion, userdata);
}
