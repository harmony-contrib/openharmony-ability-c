/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * `init` export: parses AbilityInitContext, resets the session state (ability
 * recreation calls init() again — NativeModuleLoader caches the Module instance
 * process-wide), and assembles the ApplicationLifecycle object consumed by
 * NativeAbility. Also implements the 13 lifecycle callbacks that translate
 * ArkTS events into C plugin lifecycle notifications and app events.
 */
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Session reset (repeated init())                                    */
/* ------------------------------------------------------------------ */

static void oh_cancel_sub_window_requests(void);

void oh_session_dispose(void) {
    oh_bindings_teardown();
    oh_cancel_sub_window_requests();
    /* Join before freeing session snapshots; the application may still read
     * them in quit(). */
    oh_app_request_quit(0);
    oh_app_join();
    oh_xc_dispose();
    oh_state_lock();
    int active = g_oh_state.bridge_owner != NULL;
    oh_state_unlock();
    if (active)
        oh_plugins_dispatch_lifecycle("session-dispose", 0, 0);
    oh_state_lock();
    free(g_oh_state.base_path);
    free(g_oh_state.pref_path);
    free(g_oh_state.preferred_locales);
    free(g_oh_state.module_name);
    free(g_oh_state.saved_state);
    free(g_oh_state.initial_want_uri);
    free(g_oh_state.want_parameters);
    free(g_oh_state.continuation_data);
    g_oh_state.initial_want_uri = NULL;
    g_oh_state.want_parameters = NULL;
    g_oh_state.continuation_data = NULL;
    g_oh_state.is_continuation = false;
    free(g_oh_state.bridge_owner);
    g_oh_state.base_path = NULL;
    g_oh_state.pref_path = NULL;
    g_oh_state.preferred_locales = NULL;
    g_oh_state.module_name = NULL;
    g_oh_state.saved_state = NULL;
    g_oh_state.bridge_owner = NULL;
    oh_configuration_free(&g_oh_state.configuration);
    memset(&g_oh_state.content_rect, 0, sizeof(g_oh_state.content_rect));
    memset(&g_oh_state.window_rect, 0, sizeof(g_oh_state.window_rect));
    memset(g_oh_state.avoid_area_present, 0, sizeof(g_oh_state.avoid_area_present));
    while (g_oh_state.queue_count > 0) {
        oh_event_free_strings(&g_oh_state.queue[g_oh_state.queue_head]);
        g_oh_state.queue_head = (g_oh_state.queue_head + 1) % OHABILITY_QUEUE_CAPACITY;
        g_oh_state.queue_count--;
    }
    g_oh_state.queue_head = g_oh_state.queue_tail = 0;
    OHAbility_HostCallbacks hooks = g_oh_state.host_callbacks;
    void *hooks_data = g_oh_state.host_callbacks_data;
    napi_env env = g_oh_state.env_closing ? NULL : g_oh_state.env;
    oh_state_unlock();
    if (active && hooks.session_disposed != NULL)
        hooks.session_disposed(env, hooks_data);
}

napi_value oh_napi_dispose_bridge(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg = NULL;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    char *owner = argc ? oh_napi_get_string(env, arg) : NULL;
    oh_state_lock();
    int matches = owner != NULL && g_oh_state.bridge_owner != NULL &&
                  strcmp(owner, g_oh_state.bridge_owner) == 0;
    oh_state_unlock();
    free(owner);
    if (matches)
        oh_session_dispose();
    napi_value value;
    napi_get_undefined(env, &value);
    return value;
}

/* ------------------------------------------------------------------ */
/* Common helpers                                                      */
/* ------------------------------------------------------------------ */

static napi_value oh_undefined(napi_env env) {
    napi_value value;
    napi_get_undefined(env, &value);
    return value;
}

static void oh_dispatch_plugin_lifecycle(const char *kind) {
    oh_plugins_dispatch_lifecycle(kind, 0, 0);
}

static int oh_post_main_event(napi_env env, const OHAbility_Event *event) {
    oh_state_lock();
    OHAbility_HostCallbacks hooks = g_oh_state.host_callbacks;
    void *data = g_oh_state.host_callbacks_data;
    oh_state_unlock();
    if (hooks.main_thread_event != NULL && hooks.main_thread_event(env, event, data))
        return OH_ABILITY_ERROR_OK;
    return oh_event_post(event);
}

