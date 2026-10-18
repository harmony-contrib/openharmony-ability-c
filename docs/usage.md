# Using OpenHarmony Ability C

English | [简体中文](usage.zh-CN.md) · [README](../README.md)

## 1. Prepare the host project

Create a **Native C++** project using the DevEco official template, or start with
[the plugin example](../example/plugins/README.md). Keep application C/C++ sources under
`entry/src/main/cpp`. Add this repository with CMake; keep the framework in `ability/`.
The examples resolve ArkTS packages from a sibling `openharmony-activity` checkout at the
contract baseline listed in the root README. Building the C libraries themselves does not
require that checkout.

Link only the plugins you need, after the template creates the `entry` target:

```cmake
set(OH_ABILITY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_URL ON CACHE BOOL "" FORCE)
add_subdirectory("/path/to/openharmony-ability-c" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
target_link_libraries(entry PRIVATE openharmony::ability
    openharmony::plugin_permission openharmony::plugin_url)
```

The targets propagate include paths, feature macros and SDK dependencies. Concrete plugins
and examples default OFF. `OH_ABILITY_ALL_PLUGINS=ON` supplies initial defaults; existing
per-plugin cache values take precedence. Statusbar brings in the menu library, and screenshot
brings in WebView. Linking does not register a bridge declaration: register dependencies too.
Continuation has no ArkTS factory; screenshot uses the WebView factory. See the
[plugin catalog](../plugins/README.md) for all 22 selections.

## 2. Register the native module

Keep the template's module descriptor, constructor and existing exports. Add the following
C function to a source file compiled into `entry`, declare it with C linkage in `napi_init.cpp`,
and call it from the existing `Init` callback instead of its final `return exports`:

```c
#include <oh_ability.h>
#include <oh_ability_permission.h>
#include <oh_ability_url.h>

static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = NULL;
    return 0;
}

static void app_event(void *state, const OHAbility_Event *event) {
    (void)state;
    (void)event; /* Handle surface/input/lifecycle events here. */
}

napi_value RegisterAbility(napi_env env, napi_value exports) {
    if (OHAbility_RegisterModule(env, exports) != OH_ABILITY_ERROR_OK ||
        OHAbility_Permission_RegisterPlugin(NULL, NULL) != OH_ABILITY_ERROR_OK ||
        OHAbility_Url_RegisterPlugin(NULL, NULL) != OH_ABILITY_ERROR_OK) {
        napi_throw_error(env, NULL, "Ability registration failed");
        return NULL;
    }
    const OHAbility_AppCallbacks callbacks = {
        .init = app_init,
        .event = app_event,
    };
    if (OHAbility_StartApp(&callbacks) != OH_ABILITY_ERROR_OK) {
        napi_throw_error(env, NULL, "Application callback registration failed");
        return NULL;
    }
    return exports;
}
```

In `napi_init.cpp`, declare `extern "C" napi_value RegisterAbility(napi_env env, napi_value exports);`
and end the existing `Init` callback with `return RegisterAbility(env, exports);`. Add the new C
source to `target_sources(entry PRIVATE ability_entry.c)` if it is named `ability_entry.c`.

`OHAbility_StartApp` registers callbacks; the application thread starts when the first surface
exists. `init` and `event` are required; `iterate` and `quit` are optional. Application callbacks
run on that thread, not the N-API main thread. The idle loop calls `iterate` when supplied;
avoid busy work or blocking shutdown. `quit` must not wait for main-thread work because session
teardown joins the application thread.

Register module exports once per module initialization, then plugins and optional host hooks
before Ability `init`. Plugin registration freezes while the host is active. Descriptors and
handler tables are copied; their native userdata must remain valid for module lifetime.

## 3. Assemble ArkTS

Install `@ohos-rs/ability` and matching plugin HARs into the application's `oh-package.json5`.
For the checked-in plugin example, run from the C repository root:

```bash
ohpm-rs install --prefix "$PWD/example/plugins"
```

This command uses the sibling source workspace. See the peer repository's setup instructions
for installing `ohpm-rs`. A standalone application may instead use matching packaged HARs;
do not mix incompatible action/typeName generations.

Extend `NativeAbility` and merge the selected factories into its registry:

