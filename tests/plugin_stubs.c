/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Platform doubles only: transport, contracts, resource ownership and controller state are real. */
#include <assert.h>
#include <oh_ability_resource.h>
#include <oh_ability_webview.h>
#include <stdlib.h>
#include <string.h>
struct NativeResourceManager {
    int marker;
};
static int created, released, scheme_registers, protocol_installs, proxy_installs;
NativeResourceManager *OH_ResourceManager_InitNativeResourceManager(napi_env env,
                                                                    napi_value value) {
    (void)env;
    (void)value;
    NativeResourceManager *m = malloc(sizeof(*m));
    assert(m);
    m->marker = 42;
    created++;
    return m;
}
void OH_ResourceManager_ReleaseNativeResourceManager(NativeResourceManager *m) {
    assert(m->marker == 42);
    released++;
    free(m);
}
static OHAbility_ResourceManager *held;
static void visit(NativeResourceManager *m, void *data) {
    assert(data == (void *)42 && m->marker == 42);
}
static napi_value resource_hold(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    assert(!held);
    held = OHAbility_Resource_Acquire();
    assert(held);
    assert(!OHAbility_Resource_Visit(held, visit, (void *)42));
    return NULL;
}
static napi_value resource_release(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    assert(held);
    assert(!OHAbility_Resource_Visit(held, visit, (void *)42));
    OHAbility_Resource_Release(held);
    held = NULL;
    return NULL;
}
static napi_value native_counts(napi_env env, napi_callback_info info) {
    (void)info;
    int counts[] = {created, released, scheme_registers, protocol_installs, proxy_installs};
    napi_value result;
    napi_create_array_with_length(env, 5, &result);
    for (size_t i = 0; i < 5; ++i) {
        napi_value v;
        napi_create_int32(env, counts[i], &v);
        napi_set_element(env, result, i, v);
    }
    return result;
}
struct ArkWeb_SchemeHandler_ {
    void *data;
    ArkWeb_OnRequestStart start;
    ArkWeb_OnRequestStop stop;
};
int32_t OH_ArkWeb_RegisterCustomSchemes(const char *scheme, int32_t options) {
    assert(!strcmp(scheme, "testapp") && options == 1);
    scheme_registers++;
    return 0;
}
void OH_ArkWeb_CreateSchemeHandler(ArkWeb_SchemeHandler **out) {
    *out = calloc(1, sizeof(**out));
    assert(*out);
}
int32_t OH_ArkWebSchemeHandler_SetUserData(ArkWeb_SchemeHandler *h, void *data) {
    h->data = data;
    return 0;
}
void *OH_ArkWebSchemeHandler_GetUserData(const ArkWeb_SchemeHandler *h) { return h->data; }
int32_t OH_ArkWebSchemeHandler_SetOnRequestStart(ArkWeb_SchemeHandler *h,
                                                 ArkWeb_OnRequestStart fn) {
    h->start = fn;
    return 0;
}
int32_t OH_ArkWebSchemeHandler_SetOnRequestStop(ArkWeb_SchemeHandler *h, ArkWeb_OnRequestStop fn) {
    h->stop = fn;
    return 0;
}
bool OH_ArkWeb_SetSchemeHandler(const char *scheme, const char *tag, ArkWeb_SchemeHandler *h) {
    assert(!strcmp(scheme, "testapp") && *tag && h);
    protocol_installs++;
    return true;
}
int32_t OH_ArkWebResourceRequest_Destroy(const ArkWeb_ResourceRequest *request) {
    (void)request;
    return 0;
}
static void proxy_register(const char *tag, const ArkWeb_ProxyObject *proxy) {
    assert(*tag && !strcmp(proxy->objName, "native") && proxy->size == 1 &&
           !strcmp(proxy->methodList[0].methodName, "send"));
    proxy_installs++;
}
static ArkWeb_ControllerAPI api = {.size = sizeof(api),
                                   .registerJavaScriptProxy = proxy_register,
                                   .registerAsyncJavaScriptProxy = proxy_register};
