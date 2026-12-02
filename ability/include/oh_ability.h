/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * Pure C framework for hosting business code inside the `@ohos-rs/ability`
 * ArkTS package.
 *
 * The ArkTS host (`NativeAbility` + `DefaultXComponent`) loads one native
 * module per session and drives it through session-scoped N-API exports. This
 * library implements that contract in C99 and exposes an SDL-style application
 * model on top:
 *
 *   1. The business NAPI module calls `OHAbility_RegisterModule()` from its
 * module init.
 *   2. `init(bindings, bridgeOwner, context)` -> the framework returns the
 * lifecycle callback object to ArkTS.
 *   3. `render(slot, renderOwner)` -> the framework mounts the
 *      XComponent, and starts the application thread once a surface exists.
 *   4. The application thread runs `AppInit` once, then `AppEvent`/`AppIterate`
 * in a loop (SDL_AppInit / SDL_AppEvent / SDL_AppIterate / SDL_AppQuit model).
 *
 * Threading rules (non-negotiable):
 *   - N-API values never cross threads and never live in long-lived storage.
 * `OHAbility_ValueBuilder` and `OHAbility_ValueResponder` callbacks run on the
 * ArkTS main thread with a live `napi_env`, except cancellation responders
 * which receive NULL.
 *   - `OHAbility_CallAsync` may be called from any thread; it returns
 * immediately.
 *   - `OHAbility_CallSync` may only be called from inside an N-API callback on
 * the main thread.
 *   - `OHAbility_CallSyncFromWorker` may only be called from a non-main thread;
 * it blocks until the responder (main thread) has consumed the result.
 *   - Events delivered to `AppEvent` own their string fields only for the
 * duration of the call.
 *
 * The library is written in C99 with no C++ ABI dependency.
 */
#ifndef OH_ABILITY_H
#define OH_ABILITY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __has_include
#if __has_include(<arkui/common_type.h>)
#include <arkui/common_type.h>
#else
#include <arkui/native_type.h>
#endif
#else
#include <arkui/native_type.h>
#endif
#include <napi/native_api.h>
#include <native_window/external_window.h>

#include "oh_ability_accessibility_provider.h"
#include "oh_ability_audio.h"
#include "oh_ability_device.h"
#include "oh_ability_drag.h"
#include "oh_ability_error.h"
#include "oh_ability_events.h"
#include "oh_ability_secrets.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OH_ABILITY_VERSION "0.1.0"

/* ------------------------------------------------------------------ */
/* Module glue                                                         */
/* ------------------------------------------------------------------ */

/**
 * Registers the module exports consumed by `@ohos-rs/ability`:
 * `init`, `disposeBridge`, `render`, `disposeRender`, `disposeAllRenders`,
 * `onBackPressIntercept`, `onBridgeSyncEvent`, `onBridgeLifecycle`.
 * Call this once from the business NAPI module init (`napi_register_module_v1`
 * register func). Returns OH_ABILITY_ERROR_OK on success, a negative
 * OHAbility_Error otherwise.
 */
int OHAbility_RegisterModule(napi_env env, napi_value exports);

/* ------------------------------------------------------------------ */
/* Ability init context (valid after init())                           */
/* ------------------------------------------------------------------ */

const char *OHAbility_GetBasePath(void);
const char *OHAbility_GetPrefPath(void);
const char *OHAbility_GetPreferredLocales(void);
const char *OHAbility_GetModuleName(void);

/* ------------------------------------------------------------------ */
/* Application thread (SDL-style entry model)                          */
/* ------------------------------------------------------------------ */

typedef struct OHAbility_AppCallbacks {
    /** Runs once on the application thread before the loop; appstate
     * out-parameter. */
    int (*init)(void **appstate, int argc, char **argv);
    /** Called between events when the queue is idle (may be NULL). */
    void (*iterate)(void *appstate);
    /** Called for each event. Event string fields are freed after this returns.
     */
    void (*event)(void *appstate, const OHAbility_Event *event);
    /** Called once when the loop exits (may be NULL). */
    void (*quit)(void *appstate, int result);
} OHAbility_AppCallbacks;

/**
 * Registers the application callbacks. The thread itself starts automatically
 * when the first XComponent surface is created (surface must exist before
 * rendering). Calling this again while running returns
 * OH_ABILITY_ERROR_DUPLICATE. The loop lasts until session disposal or
 * RequestQuit.
 */
int OHAbility_StartApp(const OHAbility_AppCallbacks *callbacks);

