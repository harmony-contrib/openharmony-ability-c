# Optional C plugins

English | [简体中文](README.zh-CN.md)

All 22 capability crates have C facades: 20 named bridge plugins plus continuation and screenshot helpers. The core `ability/` target imports no concrete plugin. C consumers do not need Rust, Python or a generator.

| Plugin | CMake target suffix | Actions | Context |
|---|---|---:|---|
| accessibility | `plugin_accessibility` | 5 | Ability |
| account | `plugin_account` | 3 | Ability |
| app-control | `plugin_app_control` | 4 | Ability |
| autostart | `plugin_autostart` | 3 | Ability |
| clipboard | `plugin_clipboard` | 10 | Ability |
| continuation | `plugin_continuation` | 0 | native / none |
| deep-link | `plugin_deep_link` | 2 | Ability |
| fault-injection | `plugin_fault_injection` | 4 | native / none |
| files | `plugin_files` | 1 | Ability |
| global-shortcut | `plugin_global_shortcut` | 3 | Ability |
| menu | `plugin_menu` | 4 | UiContext |
| notification | `plugin_notification` | 2 | Ability |
| permission | `plugin_permission` | 1 | Ability |
| process | `plugin_process` | 1 | native / none |
| resource | `plugin_resource` | 0 | Ability |
| screenshot | `plugin_screenshot` | 0 | native / none |
| statusbar | `plugin_statusbar` | 6 | Ability |
| system-state | `plugin_system_state` | 4 | Ability |
| updater | `plugin_updater` | 2 | Ability |
| url | `plugin_url` | 4 | Ability |
| webview | `plugin_webview` | 23 | UiContext |
| window | `plugin_window` | 34 | UiContext |

Targets use the `openharmony::` namespace. `statusbar` links `menu`; `screenshot` links `webview`. Resource links rawfile only when selected; WebView links ohweb only when selected. Continuation has no bridge declaration; screenshot uses the WebView declaration.

```cmake
set(OH_ABILITY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
add_subdirectory(path/to/openharmony-ability-c ability-c)
target_link_libraries(entry PRIVATE openharmony::plugin_permission)
```

Use `OH_ABILITY_PLUGIN_<NAME>` (uppercase, hyphens become underscores) per plugin, or `OH_ABILITY_ALL_PLUGINS=ON` for the full matrix. Examples and all concrete plugins default OFF. The historical demo enables its selected adapters when explicitly requested. Linking a library does not register it: call its `<Plugin>_RegisterPlugin()` before `NativeAbility` invokes `init`. Register linked bridge dependencies explicitly as well (for example Menu alongside Statusbar). The ArkTS Ability lists the corresponding `LazyPlugin` factories; the native registry selects which factories are installed.

```c
#include <oh_ability_permission.h>

static void requested(int status, const OHAbility_PermissionResponsePayload *result,
                      const char *error, void *userdata) {
    if (status != 0) return; /* error is borrowed; cancellation also arrives here */
    /* result is borrowed during this callback. Inspect result->codes. */
}

/* In the native module initializer, before Ability init(): */
/* OHAbility_Permission_RegisterPlugin(NULL, NULL); */

static int request_camera(void) {
    const char *permissions[] = { "ohos.permission.CAMERA" };
    OHAbility_PermissionRequestPayload request = { .permissions = { permissions, 1 } };
    return OHAbility_Permission_Request(&request, NULL, requested, NULL);
}

/* Input arrays/strings may leave scope immediately after Request returns. */
```

Defaults follow the Rust facades: permission 60s, file dialogs/login/prompts 300s, notification publication 120s, and snapshots 60s. A non-NULL options value can override this; timeout_ms=0 selects the host default.

Check the real field spelling in each public header. Every action has its own typed request/response; no runtime string-based generic call is required. Async actions also have a `<Action>Promise(env, request, options)` convenience for an active main-thread N-API callback. App-control provides synchronous main-thread and `FromWorker` variants. Do not block the N-API main thread waiting for a worker bridge call.

