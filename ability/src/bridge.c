/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Session-scoped N-API transport. Only native data enters TSFN queues. */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "oh_state.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define OH_ABILITY_WORKER_TIMEOUT_MS 60000u
#define OH_ABILITY_DEFAULT_TIMEOUT_MS 15000u

typedef struct OHAbility_AsyncRequest {
    OHAbility_BridgeCall call;
    uint64_t generation;
    uintptr_t serial;
    OHAbility_Waiter *waiter;
    struct OHAbility_AsyncRequest *next;
} OHAbility_AsyncRequest;

/* Main-thread-only list. JS callbacks carry an integer token, never a freed request pointer.
 * Disposing a session removes requests immediately; late Promise callbacks become no-ops. */
static OHAbility_AsyncRequest *pending_requests;
static uintptr_t next_request_serial = 1;

static void oh_async_call_js(napi_env, napi_value, void *, void *);
static void oh_worker_sync_call_js(napi_env, napi_value, void *, void *);
static void oh_dispatch_call_js(napi_env, napi_value, void *, void *);

static int method_valid(const OHAbility_BridgeMethod *method) {
    return method != NULL && oh_validate_identifier("plugin id", method->plugin_id) &&
           oh_validate_identifier("action", method->action) &&
           oh_validate_identifier("request type", method->request_type) &&
           oh_validate_identifier("response type", method->response_type);
}

static void request_free(OHAbility_AsyncRequest *req) {
    free((char *)req->call.method.plugin_id);
    free((char *)req->call.method.action);
    free((char *)req->call.method.request_type);
    free((char *)req->call.method.response_type);
    free(req);
}

static OHAbility_AsyncRequest *request_new(const OHAbility_BridgeCall *call) {
    if (call == NULL || !method_valid(&call->method) || call->responder == NULL) {
        return NULL;
    }
    OHAbility_AsyncRequest *req = calloc(1, sizeof(*req));
    if (req == NULL) {
        return NULL;
    }
    req->call = *call;
    req->call.method.plugin_id = oh_strdup(call->method.plugin_id);
    req->call.method.action = oh_strdup(call->method.action);
    req->call.method.request_type = oh_strdup(call->method.request_type);
    req->call.method.response_type = oh_strdup(call->method.response_type);
    if (req->call.method.plugin_id == NULL || req->call.method.action == NULL ||
        req->call.method.request_type == NULL || req->call.method.response_type == NULL) {
        request_free(req);
        return NULL;
    }
    return req;
}

static void destroy_builder(OHAbility_AsyncRequest *req) {
    if (req->call.destroy_builder_data != NULL) {
        req->call.destroy_builder_data(req->call.builder_data);
        req->call.destroy_builder_data = NULL;
    }
}

static void request_complete(OHAbility_AsyncRequest *req, napi_env env, int status,
                             napi_value value, const char *error) {
    destroy_builder(req);
    req->call.responder(env, status, value, error, req->call.responder_data);
    request_free(req);
}

/* Enqueue under the same mutex used to detach bindings. No TSFN pointer escapes that lock. */
static int enqueue_request(OHAbility_AsyncRequest *req, int sync) {
    oh_state_lock();
    napi_threadsafe_function tsfn = sync ? g_oh_state.invoke_sync_tsfn : g_oh_state.invoke_tsfn;
    int rc = OH_ABILITY_ERROR_NOT_READY;
    if (tsfn != NULL && g_oh_state.bindings_valid) {
        req->generation = g_oh_state.session_generation;
        rc = napi_call_threadsafe_function(tsfn, req, napi_tsfn_nonblocking) == napi_ok
                 ? OH_ABILITY_ERROR_OK
                 : OH_ABILITY_ERROR_BRIDGE;
    }
    oh_state_unlock();
    return rc;
}

int oh_bridge_validate_env(napi_env env) {
    oh_state_lock();
    int ok = env != NULL && g_oh_state.bindings_valid && g_oh_state.env == env &&
             pthread_equal(pthread_self(), g_oh_state.bindings_thread);
    oh_state_unlock();
    return ok;
}