/** Selects a demand-driven loop before StartApp/render. In this mode the
 * application sleeps until an event or Wake and XComponent frame callbacks are
 * not registered. Default false preserves the SDL-style 16 ms idle iteration.
 * Returns DUPLICATE once an application thread or component exists. */
int OHAbility_SetEventDriven(bool enabled);

/** Selects ArkUI texture composition (ARKUI_NODE_XCOMPONENT_TEXTURE) for
 * native XComponent surfaces before render. When enabled, per-pixel
 * transparency composites over ArkUI underlay children (such as embedded
 * WebViews) in Stack Z-order. Default false keeps ARKUI_NODE_XCOMPONENT
 * (independent Surface layer). Returns DUPLICATE once an application thread or
 * component exists. */
int OHAbility_SetSurfaceTexture(bool enabled);

/** Posts an event to the application queue from any thread. String fields are
 * deep-copied. */
int OHAbility_PostEvent(const OHAbility_Event *event);

/**
 * Processes one queued application event on the application thread, blocking
 * until an event arrives or quit is requested. Valid only inside StartApp
 * callbacks on the application thread (for nested waits such as modal popup
 * menus). Returns 1 if an event or idle tick ran, 0 if quit was requested, or
 * a negative OHAbility_Error otherwise.
 */
int OHAbility_StepAppEvent(void);

/** Alternative to StartApp: drain on the module's N-API main thread. Returns 1
 * for an owned event, 0 for an empty queue, or an error. Never mix with app
 * callbacks. Release every successful result with FreeEvent, including events
 * without strings. */
int OHAbility_PollEvent(OHAbility_Event *out);
void OHAbility_FreeEvent(OHAbility_Event *event);

/** Main-thread integration hooks for externally driven renderers. Register
 * before init(). Hooks run outside the framework mutex and must not block on
 * main-thread work. before_render_detach_window releases each window's graphics
 * resources before NodeContent is removed; before_render_detach also runs for
 * the main window. session_disposed runs once after app join, render
 * detach and snapshot cleanup; env is valid only within each callback; cleanup
 * hooks receive NULL during environment teardown and must then release only
 * native resources. The registration survives session recreation. */
typedef struct OHAbility_HostCallbacks {
    void (*before_render_detach)(napi_env env, void *userdata);
    void (*session_disposed)(napi_env env, void *userdata);
    /** Active N-API host callback, before enqueueing. Event fields are borrowed
     * until return. Return true to consume it synchronously, false to retain
     * normal queue delivery. Native input/frame callbacks continue to use the
     * queue. All hooks run outside locks. */
    bool (*main_thread_event)(napi_env env, const OHAbility_Event *event, void *userdata);
    void (*before_render_detach_window)(napi_env env, uint32_t window_id, void *userdata);
    /** UI-thread hook called from OnSurfaceCreated after the native window and
     * content rect snapshots are updated, replacing the default oh_event_post.
     * When set, the host is responsible for posting `event` via
     * OHAbility_PostEvent and may wait briefly for the application thread to
     * commit the initial frame before ArkUI flushes the surface to
     * RenderService. Runs outside framework locks. */
    void (*surface_created)(uint32_t window_id, const OHAbility_Event *event, void *userdata);
} OHAbility_HostCallbacks;
int OHAbility_SetHostCallbacks(const OHAbility_HostCallbacks *callbacks, void *userdata);

/** Asks the application loop to quit; `AppQuit` runs with the given result. */
int OHAbility_RequestQuit(int result);

/** Saved-state slot read by onAbilitySaveState (synchronously) and carried by
 * RESUME events. */
int OHAbility_SetSavedState(const char *state);
/** Caller owns the returned copy and releases it with free(). */
char *OHAbility_CopySavedState(void);

/** Native launch state. Take functions drain the slot and return a malloc-owned
 * string (empty when absent); release with free(). Safe from any thread.
 * Continuation snapshots are opaque application data and are read synchronously
 * by NativeAbility.onContinue. */
char *OHAbility_TakeInitialWantUri(void);
char *OHAbility_TakeWantParameters(void);
bool OHAbility_IsContinuationRestore(void);
char *OHAbility_TakeContinuationData(void);
int OHAbility_SetContinueSnapshot(const char *data);
char *OHAbility_CopyContinueSnapshot(void);

/* Borrowed handle; valid only until render detach. Use on the UI thread. */
ArkUI_NodeHandle OHAbility_GetMountedNode(void);
ArkUI_NodeHandle OHAbility_GetMountedNodeFor(uint32_t window_id);

