/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Real Node N-API transport tests; only the OHOS renderer/platform is stubbed.
 */
#include "oh_state.h"
#include <assert.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

int OH_LOG_Print(LogType type, LogLevel level, unsigned int domain, const char *tag,
                 const char *format, ...) {
    (void)type;
    (void)level;
    (void)domain;
    (void)tag;
    (void)format;
    return 0;
}
int oh_test_window_references;
int32_t OH_NativeWindow_NativeObjectReference(void *object) {
    assert(object != NULL);
    ++oh_test_window_references;
    return 0;
}
int32_t OH_NativeWindow_NativeObjectUnreference(void *object) {
    assert(object != NULL);
    --oh_test_window_references;
    return 0;
}
void oh_xc_dispose_window(uint32_t window_id) {
    oh_state_lock();
    if (window_id == 0) {
        g_oh_state.mounted_node = NULL;
        g_oh_state.mounted_slot = NULL;
        g_oh_state.mounted_component = NULL;
        g_oh_state.native_window = NULL;
        free(g_oh_state.render_owner);
        g_oh_state.render_owner = NULL;
    } else {
        OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
        if (mount) {
            free(mount->render_owner);
            memset(mount, 0, sizeof(*mount));
        }
    }
    oh_state_unlock();
}
void oh_xc_dispose(void) {
    for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
        if (g_oh_state.sub_mounts[i].in_use)
            oh_xc_dispose_window(g_oh_state.sub_mounts[i].window_id);
    }
    oh_xc_dispose_window(0);
}
OH_NativeXComponent *oh_xc_current_component(void) { return NULL; }
void oh_xc_apply_frame_rate(OH_NativeXComponent *component) { (void)component; }
napi_value oh_napi_render(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    return NULL;
}
napi_value oh_napi_render_window(napi_env env, napi_callback_info info) {
    return oh_napi_render(env, info);
}
napi_value oh_napi_set_surface_response_regions(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    return NULL;
}
napi_value oh_napi_dispose_render(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    return NULL;
}
napi_value oh_napi_dispose_all_renders(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    return NULL;
}

#ifdef OH_ABILITY_PLUGIN_TESTS
napi_value plugin_test_init(napi_env env, napi_value exports);
__attribute__((visibility("default"))) napi_value napi_register_module_v1(napi_env env,
                                                                          napi_value exports) {
    return plugin_test_init(env, exports);
}
#else
static int destroyed, responses, cancelled, lifecycle_calls, worker_status, built;
static pthread_t worker_thread;
static int worker_started;
static int session_disposals;
static unsigned immediate_events;
static bool immediate_host_event(napi_env env, const OHAbility_Event *event, void *data) {
    assert(env != NULL && data == (void *)(uintptr_t)73);
    if (event->kind != OH_ABILITY_EVENT_LOW_MEMORY)
        return false;
    /* Getter reentry proves the hook does not hold the state mutex. */
    assert(*OHAbility_GetBasePath() != '\0');
    immediate_events++;
    return true;
}

static void surface_created_hook(uint32_t window_id, const OHAbility_Event *event, void *data) {
    assert(data == (void *)(uintptr_t)73);
    assert(event != NULL && event->window_id == window_id);
    (void)OHAbility_PostEvent(event);
}