static napi_value oh_parse_rect(napi_env env, napi_value object, OHAbility_Rect *rect) {
    napi_value value;
    napi_get_named_property(env, object, "top", &value);
    napi_get_value_int32(env, value, &rect->top);
    napi_get_named_property(env, object, "left", &value);
    napi_get_value_int32(env, value, &rect->left);
    napi_get_named_property(env, object, "width", &value);
    napi_get_value_int32(env, value, &rect->width);
    napi_get_named_property(env, object, "height", &value);
    napi_get_value_int32(env, value, &rect->height);
    return oh_undefined(env);
}

/* ------------------------------------------------------------------ */
/* Native sub-window creation                                          */
/* ------------------------------------------------------------------ */

typedef struct OHAbility_SubWindowRequest {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned refs;
    bool done;
    int status;
    uint32_t window_id;
    uint32_t requested_id;
    uint64_t generation;
    uintptr_t serial;
    OHAbility_SubWindowOptions options;
    bool has_display;
    uint64_t display_id;
    struct OHAbility_SubWindowRequest *next;
} OHAbility_SubWindowRequest;

/* Guarded by the state lock. Callback data contains serials, never request
 * pointers: late Promise settlements after disposal are harmless. */
static OHAbility_SubWindowRequest *sub_window_requests;
static uintptr_t next_sub_window_serial = 1;
static uint32_t next_sub_window_id = 1;

static void oh_sub_window_release(OHAbility_SubWindowRequest *request) {
    pthread_mutex_lock(&request->mutex);
    bool last = --request->refs == 0;
    pthread_mutex_unlock(&request->mutex);
    if (last) {
        free((char *)request->options.name);
        free((char *)request->options.native_module_name);
        pthread_cond_destroy(&request->cond);
        pthread_mutex_destroy(&request->mutex);
        free(request);
    }
}

static void oh_sub_window_finish(OHAbility_SubWindowRequest *request, int status,
                                 uint32_t window_id) {
    pthread_mutex_lock(&request->mutex);
    request->done = true;
    request->status = status;
    request->window_id = window_id;
    pthread_cond_signal(&request->cond);
    pthread_mutex_unlock(&request->mutex);
    oh_sub_window_release(request);
}

static OHAbility_SubWindowRequest *oh_sub_window_take(uintptr_t serial) {
    oh_state_lock();
    OHAbility_SubWindowRequest **link = &sub_window_requests;
    while (*link && (*link)->serial != serial)
        link = &(*link)->next;
    OHAbility_SubWindowRequest *request = *link;
    if (request)
        *link = request->next;
    oh_state_unlock();
    return request;
}

static void oh_cancel_sub_window_requests(void) {
    oh_state_lock();
    OHAbility_SubWindowRequest *requests = sub_window_requests;
    sub_window_requests = NULL;
    oh_state_unlock();
    while (requests) {
        OHAbility_SubWindowRequest *next = requests->next;
        oh_sub_window_finish(requests, OH_ABILITY_ERROR_CANCELLED, 0);
        requests = next;
    }
}

static napi_value oh_sub_window_settle(napi_env env, napi_callback_info info, bool resolved) {
    size_t argc = 1;
    napi_value value = NULL;
    void *data = NULL;
    napi_get_cb_info(env, info, &argc, &value, NULL, &data);
    OHAbility_SubWindowRequest *request = oh_sub_window_take((uintptr_t)data);
    if (request) {
        double number = 0;
        uint32_t window_id = 0;
        int status = OH_ABILITY_ERROR_BRIDGE;
        if (resolved && argc && napi_get_value_double(env, value, &number) == napi_ok &&
            number >= 1 && number <= UINT32_MAX && number == (uint32_t)number) {
            window_id = (uint32_t)number;
            status = OH_ABILITY_ERROR_OK;
        }
        oh_sub_window_finish(request, status, window_id);
    }
    return oh_undefined(env);
}

static napi_value oh_sub_window_resolve(napi_env env, napi_callback_info info) {
    return oh_sub_window_settle(env, info, true);
}
static napi_value oh_sub_window_reject(napi_env env, napi_callback_info info) {
    return oh_sub_window_settle(env, info, false);
}

