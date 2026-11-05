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
int32_t OH_NativeWindow_NativeObjectReference(void *object) {
    (void)object;
    return 0;
}
int32_t OH_NativeWindow_NativeObjectUnreference(void *object) {
    (void)object;
    return 0;
}
void oh_xc_dispose(void) {}
OH_NativeXComponent *oh_xc_current_component(void) { return NULL; }
void oh_xc_apply_frame_rate(OH_NativeXComponent *component) { (void)component; }
napi_value oh_napi_render(napi_env env, napi_callback_info info) {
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

static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = (void *)OHAbility_GetBasePath();
    return 7;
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
                                           .main_thread_event = immediate_host_event};
    assert(OHAbility_SetHostCallbacks(&hooks, (void *)(uintptr_t)73) == 0);
    const OHAbility_Plugin plugin = {.execution = OH_ABILITY_PLUGIN_ASYNC,
                                     .required_contexts =
                                         OH_ABILITY_CONTEXT_ABILITY | OH_ABILITY_CONTEXT_UI,
                                     .on_lifecycle = lifecycle};
    assert(OHAbility_RegisterPlugin("test.plugin", &plugin, NULL) == 0);
    assert(OHAbility_RegisterPlugin("test.plugin", &plugin, NULL) == OH_ABILITY_ERROR_DUPLICATE);
    const napi_property_descriptor descriptors[] = {
        {"unrefForCleanup", NULL, unref_for_cleanup, NULL, NULL, NULL, napi_default, NULL},
        {"send", NULL, send, NULL, NULL, NULL, napi_default, NULL},
        {"promise", NULL, send_promise, NULL, NULL, NULL, napi_default, NULL},
        {"sync", NULL, send_sync, NULL, NULL, NULL, napi_default, NULL},
        {"stats", NULL, stats, NULL, NULL, NULL, napi_default, NULL},
        {"worker", NULL, start_worker, NULL, NULL, NULL, napi_default, NULL},
        {"joinWorker", NULL, join_worker, NULL, NULL, NULL, napi_default, NULL},
        {"snapshots", NULL, snapshots, NULL, NULL, NULL, napi_default, NULL},
        {"testApp", NULL, test_app, NULL, NULL, NULL, napi_default, NULL},
        {"testPoll", NULL, test_poll, NULL, NULL, NULL, napi_default, NULL},
        {"mainGuard", NULL, on_main_guard, NULL, NULL, NULL, napi_default, NULL},
    };
    assert(napi_define_properties(env, exports, sizeof(descriptors) / sizeof(descriptors[0]),
                                  descriptors) == napi_ok);
    return exports;
}
#endif