static void session_disposed(napi_env env, void *data) {
    assert(data == (void *)(uintptr_t)73);
    if (getenv("OH_ABILITY_TEST_CLEANUP") != NULL) {
        assert(env == NULL);
        fprintf(stderr, "C_ENV_CLEANUP_COMPLETE\n");
    } else {
        assert(env != NULL);
    }
    /* Hooks are reentrant for getters and run after snapshots have been
     * released. */
    assert(strcmp(OHAbility_GetBasePath(), "") == 0);
    oh_state_lock();
    assert(!g_oh_state.app_thread_started && g_oh_state.queue_count == 0);
    oh_state_unlock();
    session_disposals++;
}
static napi_value unref_for_cleanup(napi_env env, napi_callback_info info) {
    (void)info;
    assert(napi_unref_threadsafe_function(env, g_oh_state.invoke_tsfn) == napi_ok);
    assert(napi_unref_threadsafe_function(env, g_oh_state.invoke_sync_tsfn) == napi_ok);
    assert(napi_unref_threadsafe_function(env, g_oh_state.dispatch_tsfn) == napi_ok);
    return NULL;
}
static void *poll_on_worker(void *arg) {
    (void)arg;
    OHAbility_Event event;
    assert(OHAbility_PollEvent(&event) == OH_ABILITY_ERROR_MAIN_THREAD);
    return NULL;
}
static napi_value test_poll(napi_env env, napi_callback_info info) {
    assert(immediate_events != 0);
    (void)env;
    (void)info;
    assert(OHAbility_PollEvent(NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    OHAbility_Event event;
    while (OHAbility_PollEvent(&event) == 1)
        OHAbility_FreeEvent(&event);
    char source[] = "copied text";
    event = (OHAbility_Event){.kind = OH_ABILITY_EVENT_IME_TEXT_INPUT};
    event.data.ime_text_input.text_input.text = source;
    assert(OHAbility_PostEvent(&event) == 0);
    source[0] = 'X';
    assert(OHAbility_PollEvent(&event) == 1);
    assert(strcmp(event.data.ime_text_input.text_input.text, "copied text") == 0);
    OHAbility_FreeEvent(&event);
    OHAbility_FreeEvent(&event);
    assert(OHAbility_PollEvent(&event) == 0);
    char preview[] = "preedit";
    event = (OHAbility_Event){.kind = OH_ABILITY_EVENT_IME_PREEDIT};
    event.data.ime_edit.text = preview;
    event.data.ime_edit.start = 1;
    event.data.ime_edit.end = 3;
    assert(OHAbility_PostEvent(&event) == 0);
    preview[0] = 'X';
    assert(OHAbility_PollEvent(&event) == 1);
    assert(strcmp(event.data.ime_edit.text, "preedit") == 0);
    assert(event.data.ime_edit.start == 1 && event.data.ime_edit.end == 3);
    OHAbility_FreeEvent(&event);
    const uint32_t window_ids[] = {0, 7, UINT32_MAX};
    for (size_t i = 0; i < sizeof(window_ids) / sizeof(window_ids[0]); ++i) {
        event =
            (OHAbility_Event){.kind = OH_ABILITY_EVENT_WINDOW_CLOSED, .window_id = window_ids[i]};
        assert(OHAbility_PostEvent(&event) == OH_ABILITY_ERROR_OK);
        event.window_id = 123;
        assert(OHAbility_PollEvent(&event) == 1);
        assert(event.kind == OH_ABILITY_EVENT_WINDOW_CLOSED && event.window_id == window_ids[i]);
        OHAbility_FreeEvent(&event);
    }
    pthread_t thread;
    assert(pthread_create(&thread, NULL, poll_on_worker, NULL) == 0);
    pthread_join(thread, NULL);
    OHAbility_HostCallbacks hooks = {0};
    assert(OHAbility_SetHostCallbacks(&hooks, NULL) == OH_ABILITY_ERROR_DUPLICATE);
    return NULL;
}

static int build(napi_env env, napi_value *out, void *data) {
    assert(data == (void *)(uintptr_t)42);
    built++;
    return napi_create_string_utf8(env, "request", NAPI_AUTO_LENGTH, out) == napi_ok ? 0 : -5;
}
static void destroy(void *data) {
    assert(data == (void *)(uintptr_t)42);
    destroyed++;
}
static void respond(napi_env env, int status, napi_value value, const char *error, void *data) {
    (void)error;
    (void)data;
    responses++;
    if (status == OH_ABILITY_ERROR_CANCELLED) {
        assert(env == NULL);
        cancelled++;
        return;
    }
    (void)value;
}
static OHAbility_BridgeCall call(void) {
    return (OHAbility_BridgeCall){
        .method = {"test.plugin", "echo", "std.string", "std.string"},
        .builder = build,
        .builder_data = (void *)(uintptr_t)42,
        .destroy_builder_data = destroy,
        .responder = respond,
    };
}
static napi_value send(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_BridgeCall request = call();
    napi_value result;
    int rc = OHAbility_CallAsync(&request);
    napi_create_int32(env, rc, &result);
    return result;
}
static napi_value send_promise(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_BridgeCall request = call();
    return OHAbility_CallAsyncPromise(env, &request.method, build, request.builder_data, 0);
}
static napi_value send_sync(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_BridgeCall request = call();
    return OHAbility_CallSync(env, &request.method, NULL);
}
static void *worker(void *arg) {
    uint32_t timeout = (uint32_t)(uintptr_t)arg;
    /* Both pointers deliberately refer to native-only, borrowed data. */
    OHAbility_BridgeCall request = call();
    request.destroy_builder_data = NULL;
    request.timeout_ms = timeout;
    int rc = OHAbility_CallSyncFromWorker(&request);
    oh_state_lock();
    worker_status = rc;
    oh_state_unlock();
    return NULL;
}
static napi_value start_worker(napi_env env, napi_callback_info info) {
    uint32_t timeout = 1000;
    size_t argc = 1;
    napi_value arg = NULL;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    if (argc)
        napi_get_value_uint32(env, arg, &timeout);
    assert(!worker_started);
    worker_status = 123;
    assert(pthread_create(&worker_thread, NULL, worker, (void *)(uintptr_t)timeout) == 0);
    worker_started = 1;
    return NULL;
}
static napi_value join_worker(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    assert(worker_started);
    pthread_join(worker_thread, NULL);
    worker_started = 0;
    return NULL;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)event;
    (void)data;
    /* Regression: this getter used to deadlock because dispatch held the global
     * mutex. */
    (void)OHAbility_GetModuleName();
    lifecycle_calls++;
}
static napi_value stats(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    napi_create_array(env, &result);
    oh_state_lock();
    int values[] = {destroyed, responses, cancelled, lifecycle_calls, worker_status, built};
    oh_state_unlock();
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        napi_value value;
        napi_create_int32(env, values[i], &value);
        napi_set_element(env, result, i, value);
    }
    return result;
}
static napi_value snapshots(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    OHAbility_SetSavedState("first");
    char *saved = OHAbility_CopySavedState();
    OHAbility_SetSavedState("second");
    assert(strcmp(saved, "first") == 0);
    free(saved);
    OHAbility_Configuration snapshot;
    assert(OHAbility_GetConfiguration(&snapshot) == 0);
    oh_state_lock();
    oh_configuration_free(&g_oh_state.configuration);
    oh_state_unlock();
    assert(strcmp(snapshot.language, "zh-CN") == 0);
    OHAbility_FreeConfiguration(&snapshot);
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_USER};
    oh_state_lock();
    size_t remaining = OHABILITY_QUEUE_CAPACITY - g_oh_state.queue_count;
    oh_state_unlock();
    for (size_t i = 0; i < remaining; i++)
        assert(OHAbility_PostEvent(&event) == 0);
    assert(OHAbility_PostEvent(&event) == OH_ABILITY_ERROR_QUEUE_FULL);
    return NULL;
}
static napi_value on_main_guard(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_BridgeCall request = call();
    request.destroy_builder_data = NULL;
    napi_value result;
    napi_create_int32(env, OHAbility_CallSyncFromWorker(&request), &result);
    return result;
}