/** Transfers keyboard focus to this module's currently mounted native surface.
 * UI thread only; use WithMainThread from a worker. Window ID 0 selects the
 * main surface. A detached main surface returns NOT_READY; an absent sub-window
 * returns NOT_FOUND. Requires the public API-15 ArkUI focus operation and
 * returns UNSUPPORTED if unavailable. Positive ArkUI errors are preserved.
 * No node or N-API value is retained, and no window is raised or created. */
int OHAbility_FocusSurface(uint32_t window_id);

typedef struct OHAbility_SubWindowOptions {
    const char *name;
    const char *native_module_name;
    double width;
    double height;
    double x;
    double y;
    bool decorations;
    bool transparent;
    bool has_background_color;
    uint32_t background_color;
    bool show;
    bool focus;
    bool modal;
    bool independent;
} OHAbility_SubWindowOptions;

/** Worker-thread only. Waits for the host's creation Promise; session disposal
 * cancels the wait. Options are copied before dispatch. */
int OHAbility_CreateSubWindow(const OHAbility_SubWindowOptions *options, uint32_t *out_window_id);
/** API 15+. Place the new window on an explicit display. options.x/y are
 * physical pixels relative to that display. Keeps the original options ABI. */
int OHAbility_CreateSubWindowOnDisplay(const OHAbility_SubWindowOptions *options,
                                       uint64_t display_id, uint32_t *out_window_id);

/** Any thread. Returns a referenced window or NULL. Release with
 * OHAbility_ReleaseNativeWindow. A reference protects the object; stop
 * rendering when SURFACE_DESTROYED is delivered. */
OHNativeWindow *OHAbility_AcquireNativeWindow(void);
OHNativeWindow *OHAbility_AcquireNativeWindowFor(uint32_t window_id);
void OHAbility_ReleaseNativeWindow(OHNativeWindow *window);

/** Requests an XComponent frame rate range; applied to the current mount. */
int OHAbility_SetFrameRate(int32_t min, int32_t max, int32_t preferred);

/**
 * Snapshot accessors mirroring the Rust `OpenHarmonyApp` surface. Values are
 * updated by the framework on the ArkTS main thread; read them from the main
 * thread or the application loop. `OHAbility_GetConfiguration` deep-copies
 * strings into the caller's struct. Release the successful snapshot with
 * OHAbility_FreeConfiguration before reusing it.
 */
int OHAbility_GetConfiguration(OHAbility_Configuration *out);
void OHAbility_FreeConfiguration(OHAbility_Configuration *configuration);
/** Returns the OpenHarmony device type ("phone", "tablet", "2in1", "tv",
 * "wearable", "car", "default", or "" when unknown). Static lifetime. */
const char *OHAbility_GetDeviceType(void);
/** Reports whether the device is a desktop/2in1 form factor ("2in1" or "pc"). */
bool OHAbility_IsDesktopDevice(void);
int OHAbility_GetContentRect(OHAbility_Rect *out);
int OHAbility_GetWindowRect(OHAbility_Rect *out);
/** Per-window variants: 0 delegates to the main-window accessor. Unknown
 * sub-window IDs return NOT_FOUND (or NULL for handle accessors). */
int OHAbility_GetContentRectFor(uint32_t window_id, OHAbility_Rect *out);
int OHAbility_GetWindowRectFor(uint32_t window_id, OHAbility_Rect *out);
bool OHAbility_GetAvoidArea(OHAbility_AvoidAreaType type, OHAbility_AvoidArea *out);

/**
 * Capability gates (compile-time, mirroring cargo features / SDL subsystems):
 *   OH_ABILITY_ENABLE_IME      IME support (attached on surface creation,
 * show/hide keyboard) OH_ABILITY_ENABLE_DISPLAY  display density queries
 *   OH_ABILITY_PLUGIN_NODE     built-in ohos.node surface plugin
 * Disabled capabilities are declared away here and their accessors return
 * OH_ABILITY_ERROR_NOT_READY.
 */
#ifdef OH_ABILITY_ENABLE_DISPLAY
/** Display content scale (density); falls back to 1.0 when the display API is
 * unavailable. */
float OHAbility_GetScale(void);
#endif

#ifdef OH_ABILITY_ENABLE_IME
/** Shows / hides the IME keyboard (attached on surface creation). */
int OHAbility_ShowKeyboard(void);
int OHAbility_HideKeyboard(void);
/** Mirrors the Go/native editor for IME queries. UTF-16 units match OHOS.
 * text is copied before return; caret uses physical screen pixels. Call from
 * any thread. Native changes run asynchronously on the N-API main thread. */
