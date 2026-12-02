/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * C plugin registry: identifiers, declarative registration, lifecycle fan-out, and the
 * `onBridgeSyncEvent` export that delivers ArkTS-originated main-thread events to plugins.
 * Dispatch is fail-closed: an unknown plugin id or a handler error throws into ArkTS, matching
 * the Rust `BridgePluginRegistry` semantics.
 */
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>

#ifdef OH_ABILITY_ENABLE_DISPLAY
#include <window_manager/oh_display_manager.h>
#endif

int OHAbility_RegisterPlugin(const char *plugin_id, const OHAbility_Plugin *plugin,
                             void *userdata) {
    if (plugin_id == NULL || plugin == NULL || !oh_validate_identifier("plugin id", plugin_id)) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    if ((plugin->execution != OH_ABILITY_PLUGIN_ASYNC &&
         plugin->execution != OH_ABILITY_PLUGIN_SYNC_MAIN_THREAD) ||
        (plugin->required_contexts &
         ~(OH_ABILITY_CONTEXT_ABILITY | OH_ABILITY_CONTEXT_WINDOW_STAGE | OH_ABILITY_CONTEXT_UI)) !=
            0 ||
        strlen(plugin_id) >= OHABILITY_MAX_STRING_LEN) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }

    oh_state_lock();
    if (g_oh_state.bridge_owner != NULL) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_NOT_READY;
    }
    for (size_t i = 0; i < g_oh_state.plugin_count; i++) {
        if (strcmp(g_oh_state.plugins[i].id, plugin_id) == 0) {
            oh_state_unlock();
            return OH_ABILITY_ERROR_DUPLICATE;
        }
    }
    if (g_oh_state.plugin_count >= OHABILITY_MAX_PLUGINS) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_BRIDGE;
    }

    OHAbility_PluginEntry *entry = &g_oh_state.plugins[g_oh_state.plugin_count++];
    snprintf(entry->id, sizeof(entry->id), "%s", plugin_id);
    entry->plugin = *plugin;
    entry->userdata = userdata;
    oh_state_unlock();

    OHABILITY_LOG(LOG_INFO, "plugin registered: %s", plugin_id);
    return OH_ABILITY_ERROR_OK;
}

void oh_plugins_dispatch_lifecycle(const char *kind, int32_t window_stage_event,
                                   int32_t memory_level) {
    /* Copy the entries under the lock, call user code outside it. */
    oh_state_lock();
    size_t count = g_oh_state.plugin_count;
    OHAbility_PluginEntry entries[OHABILITY_MAX_PLUGINS];
    memcpy(entries, g_oh_state.plugins, count * sizeof(*entries));
    oh_state_unlock();
    OHAbility_LifecycleEvent event = {
        .kind = kind,
        .window_stage_event = window_stage_event,
        .memory_level = memory_level,
    };
    for (size_t i = 0; i < count; i++) {
        if (entries[i].plugin.on_lifecycle != NULL) {
            entries[i].plugin.on_lifecycle(&event, entries[i].userdata);
        }
    }
}

