/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * Demo export table. The demo.* exports (login / raw / main-thread) live here because they are
 * demo-specific ArkTS plugins of the entry module; the official ohos.* plugin exports come from
 * the per-plugin directories under src/plugins/ (each gated by its own OH_ABILITY_PLUGIN_* macro,
 * with explicit-error stubs when disabled).
 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <hilog/log.h>

#include "demo_common.h"
#include "plugin_app_control.h"
#include "plugin_files.h"
#include "plugin_permission.h"
#include "plugin_resource.h"
#include "plugin_url.h"
#include "plugin_webview.h"
#include "plugin_window.h"

#define DEMO_TAG "ohosCDemo"
#define DEMO_LOG(level, fmt, ...)                                                                  \
    OH_LOG_Print(LOG_APP, (level), 0xD002701, DEMO_TAG, fmt, ##__VA_ARGS__)

/* ------------------------------------------------------------------ */
/* Responder helper                                                    */
/* ------------------------------------------------------------------ */

/* Resolves the export promise with a plain string value. */
static void demo_responder_string(napi_env env, int status, napi_value value, const char *error,
                                  void *data) {
    DemoDeferred *ctx = (DemoDeferred *)data;
    if (status != OH_ABILITY_ERROR_OK || value == NULL) {
        demo_deferred_reject(ctx, env, error != NULL ? error : "bridge call failed");
        free(ctx);
        return;
    }
    demo_deferred_resolve(ctx, env, value);
    free(ctx);
}

/* ------------------------------------------------------------------ */
/* Request builders (run on the ArkTS main thread inside call-js)     */
/* ------------------------------------------------------------------ */

static int demo_build_string(napi_env env, napi_value *out, void *data) {
    return napi_create_string_utf8(env, (const char *)data, NAPI_AUTO_LENGTH, out) == napi_ok
               ? OH_ABILITY_ERROR_OK
               : OH_ABILITY_ERROR_BRIDGE;
}

static int demo_build_bytes(napi_env env, napi_value *out, void *data) {
    (void)data;
    const uint8_t bytes[4] = {1, 2, 3, 4};
    napi_value buffer;
    void *data_ptr = NULL;
    if (napi_create_arraybuffer(env, sizeof(bytes), &data_ptr, &buffer) != napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    memcpy(data_ptr, bytes, sizeof(bytes));
    napi_value typed;
    if (napi_create_typedarray(env, napi_uint8_array, sizeof(bytes), buffer, 0, &typed) !=
        napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    *out = typed;
    return OH_ABILITY_ERROR_OK;
}

static int demo_build_profile(napi_env env, napi_value *out, void *data) {
    (void)data;
    napi_value profile;
    if (napi_create_object(env, &profile) != napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    demo_object_string(env, profile, "userId", "demo-user-1001");
    demo_object_int32(env, profile, "visitCount", 41);
    *out = profile;
    return OH_ABILITY_ERROR_OK;
}

static int demo_build_login_request(napi_env env, napi_value *out, void *data) {
    (void)data;
    static const char *const scopes[] = {"profile", "email"};
    napi_value request;
    if (napi_create_object(env, &request) != napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    demo_object_string(env, request, "provider", "demo");
    napi_value array;
    if (demo_build_string_array(env, &array, scopes, 2) != OH_ABILITY_ERROR_OK) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    napi_set_named_property(env, request, "scopes", array);
    *out = request;
    return OH_ABILITY_ERROR_OK;
}

/* C copy of the authorize response, used to build the publish request. It is a single
 * allocation: the framework owns builder_data and releases it with plain free(). */
typedef struct DemoLoginData {
    char user_id[128];
    char display_name[128];
    char access_token[128];
    int64_t expires_at_ms;
} DemoLoginData;

/* Rebuilds a demo.login.LoginResponse object from the authorize response; used as the publish
 * request. */
static int demo_build_publish_request(napi_env env, napi_value *out, void *data) {
    DemoLoginData *login = (DemoLoginData *)data;
    napi_value request;
    if (napi_create_object(env, &request) != napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    demo_object_string(env, request, "userId", login->user_id);
    demo_object_string(env, request, "displayName", login->display_name);
    demo_object_string(env, request, "accessToken", login->access_token);
    napi_value expires;
    napi_create_int64(env, login->expires_at_ms, &expires);
    napi_set_named_property(env, request, "expiresAtMs", expires);
    *out = request;
    return OH_ABILITY_ERROR_OK;
}

static void demo_login_data_fill(DemoLoginData *login, napi_env env, napi_value response) {
    memset(login, 0, sizeof(*login));
    char *user_id = demo_object_get_string(env, response, "userId");
    char *display_name = demo_object_get_string(env, response, "displayName");
    char *access_token = demo_object_get_string(env, response, "accessToken");
    if (user_id != NULL) {
        snprintf(login->user_id, sizeof(login->user_id), "%s", user_id);
    }
    if (display_name != NULL) {
        snprintf(login->display_name, sizeof(login->display_name), "%s", display_name);
    }
    if (access_token != NULL) {
        snprintf(login->access_token, sizeof(login->access_token), "%s", access_token);
    }
    napi_value expires;
    if (napi_get_named_property(env, response, "expiresAtMs", &expires) == napi_ok) {
        napi_get_value_int64(env, expires, &login->expires_at_ms);
    }
    free(user_id);
    free(display_name);
    free(access_token);
}

static int demo_build_inspect_request(napi_env env, napi_value *out, void *data) {
    (void)data;
    napi_value request;
    if (napi_create_object(env, &request) != napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    demo_object_bool(env, request, "requested", true);
    *out = request;
    return OH_ABILITY_ERROR_OK;
}

/* ------------------------------------------------------------------ */
/* Response formatting (parity with the Rust demo)                    */
/* ------------------------------------------------------------------ */

static napi_value demo_format_inspect(napi_env env, napi_value response, const char *prefix) {
    char *module = demo_object_get_string(env, response, "module");
    char *session = demo_object_get_string(env, response, "sessionId");
    napi_value ready_value;
    napi_get_named_property(env, response, "uiContextReady", &ready_value);
    bool ready = false;
    napi_get_value_bool(env, ready_value, &ready);
    char *execution = demo_object_get_string(env, response, "execution");

    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%smodule=%s, session=%s, uiContextReady=%s, execution=%s",
             prefix, module != NULL ? module : "", session != NULL ? session : "",
             ready ? "true" : "false", execution != NULL ? execution : "");
    free(module);
    free(session);
    free(execution);

    napi_value result;
    napi_create_string_utf8(env, buffer, NAPI_AUTO_LENGTH, &result);
    return result;
}

/* ------------------------------------------------------------------ */
/* demo.raw exports                                                    */
/* ------------------------------------------------------------------ */

/* demoPluginString(): Promise<string> — std.string echo through demo.raw. */
static napi_value demo_plugin_string(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value promise;
    DemoDeferred *ctx = demo_deferred_new(env, &promise);
    if (ctx == NULL) {
        return NULL;
    }
    int rc = OHAbility_CallAsync(&(OHAbility_BridgeCall){
        .method = {"demo.raw", "echo-string", "std.string", "std.string"},
        .builder = demo_build_string,
        .builder_data = (void *)"hello from C",
        .destroy_builder_data = NULL,
        .responder = demo_responder_string,
        .responder_data = ctx,
        .timeout_ms = 0,
    });
    if (rc != OH_ABILITY_ERROR_OK) {
        demo_deferred_reject(ctx, env, "bridge not ready");
        free(ctx);
    }
    return promise;
}

/* demoPluginBytes(): Promise<number[]> — Uint8Array through demo.raw. */
static napi_value demo_plugin_bytes(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value promise;
    DemoDeferred *ctx = demo_deferred_new(env, &promise);
    if (ctx == NULL) {
        return NULL;
    }
    int rc = OHAbility_CallAsync(&(OHAbility_BridgeCall){
        .method = {"demo.raw", "reverse-bytes", "std.bytes", "std.bytes"},
        .builder = demo_build_bytes,
        .builder_data = NULL,
        .destroy_builder_data = NULL,
        .responder = demo_responder_string,
        .responder_data = ctx,
        .timeout_ms = 0,
    });
    if (rc != OH_ABILITY_ERROR_OK) {
        demo_deferred_reject(ctx, env, "bridge not ready");
        free(ctx);
    }
    return promise;
}

/* demoPluginProfile(): Promise<DemoProfile> — typed object round-trip. */
static napi_value demo_plugin_profile(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value promise;
    DemoDeferred *ctx = demo_deferred_new(env, &promise);
    if (ctx == NULL) {
        return NULL;
    }
    int rc = OHAbility_CallAsync(&(OHAbility_BridgeCall){
        .method = {"demo.raw", "bump-profile", "demo.Profile", "demo.Profile"},
        .builder = demo_build_profile,
        .builder_data = NULL,
        .destroy_builder_data = NULL,
        .responder = demo_responder_string,
        .responder_data = ctx,
        .timeout_ms = 0,
    });
    if (rc != OH_ABILITY_ERROR_OK) {
        demo_deferred_reject(ctx, env, "bridge not ready");
        free(ctx);
    }
    return promise;
}

/* ------------------------------------------------------------------ */
/* demo.login exports                                                  */
/* ------------------------------------------------------------------ */

/* Final publish responder: resolves with the access token captured from the authorize step. */
typedef struct DemoLoginPublishContext {
    DemoDeferred deferred;
    char *access_token;
} DemoLoginPublishContext;

static void demo_login_publish_responder(napi_env env, int status, napi_value value,
                                         const char *error, void *data) {
    DemoLoginPublishContext *ctx = (DemoLoginPublishContext *)data;
    (void)value;
    if (status != OH_ABILITY_ERROR_OK) {
        demo_deferred_reject(&ctx->deferred, env, error != NULL ? error : "login publish failed");
    } else {
        napi_value result;
        napi_create_string_utf8(env, ctx->access_token != NULL ? ctx->access_token : "",
                                NAPI_AUTO_LENGTH, &result);
        demo_deferred_resolve(&ctx->deferred, env, result);
    }
    free(ctx->access_token);
    free(ctx);
}

/* authorize responder: extracts the response into C data and chains the publish call. */
static void demo_login_authorize_responder(napi_env env, int status, napi_value value,
                                           const char *error, void *data) {
    DemoDeferred *ctx = (DemoDeferred *)data;
    if (status != OH_ABILITY_ERROR_OK || value == NULL) {
        demo_deferred_reject(ctx, env, error != NULL ? error : "login authorize failed");
        free(ctx);
        return;
    }

    DemoLoginData *login = (DemoLoginData *)calloc(1, sizeof(*login));
    DemoLoginPublishContext *publish_ctx =
        (DemoLoginPublishContext *)calloc(1, sizeof(*publish_ctx));
    if (login == NULL || publish_ctx == NULL) {
        free(login);
        free(publish_ctx);
        demo_deferred_reject(ctx, env, "login: out of memory");
        free(ctx);
        return;
    }
    demo_login_data_fill(login, env, value);
    publish_ctx->deferred = *ctx; /* copy the deferred; ctx is released below */
    publish_ctx->access_token = strdup(login->access_token);
    free(ctx);

    int rc = OHAbility_CallAsync(&(OHAbility_BridgeCall){
        .method = {"demo.login", "publish", "demo.login.LoginResponse",
                   "demo.login.LoginPublishResponse"},
        .builder = demo_build_publish_request,
        .builder_data = login,
        .destroy_builder_data = free,
        .responder = demo_login_publish_responder,
        .responder_data = publish_ctx,
        .timeout_ms = 10000,
    });
    if (rc != OH_ABILITY_ERROR_OK) {
        free(login);
        demo_deferred_reject(&publish_ctx->deferred, env, "bridge not ready");
        free(publish_ctx->access_token);
        free(publish_ctx);
    }
}

/* demoPluginLogin(): Promise<string> — authorize -> publish chain, returns the access token. */
static napi_value demo_plugin_login(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value promise;
    DemoDeferred *ctx = demo_deferred_new(env, &promise);
    if (ctx == NULL) {
        return NULL;
    }
    int rc = OHAbility_CallAsync(&(OHAbility_BridgeCall){
        .method = {"demo.login", "authorize", "demo.login.LoginRequest",
                   "demo.login.LoginResponse"},
        .builder = demo_build_login_request,
        .builder_data = NULL,
        .destroy_builder_data = NULL,
        .responder = demo_login_authorize_responder,
        .responder_data = ctx,
        .timeout_ms = 10000,
    });
    if (rc != OH_ABILITY_ERROR_OK) {
        demo_deferred_reject(ctx, env, "bridge not ready");
        free(ctx);
    }
    return promise;
}

/* ------------------------------------------------------------------ */
/* demo.main-thread exports                                            */
/* ------------------------------------------------------------------ */

/* demoPluginSyncContext(): string — synchronous main-thread plugin call. */
static napi_value demo_plugin_sync_context(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value request;
    napi_create_object(env, &request);
    demo_object_bool(env, request, "requested", true);
    napi_value response = OHAbility_CallSync(
        env,
        &(OHAbility_BridgeMethod){"demo.main-thread", "inspect", "demo.main-thread.InspectRequest",
                                  "demo.main-thread.InspectResponse"},
        request);
    if (response == NULL) {
        return NULL; /* the thrown exception propagates to ArkTS */
    }
    return demo_format_inspect(env, response, "");
}

/* The worker sees only this native result, never an env, deferred or napi_value. */
typedef struct DemoSyncWorkerResult {
    char text[512];
    int status;
} DemoSyncWorkerResult;

/* Main-thread completion owns the N-API handles. Its native first member is the sole payload
 * exposed to execute()/the TSFN responder; neither worker function accesses this outer type. */
typedef struct DemoSyncCompletion {
    DemoSyncWorkerResult native;
    napi_deferred deferred;
    napi_async_work work;
} DemoSyncCompletion;

static void demo_responder_inspect_copy(napi_env env, int status, napi_value value,
                                        const char *error, void *data) {
    DemoSyncWorkerResult *result = data;
    result->status = status;
    if (status != OH_ABILITY_ERROR_OK || value == NULL) {
        snprintf(result->text, sizeof(result->text), "%s", error ? error : "worker sync failed");
        return;
    }
    napi_value formatted = demo_format_inspect(env, value, "worker => ");
    napi_get_value_string_utf8(env, formatted, result->text, sizeof(result->text), NULL);
}

static void demo_sync_worker_execute(napi_env env, void *data) {
    (void)env;
    DemoSyncWorkerResult *result = data;
    const OHAbility_BridgeCall call = {
        .method = {"demo.main-thread", "inspect", "demo.main-thread.InspectRequest",
                   "demo.main-thread.InspectResponse"},
        .builder = demo_build_inspect_request,
        .responder = demo_responder_inspect_copy,
        .responder_data = result,
    };
    result->status = OHAbility_CallSyncFromWorker(&call);
}

static void demo_sync_worker_complete(napi_env env, napi_status status, void *data) {
    DemoSyncCompletion *completion = data; /* native is the first member */
    if (env != NULL) {
        napi_value value;
        napi_create_string_utf8(env,
                                completion->native.text[0]
                                    ? completion->native.text
                                    : "worker call timed out or was cancelled",
                                NAPI_AUTO_LENGTH, &value);
        if (status == napi_ok && completion->native.status == OH_ABILITY_ERROR_OK)
            napi_resolve_deferred(env, completion->deferred, value);
        else
            napi_reject_deferred(env, completion->deferred, value);
        napi_delete_async_work(env, completion->work);
    }
    free(completion);
}

static napi_value demo_plugin_sync_from_worker(napi_env env, napi_callback_info info) {
    (void)info;
    DemoSyncCompletion *completion = calloc(1, sizeof(*completion));
    if (completion == NULL)
        return NULL;
    napi_value promise, name;
    if (napi_create_promise(env, &completion->deferred, &promise) != napi_ok ||
        napi_create_string_utf8(env, "demoWorkerSync", NAPI_AUTO_LENGTH, &name) != napi_ok ||
        napi_create_async_work(env, NULL, name, demo_sync_worker_execute, demo_sync_worker_complete,
                               &completion->native, &completion->work) != napi_ok) {
        free(completion);
        return NULL;
    }
    if (napi_queue_async_work(env, completion->work) != napi_ok) {
        napi_delete_async_work(env, completion->work);
        free(completion);
        napi_throw_error(env, "demo/worker", "failed to queue worker");
        return NULL;
    }
    return promise;
}

/* ------------------------------------------------------------------ */
/* Back press                                                          */
/* ------------------------------------------------------------------ */

/* toggleBackPressIntercept(): boolean */
static napi_value demo_toggle_back_press(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    napi_get_boolean(env, demo_toggle_back_press_intercept() != 0, &result);
    return result;
}

/* ------------------------------------------------------------------ */
/* Export table                                                        */
/* ------------------------------------------------------------------ */

int demo_register_exported_functions(napi_env env, napi_value exports) {
    static const napi_property_descriptor EXPORTS[] = {
        /* demo.* (entry-module plugins) */
        {"demoPluginString", NULL, demo_plugin_string, NULL, NULL, NULL, napi_default, NULL},
        {"demoPluginBytes", NULL, demo_plugin_bytes, NULL, NULL, NULL, napi_default, NULL},
        {"demoPluginProfile", NULL, demo_plugin_profile, NULL, NULL, NULL, napi_default, NULL},
        {"demoPluginLogin", NULL, demo_plugin_login, NULL, NULL, NULL, napi_default, NULL},
        {"demoPluginSyncContext", NULL, demo_plugin_sync_context, NULL, NULL, NULL, napi_default,
         NULL},
        {"demoPluginSyncFromWorker", NULL, demo_plugin_sync_from_worker, NULL, NULL, NULL,
         napi_default, NULL},
        {"toggleBackPressIntercept", NULL, demo_toggle_back_press, NULL, NULL, NULL, napi_default,
         NULL},
        /* ohos.permission */
        {"demoRequestPermissionFromMainThread", NULL, demo_request_permission, NULL, NULL, NULL,
         napi_default, NULL},
        /* ohos.url */
        {"demoOpenUrl", NULL, demo_open_url, NULL, NULL, NULL, napi_default, NULL},
        /* ohos.files */
        {"demoFileDialogOpen", NULL, demo_file_dialog_open, NULL, NULL, NULL, napi_default, NULL},
        {"demoFileDialogSave", NULL, demo_file_dialog_save, NULL, NULL, NULL, napi_default, NULL},
        /* ohos.resource */
        {"demoResourceManagerReady", NULL, demo_resource_manager_ready, NULL, NULL, NULL,
         napi_default, NULL},
        {"demoResourceRawDirCount", NULL, demo_resource_raw_dir_count, NULL, NULL, NULL,
         napi_default, NULL},
        /* ohos.webview */
        {"setBackgroundColor", NULL, demo_set_background_color, NULL, NULL, NULL, napi_default,
         NULL},
        {"setVisible", NULL, demo_set_visible, NULL, NULL, NULL, napi_default, NULL},
        {"createDemoWebview", NULL, demo_create_webview, NULL, NULL, NULL, napi_default, NULL},
        {"createComposedDemoWebview", NULL, demo_create_composed_webview, NULL, NULL, NULL,
         napi_default, NULL},
        {"createBottomDemoWebview", NULL, demo_create_bottom_webview, NULL, NULL, NULL,
         napi_default, NULL},
        {"createSubWindowWebview", NULL, demo_create_sub_window_webview, NULL, NULL, NULL,
         napi_default, NULL},
        {"evaluateDemoWebviewScript", NULL, demo_evaluate_webview_script, NULL, NULL, NULL,
         napi_default, NULL},
    };

    if (napi_define_properties(env, exports, sizeof(EXPORTS) / sizeof(EXPORTS[0]), EXPORTS) !=
        napi_ok) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    return OH_ABILITY_ERROR_OK;
}