typedef struct OHAbility_TextInputState {
    const uint16_t *text;
    size_t length;
    int32_t selection_start, selection_end;
    bool active, multiline, secure;
    double caret_x, caret_y, caret_width, caret_height;
} OHAbility_TextInputState;
int OHAbility_UpdateTextInput(const OHAbility_TextInputState *state);
#endif

/** Wakes the application loop with a user event (Rust
 * OpenHarmonyApp::create_waker). */
int OHAbility_Wake(void);

/* ------------------------------------------------------------------ */
/* Back press                                                          */
/* ------------------------------------------------------------------ */

typedef bool (*OHAbility_BackPressFn)(void *userdata);

/**
 * Registers the interceptor answering the module's `onBackPressIntercept`
 * export. Return true to intercept the system back action. May be called from
 * any thread before the first back press.
 */
int OHAbility_SetBackPressInterceptor(OHAbility_BackPressFn fn, void *userdata);

/* ------------------------------------------------------------------ */
/* C plugins: ArkTS-originated main-thread events + lifecycle          */
/* ------------------------------------------------------------------ */

typedef struct OHAbility_LifecycleEvent {
    /** One of "ability-create", "ability-destroy", "window-stage-create",
     *  "window-stage-destroy", "window-stage-event", "ui-context-ready",
     *  "ui-context-destroy", "configuration-updated", "memory-level",
     * "session-dispose". */
    const char *kind;
    int32_t window_stage_event; /* valid when kind == "window-stage-event" */
    int32_t memory_level;       /* valid when kind == "memory-level" */
} OHAbility_LifecycleEvent;

typedef enum OHAbility_PluginExecution {
    OH_ABILITY_PLUGIN_ASYNC = 0,
    OH_ABILITY_PLUGIN_SYNC_MAIN_THREAD = 1,
} OHAbility_PluginExecution;

typedef enum OHAbility_ContextRequirement {
    OH_ABILITY_CONTEXT_ABILITY = 1u << 0,
    OH_ABILITY_CONTEXT_WINDOW_STAGE = 1u << 1,
    OH_ABILITY_CONTEXT_UI = 1u << 2,
} OHAbility_ContextRequirement;

typedef struct OHAbility_Plugin {
    OHAbility_PluginExecution execution;
    uint32_t required_contexts; /* bitwise OR of OHAbility_ContextRequirement
                                   values */
    /**
     * Handles a synchronous event emitted by an ArkTS plugin through
     * `context.invokeNativeSync(...)`. Runs on the ArkTS main thread inside the
     * active N-API callback; must construct the response value (of
     * `response_type`) and return OH_ABILITY_ERROR_OK, or return an error to
     * throw into ArkTS (fail-closed).
     */
    int (*on_sync_event)(napi_env env, const char *event, const char *request_type,
                         napi_value value, const char *response_type, napi_value *out_response,
                         void *userdata);
    /** Receives lifecycle transitions (see OHAbility_LifecycleEvent). May be
     * NULL. */
    void (*on_lifecycle)(const OHAbility_LifecycleEvent *event, void *userdata);
} OHAbility_Plugin;

/**
 * Registers a C plugin under a stable identifier (e.g. "ohos.webview"). The
 * identifier must match
 * `^[A-Za-z0-9._-]+$`; duplicate registration fails. The descriptor is copied;
 * userdata must outlive the module. Register before init(). on_sync_event may
 * be NULL for outbound-only plugins. Identifiers are at most 127 bytes.
 */
int OHAbility_RegisterPlugin(const char *plugin_id, const OHAbility_Plugin *plugin, void *userdata);

/* ------------------------------------------------------------------ */
/* Bridge calls                                                        */
/* ------------------------------------------------------------------ */

typedef int (*OHAbility_ValueBuilder)(napi_env env, napi_value *out_value, void *data);
typedef void (*OHAbility_ValueResponder)(napi_env env, int status, napi_value value,
                                         const char *error, void *data);

/** Stable named N-API route; no numeric plugin version is carried on the wire.
 */
typedef struct OHAbility_BridgeMethod {
    const char *plugin_id;
    const char *action;
    const char *request_type;
    const char *response_type;
} OHAbility_BridgeMethod;