static int oh_sub_window_config(napi_env env, const OHAbility_SubWindowRequest *request,
                                napi_value *config) {
    const OHAbility_SubWindowOptions *options = &request->options;
    if (napi_create_object(env, config) != napi_ok)
        return 0;
    napi_value value;
    const char *string_keys[] = {"name", "nativeModuleName"};
    const char *strings[] = {options->name, options->native_module_name};
    for (size_t i = 0; i < 2; ++i) {
        if (napi_create_string_utf8(env, strings[i], NAPI_AUTO_LENGTH, &value) != napi_ok ||
            napi_set_named_property(env, *config, string_keys[i], value) != napi_ok)
            return 0;
    }
    const char *number_keys[] = {"width", "height", "x", "y"};
    const double numbers[] = {options->width, options->height, options->x, options->y};
    for (size_t i = 0; i < 4; ++i) {
        if (napi_create_double(env, numbers[i], &value) != napi_ok ||
            napi_set_named_property(env, *config, number_keys[i], value) != napi_ok)
            return 0;
    }
    const char *bool_keys[] = {"decorations", "transparent", "show",
                               "focus",       "modal",       "independent"};
    const bool booleans[] = {options->decorations, options->transparent, options->show,
                             options->focus,       options->modal,       options->independent};
    for (size_t i = 0; i < 6; ++i) {
        if (napi_get_boolean(env, booleans[i], &value) != napi_ok ||
            napi_set_named_property(env, *config, bool_keys[i], value) != napi_ok)
            return 0;
    }
    if (options->has_background_color &&
        (napi_create_uint32(env, options->background_color, &value) != napi_ok ||
         napi_set_named_property(env, *config, "backgroundColor", value) != napi_ok))
        return 0;
    if (request->has_display &&
        (napi_create_double(env, (double)request->display_id, &value) != napi_ok ||
         napi_set_named_property(env, *config, "displayId", value) != napi_ok))
        return 0;
    /* WindowManager expects the native caller to allocate the logical ID. */
    return napi_create_uint32(env, request->requested_id, &value) == napi_ok &&
           napi_set_named_property(env, *config, "windowId", value) == napi_ok;
}

static void oh_create_sub_window_on_main(napi_env env, int status, void *data) {
    OHAbility_SubWindowRequest *request = data;
    oh_state_lock();
    bool active = g_oh_state.bindings_valid && g_oh_state.session_generation == request->generation;
    napi_ref ref = g_oh_state.create_sub_window_ref;
    oh_state_unlock();
    if (!active || env == NULL)
        status = OH_ABILITY_ERROR_CANCELLED;
    if (status == OH_ABILITY_ERROR_OK) {
        napi_value fn, config, receiver, promise, then, handlers[2], ignored;
        bool is_promise = false;
        if (ref == NULL || napi_get_reference_value(env, ref, &fn) != napi_ok ||
            !oh_sub_window_config(env, request, &config) ||
            napi_get_undefined(env, &receiver) != napi_ok ||
            napi_call_function(env, receiver, fn, 1, &config, &promise) != napi_ok ||
            napi_is_promise(env, promise, &is_promise) != napi_ok || !is_promise ||
            napi_get_named_property(env, promise, "then", &then) != napi_ok ||
            napi_create_function(env, "ohSubWindowResolve", NAPI_AUTO_LENGTH, oh_sub_window_resolve,
                                 (void *)request->serial, &handlers[0]) != napi_ok ||
            napi_create_function(env, "ohSubWindowReject", NAPI_AUTO_LENGTH, oh_sub_window_reject,
                                 (void *)request->serial, &handlers[1]) != napi_ok ||
            napi_call_function(env, promise, then, 2, handlers, &ignored) != napi_ok) {
            status = OH_ABILITY_ERROR_BRIDGE;
            bool pending = false;
            if (napi_is_exception_pending(env, &pending) == napi_ok && pending)
                napi_get_and_clear_last_exception(env, &ignored);
        }
    }
    if (status != OH_ABILITY_ERROR_OK) {
        OHAbility_SubWindowRequest *pending = oh_sub_window_take(request->serial);
        if (pending)
            oh_sub_window_finish(pending, status, 0);
    }
    oh_sub_window_release(request); /* scheduled task */
}

napi_value oh_napi_register_create_sub_window_tsfn(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value fn = NULL;
    napi_valuetype type;
    napi_ref ref;
    if (napi_get_cb_info(env, info, &argc, &fn, NULL, NULL) != napi_ok || argc != 1 ||
        napi_typeof(env, fn, &type) != napi_ok || type != napi_function) {
        napi_throw_type_error(env, "oh_ability/sub-window", "expected a createSubWindow function");
        return NULL;
    }
    if (napi_create_reference(env, fn, 1, &ref) != napi_ok) {
        napi_throw_error(env, "oh_ability/sub-window", "failed to retain createSubWindow function");
        return NULL;
    }
    oh_state_lock();
    napi_ref previous = g_oh_state.create_sub_window_ref;
    g_oh_state.create_sub_window_ref = ref;
    oh_state_unlock();
    if (previous)
        napi_delete_reference(env, previous);
    return oh_undefined(env);
}

