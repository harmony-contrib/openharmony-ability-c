/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "plugin_demo.h"
#include "plugin_registration.inc"
#include <hilog/log.h>
#include <oh_ability.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static pthread_mutex_t result_lock = PTHREAD_MUTEX_INITIALIZER;
static char results[16384];
static void record(const char *name, int status, const char *format, ...) {
    char detail[512], line[768];
    va_list args;
    va_start(args, format);
    vsnprintf(detail, sizeof(detail), format, args);
    va_end(args);
    snprintf(line, sizeof(line), "%s: %s %s\n", name, status == 0 ? "PASS" : "ERROR", detail);
    OH_LOG_Print(LOG_APP, LOG_INFO, 0xD002701, "CPlugins", "%{public}s", line);
    pthread_mutex_lock(&result_lock);
    size_t used = strlen(results);
    if (used + strlen(line) < sizeof(results))
        memcpy(results + used, line, strlen(line) + 1);
    pthread_mutex_unlock(&result_lock);
}
#ifdef OH_EXAMPLE_MENU
static void menu_clicked(const OHAbility_MenuClickEvent *request,
                         OHAbility_Menu_MenuClickReply reply, void *context, void *data) {
    (void)data;
    record("menu.click", 0, "%s", request->menu_id);
    bool accepted = true;
    reply(&accepted, context);
}
static void menu_opened(const OHAbility_MenuOpenEvent *request, OHAbility_Menu_MenuOpenReply reply,
                        void *context, void *data) {
    (void)data;
    record("menu.open", 0, "%s", request->window_id);
    bool accepted = true;
    reply(&accepted, context);
}
#endif
#define SEND(name, call)                                                                           \
    do {                                                                                           \
        int code = (call);                                                                         \
        if (code)                                                                                  \
            record(name, code, "queue error %d", code);                                            \
    } while (0)
#define DONE(name, Type, fmt, ...)                                                                 \
    static void name(int status, const OHAbility_##Type *response, const char *error,              \
                     void *data) {                                                                 \
        const char *label = data;                                                                  \
        if (status) {                                                                              \
            record(label, status, "%s", error ? error : "cancelled");                              \
            return;                                                                                \
        }                                                                                          \
        record(label, 0, fmt, __VA_ARGS__);                                                        \
    }