typedef struct OHAbility_BridgeCall {
    OHAbility_BridgeMethod method;
    OHAbility_ValueBuilder builder; /* NULL builds undefined */
    void *builder_data;
    void (*destroy_builder_data)(void *data); /* optional; async calls only */
    OHAbility_ValueResponder responder;
    void *responder_data;
    uint32_t timeout_ms; /* 0 selects the host default */
} OHAbility_BridgeCall;

/**
 * Any thread. Copies the descriptor and route strings before returning.
 * On OK: transfers builder_data to the transport; the optional destructor runs
 * exactly once after building or cancellation, before the responder. The
 * responder runs exactly once, on the main thread, or with env/value == NULL
 * and CANCELLED during transport shutdown. It owns cleanup of responder_data.
 * No N-API operation is allowed when env == NULL. On error: no
 * callback/destructor runs; the caller retains both data pointers. With no
 * destructor, builder_data is borrowed until the responder. Never retain napi
 * values.
 */
int OHAbility_CallAsync(const OHAbility_BridgeCall *call);

/**
 * Main-thread N-API callback only. Builds the value and invokes the async host
 * immediately, returning its Promise. Builder data is borrowed only until
 * return; caller retains ownership. Invalid calls throw and return NULL. No
 * responder or destructor is involved.
 */
napi_value OHAbility_CallAsyncPromise(napi_env env, const OHAbility_BridgeMethod *method,
                                      OHAbility_ValueBuilder builder, void *builder_data,
                                      uint32_t timeout_ms);

/** Main-thread N-API callback only. Returns the response, or throws and returns
 * NULL. */
napi_value OHAbility_CallSync(napi_env env, const OHAbility_BridgeMethod *method,
                              napi_value request);

/**
 * Worker only; execution runs synchronously on the main thread. Both data
 * pointers are borrowed until return; destroy_builder_data must be NULL. The
 * timeout cancels work that has not started. Once a callback starts, return
 * waits until it finishes, so stack data stays valid. A cancelled/timed-out
 * queued call never invokes the builder or responder later. Check the return
 * code: a responder is only called for work that actually executes.
 */
int OHAbility_CallSyncFromWorker(const OHAbility_BridgeCall *call);

/**
 * Any thread. Exactly one callback after OK: live env/OK on the main thread, or
 * NULL/CANCELLED on shutdown. The callback must release its data, and must not
 * use N-API when env == NULL. On immediate error the caller retains data and no
 * callback runs.
 */
int OHAbility_WithMainThread(void (*fn)(napi_env env, int status, void *data), void *data);

/* ------------------------------------------------------------------ */
/* Built-in ohos.node surface plugin (Rust NodeExt / NodeSurface)      */
/* ------------------------------------------------------------------ */

#ifdef OH_ABILITY_PLUGIN_NODE
/*
 * The `ohos.node` plugin is installed automatically by the ArkTS BridgeHost
 * ahead of business plugins; no C-side plugin registration is required. These
 * facades are outbound-only and compose the session FrameNode tree through
 * opaque handles (FrameNode values never cross N-API). Each call is an
 * `ohos.node` action; responders run on the ArkTS main thread.
 *
 * For `OHAbility_NodeCreateContainer`, the responder receives the opaque handle
 * as a number value (`status == OH_ABILITY_ERROR_OK`). For the other actions
 * the responder receives NULL and `status == OH_ABILITY_ERROR_OK` only when
 * ArkTS acknowledged the operation; a rejected operation arrives as an error
 * (mirrors the Rust `ensure()`).
 */
int OHAbility_NodeCreateContainer(OHAbility_ValueResponder responder, void *responder_data,
                                  uint32_t timeout_ms);
int OHAbility_NodeAppendChild(uint32_t parent_handle, uint32_t child_handle,
                              OHAbility_ValueResponder responder, void *responder_data,
                              uint32_t timeout_ms);
int OHAbility_NodeMountIntoRoot(uint32_t handle, OHAbility_ValueResponder responder,
                                void *responder_data, uint32_t timeout_ms);
int OHAbility_NodeDispose(uint32_t handle, OHAbility_ValueResponder responder, void *responder_data,
                          uint32_t timeout_ms);
#endif /* OH_ABILITY_PLUGIN_NODE */

/* ------------------------------------------------------------------ */
/* Identifier validation (shared with host validation rules)           */
/* ------------------------------------------------------------------ */

/** True when `value` is non-empty and matches ^[A-Za-z0-9._-]+$ (bridge
 * identifier rules). */
bool OHAbility_IsBridgeIdentifier(const char *value);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_H */