#define SUB_WINDOW_WORKERS 4
static struct {
    pthread_t thread;
    bool started;
    int status;
    uint32_t window_id;
} sub_workers[SUB_WINDOW_WORKERS];

static OHAbility_SubWindowOptions sub_window_options(size_t index) {
    return (OHAbility_SubWindowOptions){
        .name = "native-test",
        .native_module_name = "test",
        .width = 640.5,
        .height = 480.25,
        .x = -12.5,
        .y = 34.75,
        .decorations = true,
        .transparent = false,
        .has_background_color = index == 0,
        .background_color = 0xff123456,
        .show = true,
        .focus = false,
        .modal = false,
        .independent = true,
    };
}

static void *sub_window_worker(void *data) {
    size_t index = (size_t)(uintptr_t)data;
    OHAbility_SubWindowOptions options = sub_window_options(index);
    uint32_t window_id = UINT32_MAX;
    int status =
        index == 3 ? OHAbility_CreateSubWindowOnDisplay(&options, UINT64_C(4294967297), &window_id)
                   : OHAbility_CreateSubWindow(&options, &window_id);
    oh_state_lock();
    sub_workers[index].status = status;
    sub_workers[index].window_id = window_id;
    oh_state_unlock();
    return NULL;
}

static napi_value start_sub_window(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg;
    uint32_t index = 0;
    assert(napi_get_cb_info(env, info, &argc, &arg, NULL, NULL) == napi_ok);
    if (argc)
        assert(napi_get_value_uint32(env, arg, &index) == napi_ok);
    assert(index < SUB_WINDOW_WORKERS && !sub_workers[index].started);
    oh_state_lock();
    sub_workers[index].status = 123;
    sub_workers[index].window_id = UINT32_MAX;
    oh_state_unlock();
    assert(pthread_create(&sub_workers[index].thread, NULL, sub_window_worker,
                          (void *)(uintptr_t)index) == 0);
    sub_workers[index].started = true;
    return NULL;
}