static int request_active(const OHAbility_AsyncRequest *req) {
    oh_state_lock();
    int active = g_oh_state.bindings_valid && req->generation == g_oh_state.session_generation;
    oh_state_unlock();
    return active;
}

static int create_tsfn(napi_env env, napi_value fn, const char *name,
                       napi_threadsafe_function_call_js call_js, napi_threadsafe_function *out) {
    napi_value label;
    napi_valuetype type;
    return napi_typeof(env, fn, &type) == napi_ok && type == napi_function &&
           napi_create_string_utf8(env, name, NAPI_AUTO_LENGTH, &label) == napi_ok &&
           napi_create_threadsafe_function(env, fn, NULL, label, 0, 1, NULL, NULL, NULL, call_js,
                                           out) == napi_ok;
}

void oh_bindings_teardown(void) {
    oh_state_lock();
    napi_threadsafe_function invoke = g_oh_state.invoke_tsfn;
    napi_threadsafe_function sync = g_oh_state.invoke_sync_tsfn;
    napi_threadsafe_function dispatch = g_oh_state.dispatch_tsfn;
    napi_ref invoke_ref = g_oh_state.invoke_ref;
    napi_ref sync_ref = g_oh_state.invoke_sync_ref;
    napi_env env = g_oh_state.env;
    g_oh_state.invoke_tsfn = NULL;
    g_oh_state.invoke_sync_tsfn = NULL;
    g_oh_state.dispatch_tsfn = NULL;
    g_oh_state.invoke_ref = NULL;
    g_oh_state.invoke_sync_ref = NULL;
    g_oh_state.bindings_valid = 0;
    oh_state_unlock();
    if (invoke != NULL)
        napi_release_threadsafe_function(invoke, napi_tsfn_abort);
    if (sync != NULL)
        napi_release_threadsafe_function(sync, napi_tsfn_abort);
    if (dispatch != NULL)
        napi_release_threadsafe_function(dispatch, napi_tsfn_abort);
    if (invoke_ref != NULL)
        napi_delete_reference(env, invoke_ref);
    if (sync_ref != NULL)
        napi_delete_reference(env, sync_ref);
    /* User callbacks can re-enter the bridge; bindings are already disconnected. */
    while (pending_requests != NULL) {
        OHAbility_AsyncRequest *req = pending_requests;
        pending_requests = req->next;
        request_complete(req, NULL, OH_ABILITY_ERROR_CANCELLED, NULL, "bridge session disposed");
    }
    oh_waiter_abort_all(OH_ABILITY_ERROR_CANCELLED);
}