## Ownership and errors

- Zero-initialize requests. An optional field uses `has_<field>` plus its native value; false/zero/empty and absent remain distinct. Strings are UTF-8 without embedded NUL. Lists carry typed native pointers and `size_t` lengths. Bytes use numeric N-API arrays, matching Rust `Vec<u8>`.
- Async calls copy requests before returning. On immediate error no completion runs; after OK the completion runs exactly once, including cancellation. Completion errors and response pointers are borrowed until return. Shutdown callbacks must perform native cleanup only.
- `<Type>_Clone` returns a deep, malloc-owned native value; `<Type>_Destroy` frees it. `<Type>_Clear` frees only its nested storage and zeroes an owned stack result. Never Clear/Destroy borrowed inputs or callback results. Clone before retaining a callback result. Clear an existing owned output before reusing it.
- Named reverse handlers receive native data and a typed synchronous responder. Call `reply()` once before the handler returns; its stack context cannot be retained. Clone requests to retain native data. Conservative defaults allow navigation, deny downloads/new windows, and acknowledge notifications. Register application handlers explicitly when admission is required.
- Transport/validation failures use `OHAbility_Error`. A successful transport can contain `accepted=false`, `success=false`, a denied permission or an empty optional value: inspect the typed result. The C layer preserves those platform outcomes.
- Native allocations are bounded to 64 MiB per value tree and 128 structural levels. Integers use the exact JS safe range; non-finite numbers, truncated/narrow integers and embedded NUL are rejected. Missing or null optional values decode as absent. Maps use own enumerable keys and data properties, including a safe `__proto__` key.
- Handlers and userdata must outlive the native module registration, which survives Ability recreation. Re-establish explicit subscriptions/shortcut registrations from the lifecycle hook after recreation as needed. No Env, JS function/object/value or reference is stored in a plugin facade.

## Native facilities

`oh_ability_webview_native.h` provides scheme declarations before engine initialization, per-WebView native protocol handlers, copied native JS proxy declarations, generation-safe controller tag lookup, and optional engine-version lookup. Protocol body/header/stream IO uses the official ArkWeb C SDK types; callbacks run on ArkWeb threads and must be thread-safe. Declarations and userdata have module lifetime so pending native IO cannot access freed callback state.

`oh_ability_resource_native.h` converts ResourceManager inside the live inbound callback. Acquire/Release retain only its native handle; Visit serializes SDK access. An acquired handle remains valid after session disposal until released.

Continuation is synchronous native state, with drain-on-read launch data and a source snapshot read by `readContinueSnapshot`. Application continuation payloads are opaque data, not a plugin dispatch protocol. Deep-link also has synchronous Take helpers. Screenshot delegates to typed WebView capture/pick-color routes.

## Verification and contract maintenance

`scripts/test-plugins.sh --asan` exercises real Node N-API, all generated models/routes/events, copied nested data, rejection, malformed values and teardown/recreation. Platform doubles are used only at SDK boundaries; this is ABI/ownership verification, not a claim that every service is available on an emulator. See [the official-template example](../example/plugins/README.md) and its validation record.

For maintainers, `tools/contract-inventory` reads Rust with `syn`, including nested source modules and explicit N-API field names. `tools/generate-plugins.py` normalizes reviewed helper routes and renders the checked-in headers/schemas/facades. `tools/plugin-contracts.json` is build-time metadata only; it is never sent across the bridge or linked into applications. New or changed contracts require paired Rust/ArkTS changes and regenerated native fixtures.

See [API.md](API.md) for every action and reverse event.

## License

Project-owned code is available under [MIT](../LICENSE-MIT) or [Apache-2.0](../LICENSE-APACHE).
See [third-party notices](../THIRD_PARTY_NOTICES.md) for dependency terms.
