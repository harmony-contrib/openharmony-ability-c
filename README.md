# openharmony-ability-c

`ability` is a C99 static library implementing the native module contract of
`@ohos-rs/ability`. It uses the same named N-API values, plugin declarations and ArkTS host as
Rust. The application model uses `init / event / iterate / quit` callbacks on a native thread.

The ArkTS runtime remains in [openharmony-activity](https://github.com/harmony-contrib/openharmony-activity).
This repository builds independently of its source tree, Rust toolchain and package manager.
The host contract was verified against upstream main `0ce3b71` on 2026-10-17.

## Session and rendering

Call `OHAbility_RegisterModule(env, exports)` once from the business module's N-API initializer.
Register application callbacks and all plugin descriptors before the host calls `init`.

The host calls these exports:

| Export | Responsibility |
| --- | --- |
| `init(bindings, bridgeOwner, context?)` | Open one Ability session; return lifecycle groups and `bridgePlugins` |
| `disposeBridge(bridgeOwner)` | Cancel transport, stop/join the application, then release session data |
| `render(slot, renderOwner)` | Mount the module's one XComponent into NodeContent |
| `disposeRender(renderOwner)` | Synchronously detach the matching component while NodeContent is alive |
| `disposeAllRenders()` | Release any remaining mount |
| `onBridgeSyncEvent(...)` | Answer a named inbound event in the current N-API callback |
| `onBridgeLifecycle(kind)` | Deliver component lifecycle transitions |
| `onBackPressIntercept()` | Answer the synchronous back decision |

A module belongs to one active session and one mounted component. Concurrent initialization or
mounting fails. Stale owners cannot dispose a replacement session or component. The bridge is
available before rendering and survives a component disappearing/reappearing. A separate
component/window requires a separate native module. Framework symbols have hidden visibility
so separately linked modules do not share their state through ELF symbol interposition.

The application thread starts with the first surface and remains joinable until session disposal,
even when application initialization fails. `quit` completes before session strings are freed.
Application callbacks must return promptly; do not wait for main-thread work in `quit`.

## Plugins and named contracts

```c
static const OHAbility_Plugin permission = {
    .execution = OH_ABILITY_PLUGIN_ASYNC,
    .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
};
OHAbility_RegisterPlugin("ohos.permission", &permission, NULL);
```

Descriptors are copied. `userdata` must remain valid until the module is disposed. An outbound-only
plugin may omit `on_sync_event`. The declaration must exactly match the ArkTS factory's
`id / execution / requires`; there is no numeric plugin version. Registration freezes at `init`.
Lifecycle handlers run outside the state mutex and can call framework getters.

Request and response type names remain stable identifiers, such as
`ohos.permission.PermissionRequest` and `std.string`. Builders create real N-API values and
responders decode them in the current callback. Incompatible contracts need a new action/type
name. See [the host plugin specification](https://github.com/harmony-contrib/openharmony-activity/blob/main/docs/plugin-development-standard.md).

## Bridge ownership and threading

```c
OHAbility_BridgeCall call = {
    .method = {"ohos.permission", "request",
               "ohos.permission.PermissionRequest", "ohos.permission.PermissionResponse"},
    .builder = build_permission_request,
    .builder_data = request_data,
    .destroy_builder_data = destroy_request_data,
    .responder = consume_permission_response,
    .responder_data = response_context,
    .timeout_ms = 15000,
};
int status = OHAbility_CallAsync(&call);
/* On immediate error, the caller must clean up both data pointers. */
```

- `OHAbility_CallAsync` accepts native data from any thread and copies route strings. On success,
  the optional builder destructor runs once after building or cancellation, before the responder.
  The responder runs once and owns its context cleanup. On immediate error, neither callback nor
  destructor runs and ownership stays with the caller. Omit the destructor for borrowed data.
- Shutdown responders receive `CANCELLED` and a NULL `env`; they must only clean up native data.
  A late Promise cannot call the responder again or access its released context.
- `OHAbility_CallAsyncPromise` builds immediately inside a main-thread N-API callback and returns
  the host Promise. Builder data is borrowed only until return; it is never implicitly freed.
- `OHAbility_CallSync` uses a `OHAbility_BridgeMethod` and a request value in the current main-thread
  N-API callback. Errors propagate as JS exceptions. A foreign thread must not supply an env.
- `OHAbility_CallSyncFromWorker` borrows both contexts until return. Its builder destructor must
  be NULL. A queued call that times out or is cancelled never executes callbacks later. If execution
  already started, return waits for the callbacks to finish. Check the returned status; a skipped
  callback does not consume its context.
- `OHAbility_WithMainThread` calls its callback once after acceptance, with live `env / OK` or
  `NULL / CANCELLED`. On immediate rejection no callback runs.

Only native data belongs in worker/queue payloads. N-API values and references stay on the main
thread inside their environment. A zero async timeout selects 15 seconds, matching Rust; the
ArkTS host bounds nonzero timeouts. Worker calls default to 60 seconds.

## Snapshots and events

- Init-context path strings are borrowed until session disposal. Stop external readers before
  disposal; the framework joins its own application thread first.
- `OHAbility_CopySavedState` returns a malloc-owned string; release it with `free`.
- `OHAbility_GetConfiguration` returns a deep copy; release its strings with
  `OHAbility_FreeConfiguration`. Rectangles and avoid areas are copied by value.
- `OHAbility_AcquireNativeWindow` returns a referenced window; pair it with
  `OHAbility_ReleaseNativeWindow`. Stop rendering on `SURFACE_DESTROYED`.
- `OHAbility_PostEvent` deep-copies strings and reports `QUEUE_FULL` when the bounded queue is full.
  Event strings are borrowed only for the duration of the application's event callback.
- The resource manager belongs to the resource plugin, which converts the platform object in its
  inbound N-API callback and releases it on Ability/session destruction. Core does not link rawfile.

## Build and verification

```bash
scripts/build.sh                    # arm64-v8a
scripts/build.sh --arch=x86_64
scripts/build.sh --install-dir=/path/to/demo/entry/libs/arm64-v8a
scripts/test.sh                   # host Node N-API regression suite
scripts/test.sh --asan            # macOS AddressSanitizer verification
```

Set `OHOS_SDK_NATIVE` for host tests or `OHOS_SDK` for builds when automatic DevEco SDK discovery
is unavailable. Tests exercise the real Node N-API transport with OHOS platform/render stubs:
wire argument order, plugin declarations, ownership on rejection/cancellation, reentrant lifecycle
handlers, copied snapshots, queue backpressure, worker timeout and repeated session teardown.
OHOS rendering and platform plugins still require device/emulator verification.

The [optional C plugin libraries](plugins/README.md) cover all 22 Rust capability crates:
20 named bridge plugins plus continuation and screenshot helpers. Each has a public typed
header and `openharmony::plugin_<name>` target. With `OH_ABILITY_BUILD_EXAMPLE=OFF`, concrete
plugins default OFF; select them with `OH_ABILITY_PLUGIN_<NAME>=ON` or build the complete
matrix with `OH_ABILITY_ALL_PLUGINS=ON`. Registration remains explicit before `init()`.
The core never links concrete plugins. `statusbar` depends on `menu`; `screenshot` uses WebView.

The historical C demo retains its own demo adapters. The new
[DevEco Native C++ plugin example](example/plugins/README.md) links the reusable C facades and
selects plugins with `ABILITY_EXAMPLE_PLUGINS`. Build just permission and URL with
`scripts/build.sh --example=plugins --plugins=permission,url`. Its C/C++ sources live directly
in `entry/src/main/cpp`; the framework stays in `ability/`.

Run `scripts/test-plugins.sh --asan` for the complete named-contract and native ownership
regression suite, in addition to the core `scripts/test.sh --asan` checks.

An optional [SDL3 example](example/sdl3/README.md) embeds official SDL 3.4.18 software rendering
and SDL input events in the framework's XComponent. Build it with
`scripts/build.sh --example=sdl3 --minimal`; the accompanying ArkTS page demonstrates touch,
pause, resize and component remounting. SDL is fetched only when this example is selected.

The [official SDL OpenHarmony backend example](example/sdl3-ohos/README.md) uses the DevEco
Native C++ project template and unmodified official SDL callback programs. Its native sources
live in `entry/src/main/cpp`, linking the existing `ability/` library. Build the native module
with `scripts/build.sh --example=sdl3-ohos --minimal`; use DevEco/Hvigor for the HAP.

Externally driven renderers may drain owned events with `OHAbility_PollEvent` on the N-API main
thread, releasing each event with `OHAbility_FreeEvent`. This mode cannot be mixed with
`OHAbility_StartApp`. `OHAbility_SetHostCallbacks` provides a pre-render-detach hook and a
post-session-disposal hook so graphics and platform resources can follow the host lifetime. A
main-thread event hook can consume critical lifecycle events synchronously within their N-API
callback; returning false preserves queue delivery.

## Embed the library

Configure the application with the OHOS CMake toolchain, then link the framework target:

```cmake
set(OH_ABILITY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
add_subdirectory(/path/to/openharmony-ability-c ability-c)
target_link_libraries(your_native_module PRIVATE openharmony::ability)
```

The target supplies public headers, capability definitions and its platform dependencies.
The example is optional; the core has no dependency on the resource or WebView demo plugins.

## Emulator verification

`tests/SmokePage.ets` is a page for the upstream demo host. Temporarily use it as
`demo/entry/src/main/ets/pages/Index.ets`, configure the Ability with only the `demo_native`
module, install this repository's demo `.so`, and assemble/install the HAP. Restore those host
files and its previous `.so` after testing. The log tag is `CSmoke`.

Verified on an arm64 HarmonyOS emulator: string/bytes calls, main-thread and worker sync calls,
resource-manager access, login, custom-scheme WebView loading, bridge calls with the component
hidden, and login/WebView recreation after remount. Both initial and remounted WebViews returned
`run javascript demo`, followed by `C_SMOKE_COMPLETE`.

License: choose MIT or Apache-2.0; see the accompanying license files.
