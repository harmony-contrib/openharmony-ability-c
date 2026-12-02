/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * Module glue: registers the module exports consumed by the @ohos-rs/ability
 * host and owns the environment cleanup hook. The export implementations live
 * in lifecycle.c (init), xcomponent.c (render), registry.c (onBridgeSyncEvent)
 * and here (onBackPressIntercept / onBridgeLifecycle).
 */
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>

static const char *const OH_ABILITY_LIFECYCLE_KINDS[] = {
    "ability-create",       "ability-destroy",       "window-stage-create",
    "window-stage-destroy", "window-stage-event",    "ui-context-ready",
    "ui-context-destroy",   "configuration-updated", "memory-level",
};

static int oh_is_lifecycle_kind(const char *kind) {
    for (size_t i = 0;
         i < sizeof(OH_ABILITY_LIFECYCLE_KINDS) / sizeof(OH_ABILITY_LIFECYCLE_KINDS[0]); i++) {
        if (strcmp(kind, OH_ABILITY_LIFECYCLE_KINDS[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static napi_value oh_napi_on_back_press_intercept(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    napi_value result;
    napi_get_boolean(env, false, &result);

    oh_state_lock();
    OHAbility_BackPressFn fn = g_oh_state.back_press_fn;
    void *userdata = g_oh_state.back_press_data;
    oh_state_unlock();

    bool intercept = false;
    if (fn != NULL) {
        intercept = fn(userdata);
    }
    napi_get_boolean(env, intercept, &result);
    return result;
}

static napi_value oh_napi_on_bridge_lifecycle(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    if (argc >= 1) {
        char *kind = oh_napi_get_string(env, args[0]);
        if (kind == NULL || !oh_is_lifecycle_kind(kind)) {
            OHABILITY_LOG(LOG_WARN, "ignoring unknown bridge lifecycle kind '%s'", kind);
        } else {
            /* ArkTS only emits ui-context-ready / ui-context-destroy through
             * this port; the remaining kinds are synthesized by the framework
             * in lifecycle.c. */
            oh_plugins_dispatch_lifecycle(kind, 0, 0);
        }
        free(kind);
    }

    napi_value undefined;
    napi_get_undefined(env, &undefined);
    return undefined;
}

/* ------------------------------------------------------------------ */
/* Environment cleanup                                                 */
/* ------------------------------------------------------------------ */

static void oh_env_cleanup(void *arg) {
    (void)arg;
    OHABILITY_LOG(LOG_INFO, "environment cleanup: aborting bridge, wake waiters, stop app");

    oh_state_lock();
    g_oh_state.env_closing = 1;
    oh_state_unlock();
    oh_session_dispose();
    oh_state_lock();
    if (g_oh_state.create_sub_window_ref != NULL) {
        napi_delete_reference(g_oh_state.env, g_oh_state.create_sub_window_ref);
        g_oh_state.create_sub_window_ref = NULL;
    }
    g_oh_state.env = NULL;
    free(g_oh_state.continue_snapshot);
    g_oh_state.continue_snapshot = NULL;
    g_oh_state.plugin_count = 0;
    g_oh_state.cleanup_registered = 0;
    memset(&g_oh_state.host_callbacks, 0, sizeof(g_oh_state.host_callbacks));
    g_oh_state.host_callbacks_data = NULL;
    oh_state_unlock();
}

static napi_value oh_napi_read_continue_snapshot(napi_env env, napi_callback_info info) {
    (void)info;
    char *snapshot = OHAbility_CopyContinueSnapshot();
    napi_value value;
    napi_status status =
        napi_create_string_utf8(env, snapshot ? snapshot : "", NAPI_AUTO_LENGTH, &value);
    free(snapshot);
    return status == napi_ok ? value : NULL;
}

static napi_value oh_napi_is_desktop_device(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value value = NULL;
    napi_get_boolean(env, OHAbility_IsDesktopDevice(), &value);
    return value;
}

static napi_value oh_napi_device_type(napi_env env, napi_callback_info info) {
    (void)info;
    const char *kind = OHAbility_GetDeviceType();
    napi_value value = NULL;
    napi_create_string_utf8(env, kind ? kind : "", NAPI_AUTO_LENGTH, &value);
    return value;
}

int OHAbility_SetHostCallbacks(const OHAbility_HostCallbacks *callbacks, void *userdata) {
    if (callbacks == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    oh_state_lock();
    if (g_oh_state.bridge_owner != NULL) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    g_oh_state.host_callbacks = *callbacks;
    g_oh_state.host_callbacks_data = userdata;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

static napi_value oh_module_undefined(napi_env env) {
    napi_value value = NULL;
    napi_get_undefined(env, &value);
    return value;
}
static napi_value oh_napi_notify_window_status(napi_env env, napi_callback_info info) {
    size_t argc = 2;
    napi_value args[2] = {0};
    if (napi_get_cb_info(env, info, &argc, args, NULL, NULL) != napi_ok || argc < 2)
        return oh_module_undefined(env);
    OHAbility_Event e = {.kind = OH_ABILITY_EVENT_WINDOW_STATUS_CHANGE};
    if (napi_get_value_uint32(env, args[0], &e.data.window_status.window_id) != napi_ok ||
        napi_get_value_int32(env, args[1], &e.data.window_status.status) != napi_ok ||
        e.data.window_status.status < 0 || e.data.window_status.status > 4)
        return oh_module_undefined(env);
    e.window_id = e.data.window_status.window_id;
    oh_event_post(&e);
    return oh_module_undefined(env);
}

int OHAbility_RegisterModule(napi_env env, napi_value exports) {
    if (env == NULL || exports == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }

    oh_state_lock();
    if (g_oh_state.env != NULL && g_oh_state.env != env) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    g_oh_state.env = env;
    g_oh_state.env_closing = 0;
    g_oh_state.bindings_thread = pthread_self();
    int cleanup_registered = g_oh_state.cleanup_registered;
    oh_state_unlock();

    /* Register the cleanup hook exactly once per environment lifetime. */
    if (!cleanup_registered) {
        if (napi_add_env_cleanup_hook(env, oh_env_cleanup, NULL) != napi_ok) {
            OHABILITY_LOG(LOG_ERROR, "failed to register environment cleanup hook");
            return OH_ABILITY_ERROR_BRIDGE;
        }
        oh_state_lock();
        g_oh_state.cleanup_registered = 1;
        oh_state_unlock();
    }

    static const struct {
        const char *name;
        napi_callback callback;
    } exports_table[] = {
        {"init", oh_napi_init},
        {"notifyWindowStatus", oh_napi_notify_window_status},
        {"render", oh_napi_render},
        {"renderWindow", oh_napi_render_window},
        {"setSurfaceResponseRegions", oh_napi_set_surface_response_regions},
        {"notifyNativeWindowClose", oh_napi_notify_native_window_close},
        {"notifyWindowClose", oh_napi_notify_window_close},
        {"registerCreateSubWindowTsfn", oh_napi_register_create_sub_window_tsfn},
        {"disposeBridge", oh_napi_dispose_bridge},
        {"disposeRender", oh_napi_dispose_render},
        {"disposeAllRenders", oh_napi_dispose_all_renders},
        {"onBackPressIntercept", oh_napi_on_back_press_intercept},
        {"onBridgeSyncEvent", oh_napi_on_bridge_sync_event},
        {"onBridgeLifecycle", oh_napi_on_bridge_lifecycle},
        {"readContinueSnapshot", oh_napi_read_continue_snapshot},
        {"isDesktopDevice", oh_napi_is_desktop_device},
        {"deviceType", oh_napi_device_type},
    };

    for (size_t i = 0; i < sizeof(exports_table) / sizeof(exports_table[0]); i++) {
        napi_value fn;
        if (napi_create_function(env, exports_table[i].name, NAPI_AUTO_LENGTH,
                                 exports_table[i].callback, NULL, &fn) != napi_ok) {
            return OH_ABILITY_ERROR_BRIDGE;
        }
        if (napi_set_named_property(env, exports, exports_table[i].name, fn) != napi_ok) {
            return OH_ABILITY_ERROR_BRIDGE;
        }
    }

    OHABILITY_LOG(LOG_INFO, "module registered with owner-scoped session/render exports");
    return OH_ABILITY_ERROR_OK;
}