int oh_bindings_replace(napi_env env, napi_value bindings) {
    napi_value invoke_fn, sync_fn, dispatch_fn;
    napi_threadsafe_function invoke = NULL, sync = NULL, dispatch = NULL;
    napi_ref invoke_ref = NULL, sync_ref = NULL;
    int ok = napi_get_named_property(env, bindings, "bridgeInvoke", &invoke_fn) == napi_ok &&
             napi_get_named_property(env, bindings, "bridgeInvokeSync", &sync_fn) == napi_ok &&
             napi_get_named_property(env, bindings, "bridgeDispatch", &dispatch_fn) == napi_ok &&
             create_tsfn(env, invoke_fn, "ohAbilityInvoke", oh_async_call_js, &invoke) &&
             create_tsfn(env, sync_fn, "ohAbilitySync", oh_worker_sync_call_js, &sync) &&
             create_tsfn(env, dispatch_fn, "ohAbilityDispatch", oh_dispatch_call_js, &dispatch) &&
             napi_create_reference(env, invoke_fn, 1, &invoke_ref) == napi_ok &&
             napi_create_reference(env, sync_fn, 1, &sync_ref) == napi_ok;
    if (!ok) {
        if (invoke != NULL)
            napi_release_threadsafe_function(invoke, napi_tsfn_abort);
        if (sync != NULL)
            napi_release_threadsafe_function(sync, napi_tsfn_abort);
        if (dispatch != NULL)
            napi_release_threadsafe_function(dispatch, napi_tsfn_abort);
        if (invoke_ref != NULL)
            napi_delete_reference(env, invoke_ref);
        if (sync_ref != NULL)
            napi_delete_reference(env, sync_ref);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    oh_state_lock();
    g_oh_state.invoke_tsfn = invoke;
    g_oh_state.invoke_sync_tsfn = sync;
    g_oh_state.dispatch_tsfn = dispatch;
    g_oh_state.invoke_ref = invoke_ref;
    g_oh_state.invoke_sync_ref = sync_ref;
    g_oh_state.bindings_thread = pthread_self();
    g_oh_state.bindings_valid = 1;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

/* Waiter list owns one reference in addition to the worker and queued completion. */
OHAbility_Waiter *oh_waiter_create(void) {
    OHAbility_Waiter *waiter = calloc(1, sizeof(*waiter));
    if (waiter == NULL)
        return NULL;
    pthread_mutex_init(&waiter->mutex, NULL);
    pthread_cond_init(&waiter->cond, NULL);
    waiter->refs = 3;
    waiter->status = OH_ABILITY_ERROR_TIMEOUT;
    oh_state_lock();
    waiter->next = g_oh_state.waiters;
    g_oh_state.waiters = waiter;
    oh_state_unlock();
    return waiter;
}

void oh_waiter_release(OHAbility_Waiter *waiter) {
    pthread_mutex_lock(&waiter->mutex);
    int destroy = --waiter->refs == 0;
    pthread_mutex_unlock(&waiter->mutex);
    if (destroy) {
        pthread_mutex_destroy(&waiter->mutex);
        pthread_cond_destroy(&waiter->cond);
        free(waiter);
    }
}

static void waiter_unlink(OHAbility_Waiter *waiter) {
    oh_state_lock();
    OHAbility_Waiter **link = &g_oh_state.waiters;
    while (*link != NULL && *link != waiter)
        link = &(*link)->next;
    int found = *link != NULL;
    if (found)
        *link = waiter->next;
    oh_state_unlock();
    if (found)
        oh_waiter_release(waiter);
}

void oh_waiter_signal(OHAbility_Waiter *waiter, int status) {
    pthread_mutex_lock(&waiter->mutex);
    if (!waiter->done) {
        waiter->done = 1;
        waiter->status = status;
        pthread_cond_signal(&waiter->cond);
    }
    pthread_mutex_unlock(&waiter->mutex);
}

void oh_waiter_abort_all(int status) {
    oh_state_lock();
    OHAbility_Waiter *waiter = g_oh_state.waiters;
    g_oh_state.waiters = NULL;
    oh_state_unlock();
    while (waiter != NULL) {
        OHAbility_Waiter *next = waiter->next;
        oh_waiter_signal(waiter, status);
        oh_waiter_release(waiter); /* list reference pins each item during iteration */
        waiter = next;
    }
}

void oh_waiter_wait(OHAbility_Waiter *waiter, uint32_t timeout_ms) {
    struct timespec deadline;
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += timeout_ms / 1000;
    deadline.tv_nsec += (timeout_ms % 1000) * 1000000L;
    if (deadline.tv_nsec >= 1000000000L) {
        deadline.tv_sec++;
        deadline.tv_nsec -= 1000000000L;
    }
    pthread_mutex_lock(&waiter->mutex);
    while (!waiter->done) {
        int rc = pthread_cond_timedwait(&waiter->cond, &waiter->mutex, &deadline);
        if (rc != 0) {
            waiter->done = 1;
            waiter->status = rc == ETIMEDOUT ? OH_ABILITY_ERROR_TIMEOUT : OH_ABILITY_ERROR_BRIDGE;
        }
    }
    pthread_mutex_unlock(&waiter->mutex);
}

static napi_value invoke(napi_env env, napi_value fn, const OHAbility_BridgeMethod *method,
                         napi_value value, int async, uint32_t timeout_ms) {
    napi_value args[6], global, result = NULL;
    if (napi_create_string_utf8(env, method->plugin_id, NAPI_AUTO_LENGTH, &args[0]) != napi_ok ||
        napi_create_string_utf8(env, method->action, NAPI_AUTO_LENGTH, &args[1]) != napi_ok ||
        napi_create_string_utf8(env, method->request_type, NAPI_AUTO_LENGTH, &args[2]) != napi_ok ||
        napi_create_string_utf8(env, method->response_type, NAPI_AUTO_LENGTH, &args[3]) !=
            napi_ok ||
        napi_get_global(env, &global) != napi_ok)
        return NULL;
    args[4] = value;
    if (value == NULL && napi_get_undefined(env, &args[4]) != napi_ok)
        return NULL;
    if (async && napi_create_uint32(env, timeout_ms ? timeout_ms : OH_ABILITY_DEFAULT_TIMEOUT_MS,
                                    &args[5]) != napi_ok)
        return NULL;
    if (napi_call_function(env, global, fn, async ? 6 : 5, args, &result) != napi_ok)
        return NULL;
    return result;
}

/* Clear a JS exception before calling an error responder, which may use N-API itself. */
static void clear_exception(napi_env env) {
    bool pending = false;
    if (env != NULL && napi_is_exception_pending(env, &pending) == napi_ok && pending) {
        napi_value ignored;
        napi_get_and_clear_last_exception(env, &ignored);
    }
}

static OHAbility_AsyncRequest *pending_take(uintptr_t serial) {
    OHAbility_AsyncRequest **link = &pending_requests;
    while (*link != NULL && (*link)->serial != serial)
        link = &(*link)->next;
    OHAbility_AsyncRequest *req = *link;
    if (req != NULL)
        *link = req->next;
    return req;
}

static napi_value async_settle(napi_env env, napi_callback_info info, int success) {
    size_t argc = 1;
    napi_value value = NULL;
    void *token = NULL;
    napi_get_cb_info(env, info, &argc, &value, NULL, &token);
    OHAbility_AsyncRequest *req = pending_take((uintptr_t)token);
    if (req == NULL)
        return NULL;
    char *message = NULL;
    if (!success && argc > 0) {
        napi_value text;
        if (napi_coerce_to_string(env, value, &text) == napi_ok)
            message = oh_napi_get_string(env, text);
        clear_exception(env);
    }
    request_complete(req, env, success ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_BRIDGE,
                     success ? value : NULL,
                     success ? NULL : (message ? message : "bridge rejected"));
    free(message);
    return NULL;
}

static napi_value async_resolve(napi_env env, napi_callback_info info) {
    return async_settle(env, info, 1);
}
static napi_value async_reject(napi_env env, napi_callback_info info) {
    return async_settle(env, info, 0);
}

static void oh_async_call_js(napi_env env, napi_value fn, void *context, void *data) {
    (void)context;
    OHAbility_AsyncRequest *req = data;
    if (env == NULL || fn == NULL || !request_active(req)) {
        request_complete(req, NULL, OH_ABILITY_ERROR_CANCELLED, NULL, "bridge call cancelled");
        return;
    }
    napi_value value = NULL;
    int rc = req->call.builder == NULL ? OH_ABILITY_ERROR_OK
                                       : req->call.builder(env, &value, req->call.builder_data);
    destroy_builder(req);
    if (!request_active(req)) {
        request_complete(req, NULL, OH_ABILITY_ERROR_CANCELLED, NULL,
                         "session disposed while building request");
        return;
    }
    napi_value promise = rc == OH_ABILITY_ERROR_OK
                             ? invoke(env, fn, &req->call.method, value, 1, req->call.timeout_ms)
                             : NULL;
    bool is_promise = false;
    napi_value then_fn;
    if (promise == NULL || napi_is_promise(env, promise, &is_promise) != napi_ok || !is_promise ||
        napi_get_named_property(env, promise, "then", &then_fn) != napi_ok) {
        clear_exception(env);
        request_complete(req, env, OH_ABILITY_ERROR_BRIDGE, NULL,
                         "bridgeInvoke failed or returned no Promise");
        return;
    }
    if (next_request_serial == 0) {
        request_complete(req, env, OH_ABILITY_ERROR_BRIDGE, NULL,
                         "bridge request tokens exhausted");
        return;
    }
    uintptr_t serial = next_request_serial++;
    req->serial = serial;
    req->next = pending_requests;
    pending_requests = req;
    napi_value handlers[2], ignored;
    if (napi_create_function(env, "ohAbilityResolve", NAPI_AUTO_LENGTH, async_resolve,
                             (void *)serial, &handlers[0]) != napi_ok ||
        napi_create_function(env, "ohAbilityReject", NAPI_AUTO_LENGTH, async_reject, (void *)serial,
                             &handlers[1]) != napi_ok ||
        napi_call_function(env, promise, then_fn, 2, handlers, &ignored) != napi_ok) {
        clear_exception(env);
        req = pending_take(serial);
        if (req != NULL)
            request_complete(req, env, OH_ABILITY_ERROR_BRIDGE, NULL,
                             "failed to attach Promise handlers");
    }
}

int OHAbility_CallAsync(const OHAbility_BridgeCall *call) {
    if (call == NULL || !method_valid(&call->method) || call->responder == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OHAbility_AsyncRequest *req = request_new(call);
    if (req == NULL)
        return OH_ABILITY_ERROR_BRIDGE;
    int rc = enqueue_request(req, 0);
    if (rc != OH_ABILITY_ERROR_OK)
        request_free(req); /* no ownership transfer on rejection */
    return rc;
}

static int validate_main_call(napi_env env) {
    if (oh_bridge_validate_env(env))
        return 1;
    oh_state_lock();
    int on_main = env != NULL && env == g_oh_state.env &&
                  pthread_equal(pthread_self(), g_oh_state.bindings_thread);
    oh_state_unlock();
    if (on_main)
        napi_throw_error(env, "oh_ability/not_ready", "session bridge is not initialized");
    return 0;
}

napi_value OHAbility_CallAsyncPromise(napi_env env, const OHAbility_BridgeMethod *method,
                                      OHAbility_ValueBuilder builder, void *data,
                                      uint32_t timeout_ms) {
    if (!validate_main_call(env))
        return NULL; /* do not touch a foreign thread's env */
    if (!method_valid(method)) {
        napi_throw_error(env, "oh_ability/identifier", "invalid bridge method");
        return NULL;
    }
    napi_value value = NULL, fn;
    if (builder != NULL && builder(env, &value, data) != OH_ABILITY_ERROR_OK) {
        bool pending = false;
        napi_is_exception_pending(env, &pending);
        if (!pending)
            napi_throw_error(env, "oh_ability/builder", "request builder failed");
        return NULL;
    }
    if (napi_get_reference_value(env, g_oh_state.invoke_ref, &fn) != napi_ok)
        return NULL;
    return invoke(env, fn, method, value, 1, timeout_ms);
}

napi_value OHAbility_CallSync(napi_env env, const OHAbility_BridgeMethod *method,
                              napi_value request) {
    if (!validate_main_call(env))
        return NULL;
    if (!method_valid(method)) {
        napi_throw_error(env, "oh_ability/identifier", "invalid bridge method");
        return NULL;
    }
    napi_value fn;
    if (napi_get_reference_value(env, g_oh_state.invoke_sync_ref, &fn) != napi_ok)
        return NULL;
    return invoke(env, fn, method, request, 0, 0);
}

static void oh_worker_sync_call_js(napi_env env, napi_value fn, void *context, void *data) {
    (void)context;
    OHAbility_AsyncRequest *req = data;
    OHAbility_Waiter *waiter = req->waiter;
    /* The worker cannot return (and release borrowed data) while user code runs. */
    pthread_mutex_lock(&waiter->mutex);
    if (!waiter->done) {
        int status = OH_ABILITY_ERROR_CANCELLED;
        if (env != NULL && fn != NULL && request_active(req)) {
            napi_value value = NULL;
            status = req->call.builder == NULL
                         ? OH_ABILITY_ERROR_OK
                         : req->call.builder(env, &value, req->call.builder_data);
            napi_value result = status == OH_ABILITY_ERROR_OK
                                    ? invoke(env, fn, &req->call.method, value, 0, 0)
                                    : NULL;
            status = result != NULL ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_BRIDGE;
            if (status != OH_ABILITY_ERROR_OK)
                clear_exception(env);
            req->call.responder(env, status, result, status == 0 ? NULL : "sync bridge failed",
                                req->call.responder_data);
        }
        waiter->done = 1;
        waiter->status = status;
        pthread_cond_signal(&waiter->cond);
    }
    pthread_mutex_unlock(&waiter->mutex);
    oh_waiter_release(waiter);
    request_free(req);
}

int OHAbility_CallSyncFromWorker(const OHAbility_BridgeCall *call) {
    if (call == NULL || !method_valid(&call->method) || call->responder == NULL ||
        call->destroy_builder_data != NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    oh_state_lock();
    int on_main =
        g_oh_state.cleanup_registered && pthread_equal(pthread_self(), g_oh_state.bindings_thread);
    oh_state_unlock();
    if (on_main)
        return OH_ABILITY_ERROR_MAIN_THREAD;
    OHAbility_AsyncRequest *req = request_new(call);
    if (req == NULL)
        return OH_ABILITY_ERROR_BRIDGE;
    OHAbility_Waiter *waiter = oh_waiter_create();
    if (waiter == NULL) {
        request_free(req);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    req->waiter = waiter;
    int rc = enqueue_request(req, 1);
    if (rc != OH_ABILITY_ERROR_OK) {
        request_free(req);
        oh_waiter_release(waiter); /* unused completion */
    } else {
        oh_waiter_wait(waiter, call->timeout_ms ? call->timeout_ms : OH_ABILITY_WORKER_TIMEOUT_MS);
        pthread_mutex_lock(&waiter->mutex);
        rc = waiter->status;
        pthread_mutex_unlock(&waiter->mutex);
    }
    waiter_unlink(waiter);
    oh_waiter_release(waiter); /* worker */
    return rc;
}

typedef struct OHAbility_MainThreadTask {
    void (*fn)(napi_env, int, void *);
    void *data;
    uint64_t generation;
} OHAbility_MainThreadTask;

static void oh_dispatch_call_js(napi_env env, napi_value fn, void *context, void *data) {
    (void)fn;
    (void)context;
    OHAbility_MainThreadTask *task = data;
    oh_state_lock();
    int active = g_oh_state.bindings_valid && task->generation == g_oh_state.session_generation;
    oh_state_unlock();
    task->fn(active ? env : NULL,
             env != NULL && active ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_CANCELLED, task->data);
    free(task);
}

int OHAbility_WithMainThread(void (*fn)(napi_env, int, void *), void *data) {
    if (fn == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OHAbility_MainThreadTask *task = malloc(sizeof(*task));
    if (task == NULL)
        return OH_ABILITY_ERROR_BRIDGE;
    task->fn = fn;
    task->data = data;
    oh_state_lock();
    task->generation = g_oh_state.session_generation;
    int rc = OH_ABILITY_ERROR_NOT_READY;
    if (g_oh_state.bindings_valid && g_oh_state.dispatch_tsfn != NULL) {
        rc = napi_call_threadsafe_function(g_oh_state.dispatch_tsfn, task, napi_tsfn_nonblocking) ==
                     napi_ok
                 ? OH_ABILITY_ERROR_OK
                 : OH_ABILITY_ERROR_BRIDGE;
    }
    oh_state_unlock();
    if (rc != OH_ABILITY_ERROR_OK)
        free(task);
    return rc;
}