#ifdef OH_EXAMPLE_SYSTEM_STATE
DONE(thermal, GetThermalLevelResponse, "level=%d", response->level)
DONE(displays, GetDisplaysResponse, "count=%zu", response->displays.length)
DONE(area, GetAvailableAreaResponse, "%d x %d", response->area.width, response->area.height)
DONE(bundle_dir, GetBundleCodeDirResponse, "%s", response->path)
#endif
#ifdef OH_EXAMPLE_ACCESSIBILITY
DONE(font_scale, AccessibilityGetFontScaleResponse, "fontScale=%.2f", response->font_scale)
DONE(access_open, AccessibilityIsOpenResponse, "enabled=%d", response->enabled)
DONE(touch_explore, AccessibilityIsTouchExploreResponse, "enabled=%d", response->enabled)
#endif
#ifdef OH_EXAMPLE_AUTOSTART
DONE(autostart, AutostartIsEnabledResponse, "enabled=%d", response->enabled)
#endif
#ifdef OH_EXAMPLE_DEEP_LINK
DONE(uri, DeepLinkGetUriResponse, "hasUri=%d", response->has_uri)
#endif
#ifdef OH_EXAMPLE_URL
DONE(scheme, UrlSchemeResponse, "declared=%d", response->declared)
#endif
#ifdef OH_EXAMPLE_WINDOW
DONE(window_id, RealWindowIdResponse, "id=%lld", (long long)response->window_id)
DONE(window_stack, WindowStackResponse, "count=%zu", response->window_ids.length)
#endif
#ifdef OH_EXAMPLE_MENU
static void menu_ack(int status, const OHAbility_MenuAcknowledgement *r, const char *error,
                     void *data) {
    record(data, status ? status : (r->accepted ? 0 : -5), "%s",
           status ? (error ? error : "cancelled") : "named menu items");
}
#endif
#ifdef OH_EXAMPLE_RESOURCE
typedef struct RawDir RawDir;
RawDir *OH_ResourceManager_OpenRawDir(const NativeResourceManager *, const char *);
int OH_ResourceManager_GetRawFileCount(RawDir *);
void OH_ResourceManager_CloseRawDir(RawDir *);
static void raw_dir(NativeResourceManager *manager, void *data) {
    (void)data;
    RawDir *dir = OH_ResourceManager_OpenRawDir(manager, "");
    if (dir) {
        record("resource", 0, "raw entries=%d", OH_ResourceManager_GetRawFileCount(dir));
        OH_ResourceManager_CloseRawDir(dir);
    } else
        record("resource", -5, "raw directory unavailable");
}
#endif
#ifdef OH_EXAMPLE_WEBVIEW
static void protocol_start(const char *id, ArkWeb_ResourceRequest *request,
                           const ArkWeb_ResourceHandler *handler, bool *intercept, void *data) {
    (void)id;
    (void)request;
    (void)data;
    static const char html[] =
        "<!doctype html><html><head><title>C Plugins</title></head><body "
        "style='background:#eef7ef;font:24px sans-serif'><h1>Official Native C++ template</h1><p>C "
        "WebView custom protocol + native JS proxy</p><button onclick='native.ping(42)'>Call C "
        "proxy</button></body></html>";
    ArkWeb_Response *response = NULL;
    OH_ArkWeb_CreateResponse(&response);
    if (!response) {
        *intercept = false;
        return;
    }
    OH_ArkWebResponse_SetStatus(response, 200);
    OH_ArkWebResponse_SetMimeType(response, "text/html");
    OH_ArkWebResponse_SetCharset(response, "utf-8");
    OH_ArkWebResourceHandler_DidReceiveResponse(handler, response);
    OH_ArkWeb_DestroyResponse(response);
    OH_ArkWebResourceHandler_DidReceiveData(handler, (const uint8_t *)html, sizeof(html) - 1);
    OH_ArkWebResourceHandler_DidFinish(handler);
    *intercept = true;
    record("webview.native-protocol", 0, "served native HTML");
}
static void ping(const char *tag, const ArkWeb_JavaScriptBridgeData *args, size_t count,
                 void *data) {
    (void)tag;
    (void)args;
    (void)data;
    record("webview.native-proxy", 0, "arguments=%zu", count);
}
static int register_web_services(void) {
    int status = OHAbility_Webview_DeclareScheme(
        "abilityc", ARKWEB_SCHEME_OPTION_STANDARD | ARKWEB_SCHEME_OPTION_CORS_ENABLED |
                        ARKWEB_SCHEME_OPTION_FETCH_ENABLED);
    if (status)
        return status;
    const OHAbility_WebviewProtocol protocol = {.on_start = protocol_start};
    status = OHAbility_Webview_BindProtocol("plugins", "abilityc", &protocol);
    if (status)
        return status;
    const ArkWeb_ProxyMethod method = {.methodName = "ping", .callback = ping};
    const ArkWeb_ProxyObject proxy = {.objName = "native", .methodList = &method, .size = 1};
    return OHAbility_Webview_BindJavascriptProxy("plugins", &proxy, false);
}
DONE(created, WebviewCreateResponse, "id=%s", response->id)
DONE(script_result, WebviewScriptResponse, "%s",
     response->has_result ? response->result : "undefined")