napi_value oh_napi_on_bridge_sync_event(napi_env env, napi_callback_info info) {
    size_t argc = 5;
    napi_value args[5] = {NULL, NULL, NULL, NULL, NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    if (argc < 5) {
        napi_throw_error(env, "oh_ability/argc", "onBridgeSyncEvent requires 5 arguments");
        return NULL;
    }

    char *plugin_id = oh_napi_get_string(env, args[0]);
    char *event = oh_napi_get_string(env, args[1]);
    char *request_type = oh_napi_get_string(env, args[2]);
    char *response_type = oh_napi_get_string(env, args[3]);
    napi_value value = args[4];

    napi_value result = NULL;
    int delivered = 0;

    if (!oh_validate_identifier("plugin id", plugin_id) ||
        !oh_validate_identifier("event", event) ||
        !oh_validate_identifier("request type", request_type) ||
        !oh_validate_identifier("response type", response_type)) {
        napi_throw_error(env, "oh_ability/identifier",
                         "onBridgeSyncEvent identifiers must match ^[A-Za-z0-9._-]+$");
        goto done;
    }

    oh_state_lock();
    OHAbility_PluginEntry *match = NULL;
    for (size_t i = 0; i < g_oh_state.plugin_count; i++) {
        if (strcmp(g_oh_state.plugins[i].id, plugin_id) == 0) {
            match = &g_oh_state.plugins[i];
            break;
        }
    }
    if (match == NULL) {
        oh_state_unlock();
        napi_throw_error(env, "oh_ability/not_found",
                         "no C plugin is registered for this bridge event");
        goto done;
    }
    OHAbility_PluginEntry entry = *match;
    oh_state_unlock();

    /* The handler runs inside the active N-API callback and must respond synchronously. */
    if (entry.plugin.on_sync_event == NULL) {
        napi_throw_error(env, "oh_ability/handler", "plugin has no inbound event handler");
        goto done;
    }
    int rc = entry.plugin.on_sync_event(env, event, request_type, value, response_type, &result,
                                        entry.userdata);
    if (rc != OH_ABILITY_ERROR_OK || result == NULL) {
        napi_throw_error(env, "oh_ability/handler", "bridge sync event handler failed");
        result = NULL;
    } else {
        delivered = 1;
    }

done:
    free(plugin_id);
    free(event);
    free(request_type);
    free(response_type);
    (void)delivered;
    return result;
}

int OHAbility_SetBackPressInterceptor(OHAbility_BackPressFn fn, void *userdata) {
    oh_state_lock();
    g_oh_state.back_press_fn = fn;
    g_oh_state.back_press_data = userdata;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

/* ------------------------------------------------------------------ */
/* Init context + saved state                                          */
/* ------------------------------------------------------------------ */

const char *OHAbility_GetBasePath(void) {
    oh_state_lock();
    const char *result = g_oh_state.base_path != NULL ? g_oh_state.base_path : "";
    /* Keep the pointer valid after unlock: these strings are only replaced on re-init. */
    const char *copy = result;
    oh_state_unlock();
    return copy;
}

const char *OHAbility_GetPrefPath(void) {
    oh_state_lock();
    const char *result = g_oh_state.pref_path != NULL ? g_oh_state.pref_path : "";
    oh_state_unlock();
    return result;
}

const char *OHAbility_GetPreferredLocales(void) {
    oh_state_lock();
    const char *result = g_oh_state.preferred_locales != NULL ? g_oh_state.preferred_locales : "";
    oh_state_unlock();
    return result;
}

const char *OHAbility_GetModuleName(void) {
    oh_state_lock();
    const char *result = g_oh_state.module_name != NULL ? g_oh_state.module_name : "";
    oh_state_unlock();
    return result;
}

int OHAbility_SetSavedState(const char *state) {
    char *copy = oh_strdup(state);
    if (copy == NULL) {
        return OH_ABILITY_ERROR_BRIDGE;
    }
    oh_state_lock();
    free(g_oh_state.saved_state);
    g_oh_state.saved_state = copy;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

char *OHAbility_CopySavedState(void) {
    oh_state_lock();
    char *result = oh_strdup(g_oh_state.saved_state);
    oh_state_unlock();
    return result;
}

/* ------------------------------------------------------------------ */
/* Misc accessors                                                      */
/* ------------------------------------------------------------------ */

OHNativeWindow *OHAbility_AcquireNativeWindow(void) {
    oh_state_lock();
    OHNativeWindow *window = g_oh_state.native_window;
    if (window != NULL && OH_NativeWindow_NativeObjectReference(window) != 0)
        window = NULL;
    oh_state_unlock();
    return window;
}

void OHAbility_ReleaseNativeWindow(OHNativeWindow *window) {
    if (window != NULL)
        OH_NativeWindow_NativeObjectUnreference(window);
}

OHNativeWindow *OHAbility_AcquireNativeWindowFor(uint32_t window_id) {
    if (window_id == 0)
        return OHAbility_AcquireNativeWindow();
    oh_state_lock();
    OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
    OHNativeWindow *window = mount ? mount->native_window : NULL;
    if (window != NULL && OH_NativeWindow_NativeObjectReference(window) != 0)
        window = NULL;
    oh_state_unlock();
    return window;
}

static void apply_frame_rate(napi_env env, int status, void *data) {
    (void)env;
    (void)data;
    if (status == OH_ABILITY_ERROR_OK) {
        OH_NativeXComponent *component = oh_xc_current_component();
        if (component != NULL)
            oh_xc_apply_frame_rate(component);
    }
}

int OHAbility_SetFrameRate(int32_t min, int32_t max, int32_t preferred) {
    if (min < 0 || max < min || preferred < min || preferred > max) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    g_oh_state.frame_rate_min = min;
    g_oh_state.frame_rate_max = max;
    g_oh_state.frame_rate_preferred = preferred;
    g_oh_state.frame_rate_set = 1;
    int mounted = g_oh_state.mounted_component != NULL;
    oh_state_unlock();
    return mounted ? OHAbility_WithMainThread(apply_frame_rate, NULL) : OH_ABILITY_ERROR_OK;
}

bool OHAbility_IsBridgeIdentifier(const char *value) {
    return oh_validate_identifier("value", value) != 0;
}

/* ------------------------------------------------------------------ */
/* Keyboard + wake (Rust OpenHarmonyApp::show_keyboard / create_waker) */
/* ------------------------------------------------------------------ */

#ifdef OH_ABILITY_ENABLE_IME
static void keyboard_task(napi_env env, int status, void *data) {
    (void)env;
    if (status != OH_ABILITY_ERROR_OK)
        return;
    if (data != NULL)
        oh_ime_show_keyboard();
    else
        oh_ime_hide_keyboard();
}
#endif

int OHAbility_ShowKeyboard(void) {
#ifdef OH_ABILITY_ENABLE_IME
    return OHAbility_WithMainThread(keyboard_task, (void *)(uintptr_t)1);
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}

int OHAbility_HideKeyboard(void) {
#ifdef OH_ABILITY_ENABLE_IME
    return OHAbility_WithMainThread(keyboard_task, NULL);
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}

int OHAbility_Wake(void) {
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_USER;
    return oh_event_post(&event);
}

/* ------------------------------------------------------------------ */
/* Snapshots (Rust OpenHarmonyApp::config / content_rect /            */
/* window_rect / avoid_area / scale)                                   */
/* ------------------------------------------------------------------ */

int OHAbility_GetConfiguration(OHAbility_Configuration *out) {
    if (out == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    *out = g_oh_state.configuration;
    out->language = oh_strdup(g_oh_state.configuration.language);
    out->mcc = oh_strdup(g_oh_state.configuration.mcc);
    out->mnc = oh_strdup(g_oh_state.configuration.mnc);
    oh_state_unlock();
    if (out->language == NULL || out->mcc == NULL || out->mnc == NULL) {
        oh_configuration_free(out);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    return OH_ABILITY_ERROR_OK;
}

void OHAbility_FreeConfiguration(OHAbility_Configuration *configuration) {
    if (configuration != NULL)
        oh_configuration_free(configuration);
}

int OHAbility_GetContentRect(OHAbility_Rect *out) {
    if (out == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    *out = g_oh_state.content_rect;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_GetWindowRect(OHAbility_Rect *out) {
    if (out == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    *out = g_oh_state.window_rect;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

static int oh_get_sub_window_rect(uint32_t window_id, OHAbility_Rect *out, bool content) {
    if (out == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    oh_state_lock();
    OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
    int status = mount ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_NOT_FOUND;
    if (mount)
        *out = content ? mount->content_rect : mount->window_rect;
    oh_state_unlock();
    return status;
}

int OHAbility_GetContentRectFor(uint32_t window_id, OHAbility_Rect *out) {
    return window_id == 0 ? OHAbility_GetContentRect(out)
                          : oh_get_sub_window_rect(window_id, out, true);
}

int OHAbility_GetWindowRectFor(uint32_t window_id, OHAbility_Rect *out) {
    return window_id == 0 ? OHAbility_GetWindowRect(out)
                          : oh_get_sub_window_rect(window_id, out, false);
}

bool OHAbility_GetAvoidArea(OHAbility_AvoidAreaType type, OHAbility_AvoidArea *out) {
    if (out == NULL) {
        return false;
    }
    int32_t index = (int32_t)type;
    if (index < 0 || index >= 5) {
        return false;
    }
    oh_state_lock();
    int present = g_oh_state.avoid_area_present[index];
    if (present) {
        *out = g_oh_state.avoid_areas[index];
    }
    oh_state_unlock();
    return present != 0;
}

float OHAbility_GetScale(void) {
#ifdef OH_ABILITY_ENABLE_DISPLAY
    float density = 1.0f;
    if (OH_NativeDisplayManager_GetDefaultDisplayScaledDensity(&density) != 0) {
        density = 1.0f;
    }
    return density;
#else
    return 1.0f;
#endif
}

/* Export the same native plugin declaration consumed by the Rust host. */
napi_value oh_plugins_declarations(napi_env env) {
    OHAbility_PluginEntry entries[OHABILITY_MAX_PLUGINS];
    oh_state_lock();
    size_t count = g_oh_state.plugin_count;
    memcpy(entries, g_oh_state.plugins, count * sizeof(*entries));
    oh_state_unlock();
    napi_value array;
    if (napi_create_array_with_length(env, count, &array) != napi_ok)
        return NULL;
    static const char *const contexts[] = {"ability", "window-stage", "ui-context"};
    for (size_t i = 0; i < count; i++) {
        napi_value entry, id, execution,
            requires;
        if (napi_create_object(env, &entry) != napi_ok ||
            napi_create_string_utf8(env, entries[i].id, NAPI_AUTO_LENGTH, &id) != napi_ok ||
            napi_create_string_utf8(env,
                                    entries[i].plugin.execution == OH_ABILITY_PLUGIN_ASYNC
                                        ? "async"
                                        : "sync-main-thread",
                                    NAPI_AUTO_LENGTH, &execution) != napi_ok ||
            napi_create_array(env, &requires) != napi_ok)
            return NULL;
        uint32_t index = 0;
        for (size_t bit = 0; bit < 3; bit++) {
            if ((entries[i].plugin.required_contexts & (1u << bit)) != 0) {
                napi_value value;
                if (napi_create_string_utf8(env, contexts[bit], NAPI_AUTO_LENGTH, &value) !=
                        napi_ok ||
                    napi_set_element(env, requires, index++, value) != napi_ok)
                    return NULL;
            }
        }
        if (napi_set_named_property(env, entry, "id", id) != napi_ok ||
            napi_set_named_property(env, entry, "execution", execution) != napi_ok ||
            napi_set_named_property(env, entry, "requires", requires) != napi_ok ||
            napi_set_element(env, array, i, entry) != napi_ok)
            return NULL;
    }
    return array;
}