static napi_value sub_window_results(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    assert(napi_create_array(env, &result) == napi_ok);
    for (size_t i = 0; i < SUB_WINDOW_WORKERS; ++i) {
        oh_state_lock();
        int status = sub_workers[i].status;
        uint32_t window_id = sub_workers[i].window_id;
        oh_state_unlock();
        napi_value row, value;
        assert(napi_create_array(env, &row) == napi_ok);
        assert(napi_create_int32(env, status, &value) == napi_ok);
        assert(napi_set_element(env, row, 0, value) == napi_ok);
        assert(napi_create_uint32(env, window_id, &value) == napi_ok);
        assert(napi_set_element(env, row, 1, value) == napi_ok);
        assert(napi_set_element(env, result, (uint32_t)i, row) == napi_ok);
    }
    return result;
}

static napi_value join_sub_windows(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    for (size_t i = 0; i < SUB_WINDOW_WORKERS; ++i) {
        if (sub_workers[i].started) {
            oh_state_lock();
            assert(sub_workers[i].status != 123); /* Never block the JS event loop. */
            oh_state_unlock();
            assert(pthread_join(sub_workers[i].thread, NULL) == 0);
            sub_workers[i].started = false;
        }
    }
    return NULL;
}

static napi_value sub_window_main_guard(napi_env env, napi_callback_info info) {
    (void)info;
    OHAbility_SubWindowOptions options = sub_window_options(0);
    uint32_t window_id;
    assert(OHAbility_CreateSubWindow(NULL, &window_id) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_CreateSubWindow(&options, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_CreateSubWindowOnDisplay(&options, UINT64_MAX, &window_id) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    napi_value result;
    assert(napi_create_int32(env, OHAbility_CreateSubWindow(&options, &window_id), &result) ==
           napi_ok);
    return result;
}

static napi_value window_rect(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg;
    uint32_t window_id = 0;
    assert(napi_get_cb_info(env, info, &argc, &arg, NULL, NULL) == napi_ok);
    assert(argc == 1 && napi_get_value_uint32(env, arg, &window_id) == napi_ok);
    OHAbility_Rect rect = {0};
    int status = OHAbility_GetWindowRectFor(window_id, &rect);
    int32_t numbers[] = {status, rect.left, rect.top, rect.width, rect.height};
    napi_value result;
    assert(napi_create_array(env, &result) == napi_ok);
    for (size_t i = 0; i < sizeof(numbers) / sizeof(numbers[0]); ++i) {
        napi_value value;
        assert(napi_create_int32(env, numbers[i], &value) == napi_ok);
        assert(napi_set_element(env, result, (uint32_t)i, value) == napi_ok);
    }
    return result;
}

static napi_value take_window_events(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    assert(napi_create_array(env, &result) == napi_ok);
    OHAbility_Event event;
    uint32_t index = 0;
    int status;
    while ((status = OHAbility_PollEvent(&event)) == 1) {
        const char *kind = NULL;
        switch (event.kind) {
        case OH_ABILITY_EVENT_WINDOW_CLOSED:
            kind = "closed";
            break;
        case OH_ABILITY_EVENT_WINDOW_RESIZE:
            kind = "resize";
            break;
        case OH_ABILITY_EVENT_CONTENT_RECT_CHANGE:
            kind = "rect";
            break;
        case OH_ABILITY_EVENT_AVOID_AREA_CHANGE:
            kind = "avoid";
            break;
        case OH_ABILITY_EVENT_WINDOW_FOCUS_CHANGE:
            kind = "focus";
            assert(event.window_id == event.data.window_focus.window_id);
            break;
        case OH_ABILITY_EVENT_WINDOW_STATUS_CHANGE:
            kind = "status";
            assert(event.window_id == event.data.window_status.window_id);
            break;
        default:
            assert(!"unexpected window event");
        }
        napi_value row, value;
        assert(napi_create_array(env, &row) == napi_ok);
        assert(napi_create_string_utf8(env, kind, NAPI_AUTO_LENGTH, &value) == napi_ok);
        assert(napi_set_element(env, row, 0, value) == napi_ok);
        assert(napi_create_uint32(env, event.window_id, &value) == napi_ok);
        assert(napi_set_element(env, row, 1, value) == napi_ok);
        assert(napi_set_element(env, result, index++, row) == napi_ok);
        OHAbility_FreeEvent(&event);
    }
    assert(status == 0);
    return result;
}

static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = (void *)OHAbility_GetBasePath();
    return 7;
}

static napi_value test_surface_focus(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    extern void oh_test_surface_focus(void);
    oh_test_surface_focus();
    return NULL;
}
static void app_event(void *state, const OHAbility_Event *event) {
    (void)state;
    (void)event;
}
static int app_quits;
static void app_quit(void *state, int result) {
    assert(strcmp(state, "/tmp/test") == 0);
    assert(result == 7);
    app_quits++;
}
static int step_order[4];
static int step_count;
static pthread_mutex_t step_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t step_cond = PTHREAD_COND_INITIALIZER;
static int step_quits;
static int step_quit_result;
static int step_app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = (void *)(uintptr_t)42;
    return 0;
}
static void step_app_event(void *state, const OHAbility_Event *event) {
    assert(state == (void *)(uintptr_t)42);
    if (event->kind != OH_ABILITY_EVENT_USER)
        return;
    int tag = (int)event->window_id;
    assert(step_count < 4);
    step_order[step_count++] = tag;
    if (tag == 1) {
        /* Nested step must dispatch FIFO event 2, then observe quit (0). */
        assert(OHAbility_StepAppEvent() == 1);
        assert(step_count == 2 && step_order[1] == 2);
        assert(OHAbility_RequestQuit(9) == 0);
        assert(OHAbility_StepAppEvent() == 0);
    }
}
static void step_app_quit(void *state, int result) {
    assert(state == (void *)(uintptr_t)42);
    pthread_mutex_lock(&step_lock);
    step_quits++;
    step_quit_result = result;
    pthread_cond_signal(&step_cond);
    pthread_mutex_unlock(&step_lock);
}
static napi_value test_step_app(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    /* Wrong thread must be rejected before an application thread runs. */
    assert(OHAbility_StepAppEvent() == OH_ABILITY_ERROR_MAIN_THREAD);
    step_count = 0;
    pthread_mutex_lock(&step_lock);
    step_quits = 0;
    step_quit_result = 0;
    pthread_mutex_unlock(&step_lock);
    OHAbility_AppCallbacks callbacks = {
        .init = step_app_init, .event = step_app_event, .quit = step_app_quit};
    assert(OHAbility_StartApp(&callbacks) == 0);
    OHAbility_Event first = {.kind = OH_ABILITY_EVENT_USER, .window_id = 1};
    OHAbility_Event second = {.kind = OH_ABILITY_EVENT_USER, .window_id = 2};
    assert(OHAbility_PostEvent(&first) == 0);
    assert(OHAbility_PostEvent(&second) == 0);
    oh_app_maybe_start();
    assert(OHAbility_StepAppEvent() == OH_ABILITY_ERROR_MAIN_THREAD);
    pthread_mutex_lock(&step_lock);
    while (step_quits == 0)
        pthread_cond_wait(&step_cond, &step_lock);
    pthread_mutex_unlock(&step_lock);
    oh_app_join();
    assert(step_count == 2 && step_order[0] == 1 && step_order[1] == 2);
    assert(step_quits == 1 && step_quit_result == 9);
    return NULL;
}