ArkWeb_AnyNativeAPI *OH_ArkWeb_GetNativeAPI(ArkWeb_NativeAPIVariantKind kind) {
    assert(kind == ARKWEB_NATIVE_CONTROLLER);
    return (ArkWeb_AnyNativeAPI *)&api;
}
static void protocol_start(const char *id, ArkWeb_ResourceRequest *r,
                           const ArkWeb_ResourceHandler *h, bool *intercept, void *data) {
    (void)r;
    (void)h;
    assert(!strcmp(id, "view") && data == (void *)42);
    *intercept = true;
}
static void proxy_callback(const char *tag, const ArkWeb_JavaScriptBridgeData *args, size_t count,
                           void *data) {
    (void)tag;
    (void)args;
    (void)count;
    assert(data == (void *)42);
}
static napi_value declare(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    assert(OHAbility_Webview_DeclareScheme("https", 1) == -1);
    assert(OHAbility_Webview_DeclareScheme("Upper", 1) == -1);
    assert(OHAbility_Webview_DeclareScheme("testapp", 1) == 0);
    assert(OHAbility_Webview_DeclareScheme("testapp", 1) == 0);
    assert(OHAbility_Webview_DeclareScheme("testapp", 2) == -3);
    OHAbility_WebviewProtocol protocol = {.on_start = protocol_start, .userdata = (void *)42};
    assert(OHAbility_Webview_BindProtocol("view", "testapp", &protocol) == 0);
    char object_name[] = "native", method_name[] = "send";
    ArkWeb_ProxyMethod method = {
        .methodName = method_name, .callback = proxy_callback, .userData = (void *)42};
    ArkWeb_ProxyObject object = {.objName = object_name, .methodList = &method, .size = 1};
    assert(OHAbility_Webview_BindJavascriptProxy("view", &object, false) == 0);
    memset(object_name, 'X', 6);
    memset(method_name, 'X', 4);
    return NULL;
}
static napi_value native_tag(napi_env env, napi_callback_info info) {
    (void)info;
    char *tag = OHAbility_Webview_CopyNativeTag("view");
    napi_value result;
    if (tag)
        napi_create_string_utf8(env, tag, NAPI_AUTO_LENGTH, &result);
    else
        napi_get_null(env, &result);
    free(tag);
    return result;
}
static napi_value late_scheme(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    napi_create_int32(env, OHAbility_Webview_DeclareScheme("late", 1), &result);
    return result;
}
static napi_value launch_state(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value out, v;
    napi_create_array_with_length(env, 4, &out);
    char *values[] = {OHAbility_TakeInitialWantUri(), OHAbility_TakeWantParameters(),
                      OHAbility_TakeContinuationData()};
    for (size_t i = 0; i < 3; ++i) {
        napi_create_string_utf8(env, values[i], NAPI_AUTO_LENGTH, &v);
        free(values[i]);
        napi_set_element(env, out, i, v);
    }
    napi_get_boolean(env, OHAbility_IsContinuationRestore(), &v);
    napi_set_element(env, out, 3, v);
    return out;
}
void plugin_native_test_exports(napi_env env, napi_value exports) {
    assert(OHAbility_SetContinueSnapshot("snapshot") == 0);
    const napi_property_descriptor props[] = {
        {"resourceHold", NULL, resource_hold, NULL, NULL, NULL, napi_default, NULL},
        {"resourceRelease", NULL, resource_release, NULL, NULL, NULL, napi_default, NULL},
        {"nativeCounts", NULL, native_counts, NULL, NULL, NULL, napi_default, NULL},
        {"declare", NULL, declare, NULL, NULL, NULL, napi_default, NULL},
        {"nativeTag", NULL, native_tag, NULL, NULL, NULL, napi_default, NULL},
        {"lateScheme", NULL, late_scheme, NULL, NULL, NULL, napi_default, NULL},
        {"launchState", NULL, launch_state, NULL, NULL, NULL, napi_default, NULL}};
    assert(napi_define_properties(env, exports, sizeof(props) / sizeof(*props), props) == napi_ok);
}