static int oh_create_sub_window(const OHAbility_SubWindowOptions *options, bool has_display,
                                uint64_t display_id, uint32_t *out_window_id) {
    if (options == NULL || out_window_id == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (has_display && display_id > UINT64_C(9007199254740991))
        return OH_ABILITY_ERROR_INVALID_ARG;
    oh_state_lock();
    bool main =
        g_oh_state.cleanup_registered && pthread_equal(pthread_self(), g_oh_state.bindings_thread);
    bool ready = g_oh_state.bindings_valid && g_oh_state.create_sub_window_ref != NULL;
    oh_state_unlock();
    if (main)
        return OH_ABILITY_ERROR_MAIN_THREAD;
    if (!ready)
        return OH_ABILITY_ERROR_NOT_READY;

    OHAbility_SubWindowRequest *request = calloc(1, sizeof(*request));
    if (request == NULL)
        return OH_ABILITY_ERROR_BRIDGE;
    if (pthread_mutex_init(&request->mutex, NULL) != 0) {
        free(request);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    if (pthread_cond_init(&request->cond, NULL) != 0) {
        pthread_mutex_destroy(&request->mutex);
        free(request);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    request->refs = 2; /* worker + scheduled task */
    request->options = *options;
    request->has_display = has_display;
    request->display_id = display_id;
    oh_state_lock();
    const char *fallback_module =
        (g_oh_state.module_name && g_oh_state.module_name[0]) ? g_oh_state.module_name : "entry";
    const char *module_name = (options->native_module_name && options->native_module_name[0])
                                  ? options->native_module_name
                                  : fallback_module;
    const char *win_name = (options->name && options->name[0]) ? options->name : "subwindow";
    request->options.name = oh_strdup(win_name);
    request->options.native_module_name = oh_strdup(module_name);
    oh_state_unlock();
    int status = OH_ABILITY_ERROR_OK;
    if (!request->options.name || !request->options.native_module_name)
        status = OH_ABILITY_ERROR_BRIDGE;
    oh_state_lock();
    if (!g_oh_state.bindings_valid || !g_oh_state.create_sub_window_ref)
        status = OH_ABILITY_ERROR_NOT_READY;
    while (next_sub_window_id && oh_window_mount_locked(next_sub_window_id, false))
        ++next_sub_window_id;
    if (!next_sub_window_id || !next_sub_window_serial)
        status = OH_ABILITY_ERROR_BRIDGE;
    if (status == OH_ABILITY_ERROR_OK) {
        request->requested_id = next_sub_window_id++;
        request->serial = next_sub_window_serial++;
        request->generation = g_oh_state.session_generation;
        ++request->refs; /* registry; disposal can wake workers before TSFN drains */
        request->next = sub_window_requests;
        sub_window_requests = request;
    }
    oh_state_unlock();
    if (status != OH_ABILITY_ERROR_OK) {
        oh_sub_window_release(request);
        oh_sub_window_release(request);
        return status;
    }
    status = OHAbility_WithMainThread(oh_create_sub_window_on_main, request);
    if (status != OH_ABILITY_ERROR_OK) {
        OHAbility_SubWindowRequest *pending = oh_sub_window_take(request->serial);
        if (pending)
            oh_sub_window_finish(pending, status, 0);
        oh_sub_window_release(request); /* task was not enqueued */
    }
    pthread_mutex_lock(&request->mutex);
    while (!request->done)
        pthread_cond_wait(&request->cond, &request->mutex);
    status = request->status;
    if (status == OH_ABILITY_ERROR_OK)
        *out_window_id = request->window_id;
    pthread_mutex_unlock(&request->mutex);
    oh_sub_window_release(request); /* worker */
    return status;
}

int OHAbility_CreateSubWindow(const OHAbility_SubWindowOptions *options, uint32_t *out_window_id) {
    return oh_create_sub_window(options, false, 0, out_window_id);
}

int OHAbility_CreateSubWindowOnDisplay(const OHAbility_SubWindowOptions *options,
                                       uint64_t display_id, uint32_t *out_window_id) {
    return oh_create_sub_window(options, true, display_id, out_window_id);
}

napi_value oh_napi_notify_native_window_close(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg = NULL;
    uint32_t window_id = 0;
    if (napi_get_cb_info(env, info, &argc, &arg, NULL, NULL) != napi_ok || argc == 0 ||
        napi_get_value_uint32(env, arg, &window_id) != napi_ok)
        return oh_undefined(env);
    if (window_id > 0)
        oh_xc_dispose_window(window_id);
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_WINDOW_CLOSED, .window_id = window_id};
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

napi_value oh_napi_notify_window_close(napi_env env, napi_callback_info info) {
    (void)info;
    return oh_undefined(env);
}

/* ------------------------------------------------------------------ */
/* environmentCallback                                                 */
/* ------------------------------------------------------------------ */

static napi_value oh_napi_on_configuration_updated(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    OHAbility_Configuration config;
    oh_configuration_from_object(env, argc >= 1 ? args[0] : NULL, &config);

    /* Keep the framework snapshot (OHAbility_GetConfiguration) in sync. */
    oh_state_lock();
    oh_configuration_replace(&g_oh_state.configuration, &config);
    oh_state_unlock();

    oh_dispatch_plugin_lifecycle("configuration-updated");

    OHAbility_Event event;
    memset(&event, 0, sizeof(event));
    event.kind = OH_ABILITY_EVENT_CONFIG_CHANGED;
    event.data.config_changed.configuration = config;
    oh_post_main_event(env, &event);

    /* The queue deep-copied the string fields; release the parse-owned copies.
     */
    oh_configuration_free(&config);
    return oh_undefined(env);
}

static napi_value oh_napi_on_memory_level(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    int32_t level = 0;
    if (argc >= 1) {
        napi_get_value_int32(env, args[0], &level);
    }

    oh_plugins_dispatch_lifecycle("memory-level", 0, level);

    OHAbility_Event event;
    memset(&event, 0, sizeof(event));
    event.kind = OH_ABILITY_EVENT_LOW_MEMORY;
    event.data.memory_level.level = level;
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

/* ------------------------------------------------------------------ */
/* windowStageEventCallback                                            */
/* ------------------------------------------------------------------ */

static napi_value oh_napi_on_window_stage_create(napi_env env, napi_callback_info info) {
    (void)info;
    oh_dispatch_plugin_lifecycle("window-stage-create");
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_WINDOW_CREATE;
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

static napi_value oh_napi_on_window_stage_destroy(napi_env env, napi_callback_info info) {
    (void)info;
    oh_dispatch_plugin_lifecycle("window-stage-destroy");
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_WINDOW_DESTROY;
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

static napi_value oh_napi_on_ability_create(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    if (argc >= 1) {
        char *state = oh_napi_get_string(env, args[0]);
        if (state != NULL)
            OHAbility_SetSavedState(state);
        free(state);
    }
    oh_dispatch_plugin_lifecycle("ability-create");

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_CREATE;
    oh_post_main_event(env, &event);
    (void)argc;
    (void)args;
    return oh_undefined(env);
}

static napi_value oh_napi_on_ability_destroy(napi_env env, napi_callback_info info) {
    (void)info;
    oh_dispatch_plugin_lifecycle("ability-destroy");
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_DESTROY;
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

/*
 * ArkTS calls onAbilitySaveState() synchronously while building the saved-state
 * map, so this must not block or wait for the application thread. It returns
 * the saved-state slot that business writes at any time via
 * OHAbility_SetSavedState(); an empty string is returned when nothing was saved
 * yet. The SAVE_STATE app event is informational only.
 */
static napi_value oh_napi_on_ability_save_state(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SAVE_STATE;
    oh_post_main_event(env, &event);

    oh_state_lock();
    const char *state = g_oh_state.saved_state != NULL ? g_oh_state.saved_state : "";
    napi_value result;
    napi_create_string_utf8(env, state, NAPI_AUTO_LENGTH, &result);
    oh_state_unlock();
    return result;
}

/* Stage event mapping — mirrors crates/ability/src/stage/event.rs. */
static OHAbility_EventKind oh_stage_event_kind(int32_t event_type) {
    switch (event_type) {
    case 1: /* SHOWN */
        return OH_ABILITY_EVENT_START;
    case 2: /* ACTIVE */
        return OH_ABILITY_EVENT_GAINED_FOCUS;
    case 3: /* INACTIVE */
        return OH_ABILITY_EVENT_LOST_FOCUS;
    case 4: /* HIDDEN */
        return OH_ABILITY_EVENT_STOP;
    case 5: /* RESUMED */
        return OH_ABILITY_EVENT_RESUME;
    case 6: /* PAUSED */
        return OH_ABILITY_EVENT_PAUSE;
    default:
        return OH_ABILITY_EVENT_WINDOW_CREATE; /* unreachable; keeps the switch
                                                  exhaustive */
    }
}

static napi_value oh_napi_on_window_stage_event(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    int32_t event_type = 0;
    if (argc >= 1) {
        napi_get_value_int32(env, args[0], &event_type);
    }

    oh_plugins_dispatch_lifecycle("window-stage-event", event_type, 0);

    OHAbility_Event event = {0};
    event.kind = oh_stage_event_kind(event_type);
    char *saved = NULL;
    if (event.kind == OH_ABILITY_EVENT_RESUME) {
        saved = OHAbility_CopySavedState();
        event.data.resume.saved_state = saved;
    }
    if (event_type >= 1 && event_type <= 6)
        oh_post_main_event(env, &event);
    free(saved);
    return oh_undefined(env);
}

static napi_value oh_napi_on_window_size_change(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_WINDOW_RESIZE;
    if (argc >= 1) {
        napi_value window_id;
        if (napi_get_named_property(env, args[0], "windowId", &window_id) == napi_ok)
            napi_get_value_uint32(env, window_id, &event.window_id);
        napi_value value;
        napi_get_named_property(env, args[0], "width", &value);
        napi_get_value_int32(env, value, &event.data.window_resize.size.width);
        napi_get_named_property(env, args[0], "height", &value);
        napi_get_value_int32(env, value, &event.data.window_resize.size.height);
    }
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

static napi_value oh_napi_on_window_rect_change(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_CONTENT_RECT_CHANGE;
    if (argc >= 1) {
        napi_value window_id;
        if (napi_get_named_property(env, args[0], "windowId", &window_id) == napi_ok)
            napi_get_value_uint32(env, window_id, &event.window_id);
        napi_value reason_value = NULL;
        napi_get_named_property(env, args[0], "reason", &reason_value);
        int32_t reason = 0;
        napi_get_value_int32(env, reason_value, &reason);
        event.data.content_rect.reason = (OHAbility_RectChangeReason)reason;

        napi_value rect = NULL;
        napi_get_named_property(env, args[0], "rect", &rect);
        oh_parse_rect(env, rect, &event.data.content_rect.rect);

        /* Keep the framework snapshot (OHAbility_GetWindowRect) in sync. */
        oh_state_lock();
        if (event.window_id == 0) {
            g_oh_state.window_rect = event.data.content_rect.rect;
        } else {
            OHAbility_WindowMount *mount = oh_window_mount_locked(event.window_id, true);
            if (mount)
                mount->window_rect = event.data.content_rect.rect;
        }
        oh_state_unlock();
    }
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

static napi_value oh_parse_avoid_area(napi_env env, napi_value area, OHAbility_AvoidArea *out) {
    napi_value value;
    napi_get_named_property(env, area, "visible", &value);
    napi_get_value_bool(env, value, &out->visible);
    napi_get_named_property(env, area, "leftRect", &value);
    oh_parse_rect(env, value, &out->left_rect);
    napi_get_named_property(env, area, "topRect", &value);
    oh_parse_rect(env, value, &out->top_rect);
    napi_get_named_property(env, area, "rightRect", &value);
    oh_parse_rect(env, value, &out->right_rect);
    napi_get_named_property(env, area, "bottomRect", &value);
    oh_parse_rect(env, value, &out->bottom_rect);
    return oh_undefined(env);
}

static napi_value oh_napi_on_avoid_area_change(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_AVOID_AREA_CHANGE;
    if (argc >= 1) {
        napi_value window_id;
        if (napi_get_named_property(env, args[0], "windowId", &window_id) == napi_ok)
            napi_get_value_uint32(env, window_id, &event.window_id);
        napi_value type_value = NULL;
        napi_get_named_property(env, args[0], "type", &type_value);
        napi_get_value_int32(env, type_value, (int32_t *)&event.data.avoid_area.type);
        napi_value area = NULL;
        napi_get_named_property(env, args[0], "area", &area);
        oh_parse_avoid_area(env, area, &event.data.avoid_area.area);

        /* Keep the framework snapshot (OHAbility_GetAvoidArea) in sync. */
        int32_t type = (int32_t)event.data.avoid_area.type;
        if (event.window_id == 0 && type >= 0 && type < 5) {
            oh_state_lock();
            g_oh_state.avoid_areas[type] = event.data.avoid_area.area;
            g_oh_state.avoid_area_present[type] = 1;
            oh_state_unlock();
        }
    }
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

static napi_value oh_want_event(napi_env env, napi_callback_info info, OHAbility_EventKind kind) {
    size_t argc = 1;
    napi_value arg = NULL, value;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    if (argc == 0)
        return oh_undefined(env);
    OHAbility_Event event = {.kind = kind};
    char *uri = NULL, *parameters = NULL;
    if (napi_get_named_property(env, arg, "uri", &value) == napi_ok)
        uri = oh_napi_get_string(env, value);
    if (napi_get_named_property(env, arg, "parametersJson", &value) == napi_ok)
        parameters = oh_napi_get_string(env, value);
    if (napi_get_named_property(env, arg, "isContinuation", &value) == napi_ok)
        napi_get_value_bool(env, value, &event.data.want.is_continuation);
    event.data.want.uri = uri;
    event.data.want.parameters_json = parameters;
    oh_state_lock();
    if (kind == OH_ABILITY_EVENT_CREATE_WITH_WANT) {
        free(g_oh_state.initial_want_uri);
        g_oh_state.initial_want_uri = oh_strdup(uri);
    }
    free(g_oh_state.want_parameters);
    g_oh_state.want_parameters = oh_strdup(parameters);
    g_oh_state.is_continuation = event.data.want.is_continuation;
    free(g_oh_state.continuation_data);
    g_oh_state.continuation_data = event.data.want.is_continuation ? oh_strdup(parameters) : NULL;
    oh_state_unlock();
    oh_post_main_event(env, &event);
    free(uri);
    free(parameters);
    return oh_undefined(env);
}

static napi_value oh_napi_on_create_with_want(napi_env env, napi_callback_info info) {
    return oh_want_event(env, info, OH_ABILITY_EVENT_CREATE_WITH_WANT);
}
static napi_value oh_napi_on_new_want(napi_env env, napi_callback_info info) {
    return oh_want_event(env, info, OH_ABILITY_EVENT_NEW_WANT);
}
static napi_value oh_napi_on_window_focus_change(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg = NULL, value;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    if (argc == 0)
        return oh_undefined(env);
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_WINDOW_FOCUS_CHANGE};
    if (napi_get_named_property(env, arg, "windowId", &value) == napi_ok)
        napi_get_value_uint32(env, value, &event.data.window_focus.window_id);
    event.window_id = event.data.window_focus.window_id;
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_set_window_id(event.data.window_focus.window_id);
#endif
    if (napi_get_named_property(env, arg, "focused", &value) == napi_ok)
        napi_get_value_bool(env, value, &event.data.window_focus.focused);
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

/* ------------------------------------------------------------------ */
/* keyboardEventCallback                                               */
/* ------------------------------------------------------------------ */

static napi_value oh_napi_on_keyboard_height_change(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value args[1] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);

    int32_t height = 0;
    if (argc >= 1) {
        napi_get_value_int32(env, args[0], &height);
    }

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_KEYBOARD_HEIGHT_CHANGE;
    event.data.keyboard_height.height = height;
    oh_post_main_event(env, &event);
    return oh_undefined(env);
}

/* ------------------------------------------------------------------ */
/* init export                                                         */
/* ------------------------------------------------------------------ */

typedef struct OHAbility_CallbackEntry {
    const char *name;
    napi_callback callback;
} OHAbility_CallbackEntry;

static const OHAbility_CallbackEntry ENVIRONMENT_CALLBACKS[] = {
    {"onConfigurationUpdated", oh_napi_on_configuration_updated},
    {"onMemoryLevel", oh_napi_on_memory_level},
};

static const OHAbility_CallbackEntry WINDOW_STAGE_CALLBACKS[] = {
    {"onWindowStageCreate", oh_napi_on_window_stage_create},
    {"onWindowStageDestroy", oh_napi_on_window_stage_destroy},
    {"onAbilityCreate", oh_napi_on_ability_create},
    {"onAbilityCreateWithWant", oh_napi_on_create_with_want},
    {"onNewWant", oh_napi_on_new_want},
    {"onWindowFocusChange", oh_napi_on_window_focus_change},
    {"onAbilityDestroy", oh_napi_on_ability_destroy},
    {"onAbilitySaveState", oh_napi_on_ability_save_state},
    {"onWindowStageEvent", oh_napi_on_window_stage_event},
    {"onWindowSizeChange", oh_napi_on_window_size_change},
    {"onWindowRectChange", oh_napi_on_window_rect_change},
    {"onAvoidAreaChange", oh_napi_on_avoid_area_change},
};

static const OHAbility_CallbackEntry KEYBOARD_CALLBACKS[] = {
    {"onKeyboardHeightChange", oh_napi_on_keyboard_height_change},
};

static napi_value oh_attach_callback_group(napi_env env, const OHAbility_CallbackEntry *table,
                                           size_t count) {
    napi_value group;
    napi_create_object(env, &group);

    for (size_t i = 0; i < count; i++) {
        napi_value fn;
        napi_create_function(env, table[i].name, NAPI_AUTO_LENGTH, table[i].callback, NULL, &fn);
        napi_set_named_property(env, group, table[i].name, fn);
    }

    return group;
}

napi_value oh_napi_init(napi_env env, napi_callback_info info) {
    size_t argc = 3;
    napi_value args[3] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);
    char *owner = argc >= 2 ? oh_napi_get_string(env, args[1]) : NULL;
    if (owner == NULL || owner[0] == '\0') {
        free(owner);
        napi_throw_error(env, "oh_ability/owner",
                         "init requires (bindings, bridgeOwner, context?)");
        return NULL;
    }
    oh_state_lock();
    int active = g_oh_state.bridge_owner != NULL;
    oh_state_unlock();
    if (active) {
        free(owner);
        napi_throw_error(env, "oh_ability/owner", "module already belongs to an active session");
        return NULL;
    }
    oh_state_lock();
    g_oh_state.bridge_owner = owner;
    g_oh_state.session_generation++;
    g_oh_state.quit_requested = 0;
    oh_state_unlock();
    if (oh_bindings_replace(env, args[0]) != OH_ABILITY_ERROR_OK) {
        oh_session_dispose();
        napi_throw_error(env, "oh_ability/bindings", "invalid bridge bindings");
        return NULL;
    }

    /* Parse AbilityInitContext (optional; all fields may be absent). */
    if (argc >= 3) {
        napi_value value;
        if (napi_get_named_property(env, args[2], "basePath", &value) == napi_ok) {
            napi_valuetype type;
            napi_typeof(env, value, &type);
            if (type == napi_string) {
                char *base_path = oh_napi_get_string(env, value);
                oh_state_lock();
                g_oh_state.base_path = base_path;
                oh_state_unlock();
            }
        }
        if (napi_get_named_property(env, args[2], "prefPath", &value) == napi_ok) {
            napi_valuetype type;
            napi_typeof(env, value, &type);
            if (type == napi_string) {
                char *pref_path = oh_napi_get_string(env, value);
                oh_state_lock();
                g_oh_state.pref_path = pref_path;
                oh_state_unlock();
            }
        }
        if (napi_get_named_property(env, args[2], "preferredLocales", &value) == napi_ok) {
            napi_valuetype type;
            napi_typeof(env, value, &type);
            if (type == napi_string) {
                char *locales = oh_napi_get_string(env, value);
                oh_state_lock();
                g_oh_state.preferred_locales = locales;
                oh_state_unlock();
            }
        }
        if (napi_get_named_property(env, args[2], "moduleName", &value) == napi_ok) {
            napi_valuetype type;
            napi_typeof(env, value, &type);
            if (type == napi_string) {
                char *module_name = oh_napi_get_string(env, value);
                oh_state_lock();
                g_oh_state.module_name = module_name;
                oh_state_unlock();
            }
        }
    }

    /* Assemble ApplicationLifecycle: three callback groups. */
    napi_value lifecycle;
    napi_create_object(env, &lifecycle);
    napi_value declarations = oh_plugins_declarations(env);
    if (declarations == NULL) {
        oh_session_dispose();
        return NULL;
    }
    napi_set_named_property(env, lifecycle, "bridgePlugins", declarations);

    napi_value environment =
        oh_attach_callback_group(env, ENVIRONMENT_CALLBACKS,
                                 sizeof(ENVIRONMENT_CALLBACKS) / sizeof(ENVIRONMENT_CALLBACKS[0]));
    napi_value window_stage = oh_attach_callback_group(env, WINDOW_STAGE_CALLBACKS,
                                                       sizeof(WINDOW_STAGE_CALLBACKS) /
                                                           sizeof(WINDOW_STAGE_CALLBACKS[0]));
    napi_value keyboard = oh_attach_callback_group(
        env, KEYBOARD_CALLBACKS, sizeof(KEYBOARD_CALLBACKS) / sizeof(KEYBOARD_CALLBACKS[0]));

    napi_set_named_property(env, lifecycle, "environmentCallback", environment);
    napi_set_named_property(env, lifecycle, "windowStageEventCallback", window_stage);
    napi_set_named_property(env, lifecycle, "keyboardEventCallback", keyboard);

    OHABILITY_LOG(LOG_INFO, "init: lifecycle object returned to ArkTS");
    return lifecycle;
}