#ifdef OH_EXAMPLE_SCREENSHOT
static void captured(int status, const OHAbility_WebviewCaptureResponse *r, const char *error,
                     void *data) {
    record(data, status, "%s", status ? (error ? error : "cancelled") : "PNG captured");
    if (!status)
        record("screenshot.dimensions", r->width && r->height ? 0 : -5, "%u x %u, PNG chars=%zu",
               r->width, r->height, strlen(r->png_base64));
}
#endif
#endif
static napi_value run_checks(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    pthread_mutex_lock(&result_lock);
    results[0] = 0;
    pthread_mutex_unlock(&result_lock);
#ifdef OH_EXAMPLE_RESOURCE
    OHAbility_ResourceManager *manager = OHAbility_Resource_Acquire();
    if (manager) {
        OHAbility_Resource_Visit(manager, raw_dir, NULL);
        OHAbility_Resource_Release(manager);
    } else
        record("resource", -2, "not ready");
#endif
#ifdef OH_EXAMPLE_CONTINUATION
    OHAbility_Continuation_SetData("native template continuation snapshot");
    char *snapshot = OHAbility_Continuation_CopySnapshot();
    record("continuation", snapshot && *snapshot ? 0 : -5, "restore=%d, snapshot copied",
           OHAbility_Continuation_IsRestore());
    free(snapshot);
#endif
#ifdef OH_EXAMPLE_SYSTEM_STATE
    OHAbility_GetThermalLevelRequest t = {0};
    SEND("thermal", OHAbility_SystemState_GetThermalLevel(&t, NULL, thermal, "thermal"));
    OHAbility_GetDisplaysRequest d = {0};
    SEND("displays", OHAbility_SystemState_GetDisplays(&d, NULL, displays, "displays"));
    OHAbility_GetAvailableAreaRequest a = {0};
    SEND("available-area",
         OHAbility_SystemState_GetAvailableArea(&a, NULL, area, "available-area"));
    OHAbility_GetBundleCodeDirRequest b = {0};
    SEND("bundle-dir", OHAbility_SystemState_GetBundleCodeDir(&b, NULL, bundle_dir, "bundle-dir"));
#endif
#ifdef OH_EXAMPLE_ACCESSIBILITY
    OHAbility_AccessibilityGetFontScaleRequest f = {0};
    SEND("font-scale", OHAbility_Accessibility_GetFontScale(&f, NULL, font_scale, "font-scale"));
    OHAbility_AccessibilityIsOpenRequest o = {0};
    SEND("accessibility",
         OHAbility_Accessibility_IsOpenAccessibility(&o, NULL, access_open, "accessibility"));
    OHAbility_AccessibilityIsTouchExploreRequest e = {0};
    SEND("touch-explore",
         OHAbility_Accessibility_IsTouchExploreEnabled(&e, NULL, touch_explore, "touch-explore"));
#endif
#ifdef OH_EXAMPLE_AUTOSTART
    OHAbility_AutostartIsEnabledRequest au = {0};
    SEND("autostart", OHAbility_Autostart_IsEnabled(&au, NULL, autostart, "autostart"));
#endif
#ifdef OH_EXAMPLE_DEEP_LINK
    OHAbility_DeepLinkGetUriRequest u = {0};
    SEND("initial-uri", OHAbility_DeepLink_GetInitialUri(&u, NULL, uri, "initial-uri"));
    SEND("latest-uri", OHAbility_DeepLink_GetLatestUri(&u, NULL, uri, "latest-uri"));
#endif
#ifdef OH_EXAMPLE_URL
    OHAbility_UrlSchemeRequest s = {.scheme = "https"};
    SEND("uri-scheme", OHAbility_Url_CheckScheme(&s, NULL, scheme, "uri-scheme"));
#endif
#ifdef OH_EXAMPLE_WINDOW
    OHAbility_WindowIdRequest w = {.window_id = 0};
    SEND("window-id", OHAbility_Window_GetRealWindowId(&w, NULL, window_id, "window-id"));
    OHAbility_WindowStackRequest ws = {0};
    SEND("window-stack", OHAbility_Window_GetWindowStack(&ws, NULL, window_stack, "window-stack"));
#endif
#ifdef OH_EXAMPLE_APP_CONTROL
    OHAbility_SetColorModeRequest c = {.color_mode = -1};
    OHAbility_SetColorModeResponse cr = {0};
    int status = OHAbility_AppControl_SetColorMode(env, &c, &cr);
    record("app-control.color-mode", status ? status : (cr.accepted ? 0 : -5), "system color mode");
    OHAbility_SetColorModeResponse_Clear(&cr);
#endif
#ifdef OH_EXAMPLE_MENU
    const OHAbility_MenuItemData child = {
        .id = "hello", .item_type = "item", .has_text = true, .text = "Hello C"};
    const OHAbility_MenuItemData menus[] = {{.id = "file",
                                             .item_type = "submenu",
                                             .has_text = true,
                                             .text = "File",
                                             .has_submenu_items = true,
                                             .submenu_items = {&child, 1}},
                                            {.id = "edit",
                                             .item_type = "submenu",
                                             .has_text = true,
                                             .text = "Edit",
                                             .has_submenu_items = true,
                                             .submenu_items = {&child, 1}}};
    OHAbility_MenuSetMenubarItemsRequest m = {.items = {menus, 2}, .window_id = "main"};
    SEND("menu", OHAbility_Menu_SetMenubarItems(&m, NULL, menu_ack, "menu"));
#endif
#ifdef OH_EXAMPLE_WEBVIEW
    OHAbility_WebviewCreateRequest web = {
        .id = "plugins",
        .has_url = true,
        .url = "abilityc://index",
        .has_javascript_enabled = true,
        .javascript_enabled = true,
        .style = {.has_width = true,
                  .width = {.kind = OH_ABILITY_LENGTH_STRING, .text = "100%"},
                  .has_height = true,
                  .height = {.kind = OH_ABILITY_LENGTH_STRING, .text = "100%"}}};
    SEND("webview", OHAbility_Webview_Create(&web, NULL, created, "webview"));
#endif
    return NULL;
}
static napi_value check_webview(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
#ifdef OH_EXAMPLE_WEBVIEW
    OHAbility_WebviewScriptRequest script = {.id = "plugins",
                                             .script = "native.ping(42); document.title"};
    SEND("webview.script",
         OHAbility_Webview_EvaluateScript(&script, NULL, script_result, "webview.script"));
#ifdef OH_EXAMPLE_SCREENSHOT
    SEND("screenshot", OHAbility_Screenshot_Capture("plugins", NULL, captured, "screenshot"));
#endif
#endif
    return NULL;
}
static napi_value read_results(napi_env env, napi_callback_info info) {
    (void)info;
    char copy[sizeof(results)];
    pthread_mutex_lock(&result_lock);
    memcpy(copy, results, sizeof(copy));
    pthread_mutex_unlock(&result_lock);
    napi_value value;
    napi_create_string_utf8(env, copy, NAPI_AUTO_LENGTH, &value);
    return value;
}
static void app_event(void *state, const OHAbility_Event *event) {
    (void)state;
    if (event->kind == OH_ABILITY_EVENT_WINDOW_FOCUS_CHANGE)
        record("window.focus", 0, "%d", event->data.window_focus.focused);
}
static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = NULL;
    return 0;
}
napi_value AbilityPluginDemo_Register(napi_env env, napi_value exports) {
    if (OHAbility_RegisterModule(env, exports))
        return NULL;
#ifdef OH_EXAMPLE_WEBVIEW
    if (register_web_services()) {
        napi_throw_error(env, NULL, "Cannot declare native WebView services");
        return NULL;
    }
#endif
    if (register_plugins()) {
        napi_throw_error(env, NULL, "Cannot register C plugins");
        return NULL;
    }
    const OHAbility_AppCallbacks callbacks = {.init = app_init, .event = app_event};
    OHAbility_StartApp(&callbacks);
    const napi_property_descriptor props[] = {
        {"runChecks", NULL, run_checks, NULL, NULL, NULL, napi_default, NULL},
        {"checkWebview", NULL, check_webview, NULL, NULL, NULL, napi_default, NULL},
        {"readResults", NULL, read_results, NULL, NULL, NULL, napi_default, NULL}};
    napi_define_properties(env, exports, sizeof(props) / sizeof(*props), props);
    return exports;
}