```ts
import { LazyPlugin, NativeAbility } from "@ohos-rs/ability";
import { PermissionPlugin } from "@ohos-rs/ability-plugin-permission";
import { UrlPlugin } from "@ohos-rs/ability-plugin-url";

export default class EntryAbility extends NativeAbility {
  public moduleName: string = "entry";
  public defaultPage: boolean = false;
  public bridgePlugins = [
    new LazyPlugin(() => new PermissionPlugin()),
    new LazyPlugin(() => new UrlPlugin()),
  ];
}
```

With `defaultPage=false`, override the protected `loadWindowStageContent` hook to load your page,
as in the [example Ability](../example/plugins/entry/src/main/ets/entryability/EntryAbility.ets).
Mount `DefaultXComponent({ moduleName: "entry" })` in that page; the module name must match the
N-API descriptor and `libentry.so`. Preserve the base lifecycle chain and call `super` when
adding lifecycle overrides. Do not replace the host's lifecycle or component callbacks.

Each session gets fresh plugin instances. Factory IDs, execution mode and required contexts
must match native declarations exactly; the host validates them. A listed `LazyPlugin` is
instantiated only when the native registry selects it. To reduce HAR packaging too, remove
unneeded factory imports and package dependencies in addition to trimming native targets.
Clipboard and notification factories need application-owned MIME type/scheme configuration;
account, updater and privileged services need their actual platform configuration.

## 4. Make typed calls

Use a plugin header instead of constructing string routes. This example can run on an
application worker after the Ability context is ready. Declare CAMERA permission in the
application manifest before requesting it:

```c
#include <oh_ability_permission.h>
#include <stdio.h>

static void camera_result(int status, const OHAbility_PermissionResponsePayload *result,
                          const char *error, void *userdata) {
    (void)userdata;
    if (status != OH_ABILITY_ERROR_OK) {
        fprintf(stderr, "permission: %s (%d)\n", error ? error : "cancelled", status);
        return;
    }
    if (result->codes.length == 1 && result->codes.data[0] == 0) {
        puts("Camera permission granted");
    } else {
        puts("Camera permission denied or unexpected result");
    }
}

int RequestCamera(void) {
    const char *names[] = { "ohos.permission.CAMERA" };
    const OHAbility_PermissionRequestPayload request = {
        .permissions = { .data = names, .length = 1 },
    };
    return OHAbility_Permission_Request(&request, NULL, camera_result, NULL);
}
```

The async facade deep-copies the request before returning, so stack strings/arrays may leave
scope. An immediate negative return means no completion will run: handle that error and clean
up application-owned callback state. After `OK`, the completion runs exactly once, including
cancellation, on the N-API main thread. Never block that thread. Responses and errors are
borrowed until callback return. A transport success can still contain a denied permission,
`accepted=false` or another negative platform result; inspect it.

Async actions also provide `<Action>Promise(env, request, options)` for an active main-thread
N-API callback. App-control provides synchronous main-thread and `FromWorker` variants. A worker
sync call blocks the worker; never wait for it from the N-API main thread.

Passing `NULL` options chooses facade defaults matching Rust. Passing options with `timeout_ms=0`
explicitly selects the host default, 15 seconds. Permission defaults to 60 seconds; file dialogs,
interactive account login and window prompts to 300 seconds; notification publication to 120
seconds; WebView snapshots/capture/pick-color to 60 seconds. See [API.md](../plugins/API.md).

## 5. Own native data correctly

| Value | Lifetime / cleanup |
| --- | --- |
| Request strings, arrays and structs | Borrowed until call return; async facades copy them |
| Completion result / error | Borrowed during callback; clone to retain |
| `<Type>_Clone` result | Owned deep copy; release with `<Type>_Destroy` |
| Owned stack output | `<Type>_Clear` frees nested fields and zeroes it |
| Configuration snapshot | `OHAbility_FreeConfiguration` before reuse |
| `Copy*` / `Take*` string snapshots | `free()`; Take drains the source slot |
| Acquired native window | `OHAbility_ReleaseNativeWindow` |
| App-event fields | Borrowed only during the event callback |
| Successful `OHAbility_PollEvent` output | Always `OHAbility_FreeEvent` |

