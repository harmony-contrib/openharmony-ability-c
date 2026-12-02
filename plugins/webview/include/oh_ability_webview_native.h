/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_WEBVIEW_NATIVE_H
#define OH_ABILITY_WEBVIEW_NATIVE_H
#include <oh_ability.h>
#include <web/arkweb_interface.h>
#include <web/arkweb_scheme_handler.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Declarations copy all names/method tables, persist across controller recreation,
 * and have module lifetime. Callback userdata must outlive the module.
 * No ArkTS objects or N-API values are retained. Declare schemes before engine initialization. */
int OHAbility_Webview_DeclareScheme(const char *scheme, uint32_t options);
/* Bind before create; native ArkWeb callbacks run on its IO thread. request/handler
 * are SDK-owned and valid until on_stop; the framework destroys request afterwards.
 * Use the official ResourceRequest/HttpBodyStream/ResourceHandler APIs to read bodies
 * and send headers/data asynchronously. Do not destroy request yourself. */
typedef struct OHAbility_WebviewProtocol {
    void (*on_start)(const char *id, ArkWeb_ResourceRequest *request,
                     const ArkWeb_ResourceHandler *handler, bool *intercept, void *userdata);
    void (*on_stop)(const char *id, const ArkWeb_ResourceRequest *request, void *userdata);
    void *userdata;
} OHAbility_WebviewProtocol;
int OHAbility_Webview_BindProtocol(const char *id, const char *scheme,
                                   const OHAbility_WebviewProtocol *protocol);
/* Native callbacks receive byte buffers, not N-API values. Method table and names
 * are copied; userdata remains borrowed. Declarations install automatically on
 * controller attachment. Use InstallNativeServices for additions after attachment.
 * Synchronous proxy callbacks must not wait for main. */
int OHAbility_Webview_BindJavascriptProxy(const char *id, const ArkWeb_ProxyObject *proxy,
                                          bool asynchronous);
typedef void (*OHAbility_WebviewNativeCompletion)(int status, void *userdata);
/* Any thread. Install all declarations on main and refresh; errors are reported to
 * completion. After OK completion runs once, including cancellation; on immediate
 * error no callback runs. Declaration callbacks/userdata retain module lifetime. */
int OHAbility_Webview_InstallNativeServices(const char *id,
                                            OHAbility_WebviewNativeCompletion completion,
                                            void *userdata);
/* malloc-owned copy; free(). NULL means no current controller. Safe on any thread. */
char *OHAbility_Webview_CopyNativeTag(const char *id);
/* Optional API20 symbol lookup; returns NOT_READY on older ROMs. */
int OHAbility_Webview_GetEngineVersion(int32_t *out);
#ifdef __cplusplus
}
#endif
#endif
