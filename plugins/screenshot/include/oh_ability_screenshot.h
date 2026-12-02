/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_SCREENSHOT_H
#define OH_ABILITY_SCREENSHOT_H
#include <oh_ability_webview.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Uses ohos.webview; register Webview once, no screenshot factory exists. */
int OHAbility_Screenshot_Capture(const char *id, const OHAbility_CallOptions *options,
                                 OHAbility_WebviewCaptureResponse_Completion completion,
                                 void *userdata);
int OHAbility_Screenshot_PickColor(const char *id, uint32_t x, uint32_t y,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_WebviewPickColorResponse_Completion completion,
                                   void *userdata);
#ifdef __cplusplus
}
#endif
#endif
