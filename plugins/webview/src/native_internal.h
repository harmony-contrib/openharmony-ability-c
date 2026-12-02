/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_WEBVIEW_NATIVE_INTERNAL_H
#define OH_WEBVIEW_NATIVE_INTERNAL_H
#include <oh_ability_webview.h>
int oc_webview_engine(const char *event, const OHAbility_WebviewEngineLifecycleEvent *request,
                      OHAbility_WebviewEngineLifecycleResponse **response);
int oc_webview_controller(const char *event, const OHAbility_WebviewControllerEvent *request);
void oc_webview_lifecycle(const OHAbility_LifecycleEvent *event);
bool oc_webview_is_current(const char *id, const char *tag);
#endif