static napi_value test_app(napi_env env, napi_callback_info info) {
    (void)env;
    (void)info;
    OHAbility_AppCallbacks callbacks = {.init = app_init, .event = app_event, .quit = app_quit};
    assert(OHAbility_StartApp(&callbacks) == 0);
    OHAbility_Event polled;
    assert(OHAbility_PollEvent(&polled) == OH_ABILITY_ERROR_DUPLICATE);
    oh_app_maybe_start();
    oh_app_join();
    assert(app_quits > 0);
    return NULL;
}

__attribute__((visibility("default"))) napi_value napi_register_module_v1(napi_env env,
                                                                          napi_value exports) {
    extern void oh_test_native(void);
    oh_test_native();
    assert(OHAbility_RegisterModule(env, exports) == 0);
    const OHAbility_HostCallbacks hooks = {.session_disposed = session_disposed,
                                           .main_thread_event = immediate_host_event,
                                           .surface_created = surface_created_hook};
    assert(OHAbility_SetHostCallbacks(&hooks, (void *)(uintptr_t)73) == 0);
    oh_state_lock();
    assert(g_oh_state.host_callbacks.surface_created == surface_created_hook);
    oh_state_unlock();
    const OHAbility_Plugin plugin = {.execution = OH_ABILITY_PLUGIN_ASYNC,
                                     .required_contexts =
                                         OH_ABILITY_CONTEXT_ABILITY | OH_ABILITY_CONTEXT_UI,
                                     .on_lifecycle = lifecycle};
    assert(OHAbility_RegisterPlugin("test.plugin", &plugin, NULL) == 0);
    assert(OHAbility_RegisterPlugin("test.plugin", &plugin, NULL) == OH_ABILITY_ERROR_DUPLICATE);
    const napi_property_descriptor descriptors[] = {
        {"startSubWindow", NULL, start_sub_window, NULL, NULL, NULL, napi_default, NULL},
        {"subWindowResults", NULL, sub_window_results, NULL, NULL, NULL, napi_default, NULL},
        {"joinSubWindows", NULL, join_sub_windows, NULL, NULL, NULL, napi_default, NULL},
        {"subWindowMainGuard", NULL, sub_window_main_guard, NULL, NULL, NULL, napi_default, NULL},
        {"windowRect", NULL, window_rect, NULL, NULL, NULL, napi_default, NULL},
        {"takeWindowEvents", NULL, take_window_events, NULL, NULL, NULL, napi_default, NULL},
        {"unrefForCleanup", NULL, unref_for_cleanup, NULL, NULL, NULL, napi_default, NULL},
        {"send", NULL, send, NULL, NULL, NULL, napi_default, NULL},
        {"promise", NULL, send_promise, NULL, NULL, NULL, napi_default, NULL},
        {"sync", NULL, send_sync, NULL, NULL, NULL, napi_default, NULL},
        {"stats", NULL, stats, NULL, NULL, NULL, napi_default, NULL},
        {"worker", NULL, start_worker, NULL, NULL, NULL, napi_default, NULL},
        {"joinWorker", NULL, join_worker, NULL, NULL, NULL, napi_default, NULL},
        {"snapshots", NULL, snapshots, NULL, NULL, NULL, napi_default, NULL},
        {"testApp", NULL, test_app, NULL, NULL, NULL, napi_default, NULL},
        {"testStepApp", NULL, test_step_app, NULL, NULL, NULL, napi_default, NULL},
        {"testSurfaceFocus", NULL, test_surface_focus, NULL, NULL, NULL, napi_default, NULL},
        {"testPoll", NULL, test_poll, NULL, NULL, NULL, napi_default, NULL},
        {"mainGuard", NULL, on_main_guard, NULL, NULL, NULL, napi_default, NULL},
    };
    assert(napi_define_properties(env, exports, sizeof(descriptors) / sizeof(descriptors[0]),
                                  descriptors) == napi_ok);
    return exports;
}
#endif