Zero-initialize requests. Optional fields have a `has_<field>` flag plus a value, distinguishing
absence from false/zero/empty. Strings are UTF-8 without embedded NUL. Lists carry typed pointers
and lengths. Never Clear/Destroy a borrowed input or callback result. Clear an existing owned
output before reusing it. Worker state may hold cloned native data, never `napi_env`, N-API
values/references, ArkTS objects or JS callbacks. Teardown completions perform native cleanup only.

Reverse-event handlers receive a native request and a typed `reply` callback. Reply exactly once
synchronously before returning; the reply context cannot escape. Clone the request to retain
its native data. Defaults allow navigation, deny downloads/new windows and acknowledge notification
style events. Configure admission handlers explicitly when your application needs them.

## 6. Follow session and graphics lifetimes

The host opens bridge transport before rendering. A component disappearing does not itself
close the bridge session. One module cannot mount two components concurrently; use distinct
modules for separate components/windows. Stale owners cannot detach a replacement mount/session.

Stop rendering on `SURFACE_DESTROYED`; a native-window reference protects the object, not its
surface lifetime. Session disposal cancels calls, stops/joins the application, detaches rendering
and releases session snapshots. Path getter strings are borrowed until session disposal; stop
external readers first. Plugin handlers persist across session recreation; re-establish explicit
subscriptions/shortcut registrations through lifecycle hooks as needed.

External main-thread renderers may use `OHAbility_PollEvent` and `OHAbility_SetHostCallbacks`
instead of `OHAbility_StartApp`. Never mix event-polling mode with the application callback loop.
Release graphics in `before_render_detach`, before NodeContent removes the surface. Hooks run
outside the framework mutex; an environment-teardown hook may receive `env=NULL` and must then
perform native cleanup only. A `main_thread_event` hook returning true consumes that event;
return false to preserve normal queue delivery. See [the SDL adapter](../example/sdl3-ohos/README.md).

ResourceManager conversion occurs inside its live inbound callback. Use native Acquire/Release
leases and Visit to serialize SDK operations; release acquired leases even after session disposal.
Finish rawfile work within Visit. WebView schemes must be declared before engine initialization;
protocol handlers and proxy declarations should be bound before controller creation. For later
additions call `OHAbility_Webview_InstallNativeServices` explicitly and handle its completion.
Native protocol IO runs on ArkWeb threads; keep callbacks thread-safe and userdata valid for
module lifetime. See [native helper headers](../plugins/README.md).

## 7. Build, run and diagnose

The plugin example defaults to all 22 capability libraries. To select them for a **HAP** build,
set `entry/build-profile.json5` → `buildOption.externalNativeOptions.arguments`, for example:

```json5
"arguments": "-DABILITY_EXAMPLE_PLUGINS=permission;url"
```

Use `-DABILITY_EXAMPLE_PLUGINS=` for core-only. This is a selection fragment within the existing
profile, not a replacement profile. `scripts/build.sh --plugins=...` affects only that standalone
native build. Configure local signing in DevEco and build/install `entry`. No signing credentials
are tracked. Both official-template examples use the same bundle ID and replace each other.

| Symptom | Check |
| --- | --- |
| SDK not found | Set `OHOS_SDK_NATIVE` to the directory containing `build/cmake/ohos.toolchain.cmake` |
| Header/target missing | Set plugin options before `add_subdirectory`, then link the public target |
| Plugin declaration rejected | Native registration and ArkTS factory ID/mode/contexts; matching checkout |
| `NOT_READY` | Session and required context ready; plugin registered; surface present if required |
| No completion | Check immediate return; rejection does not schedule a completion |
| Denied/false result | Permission manifest, user decision, device service and application configuration |
| Deadlock during teardown | Worker/main cyclic wait or a `quit` callback waiting for main-thread work |
| Stale plugins after selection | CMake cache, separate HAP arguments and remaining HAR dependencies |
| SDL source mismatch | Use the pinned source revision; patches validate exact markers |

Service coverage and outstanding emulator limitations are recorded in
[plugin validation](../example/plugins/VALIDATION.md) and [SDL validation](../example/sdl3-ohos/VALIDATION.md).
Vulkan rendering and SDL GPU runtime testing remain excluded.
