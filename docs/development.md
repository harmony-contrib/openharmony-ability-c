# Developing OpenHarmony Ability C

English | [简体中文](development.zh-CN.md) · [README](../README.md)

## Environment

| Work | Required tools |
| --- | --- |
| Core and checked-in C plugins | OpenHarmony native SDK, CMake, Ninja, Clang, Bash |
| DevEco HAP examples | DevEco Studio, bundled JDK/Hvigor, ArkTS dependencies, local signing |
| Host transport tests | Node.js, host Clang, SDK headers; Python 3 for plugin fixtures |
| Contract regeneration | Rust/Cargo, Python 3, SDK clang-format, matching Rust/ArkTS checkout |
| SDL OHOS example | Python 3 and access to the pinned SDL archive, or a local source override |

macOS with DevEco Studio 26.0.0.821 is the verified host. Do not interpret successful native
cross-compilation as a device-service test. Windows/Linux host workflows are not covered by
the recorded validation. The C core needs CMake 3.16+, the official-template projects 3.20+;
use the bundled toolchain to satisfy upstream SDL requirements too. Example app profiles target
API20. The SDL native adapter is configured for API16+; actual platform services may need newer APIs.

SDK discovery is implemented in [scripts/sdk.sh](../scripts/sdk.sh), in this order:

1. `OHOS_SDK_NATIVE`, pointing directly at the native SDK.
2. `OHOS_SDK`, either the native directory or its immediate parent containing `native/`.
3. macOS installations matching `~/.meat/ide/DevEco-Studio-*.app/Contents/sdk/default/openharmony/native`.

For other installation paths, set the variable explicitly:

```bash
export OHOS_SDK_NATIVE=/path/to/openharmony/native
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
```

Run repository commands from its root. Use the JDK and Hvigor from the same DevEco installation
when building HAPs, or build through the IDE. Signing profiles and credentials stay local.

## Source ownership

```text
ability/include, ability/src     public core ABI; session, bridge, events, rendering
plugins/contract                 shared typed value codecs and call ownership
plugins/<name>/include, src      optional facade and native SDK helpers
example/plugins                 official Native C++ template + optional plugin demonstration
example/sdl3-ohos               official Native C++ template + pinned SDL OHOS backend
example/sdl3                    software-rendering companion example
example/demo_native             historical demo adapters
tests/                          real Node N-API regression suites and platform doubles
tools/                          AST inventory, reviewed contracts and C generation
scripts/                        SDK discovery, build and test entry points
```

Core must not import/link concrete plugins. Plugin-to-plugin dependencies belong to their
CMake targets. The ArkTS host owns platform objects; plugin workers carry only native data.
Keep example implementation directly in `entry/src/main/cpp`, and keep the reusable framework
in `ability/`. Preserve template provenance and mark changes to upstream SDL code.

## Build matrix

```bash
# Historical demo (explicitly enables its adapters):
scripts/build.sh
scripts/build.sh --minimal --build-dir=build/demo-minimal

# Official-template plugin example:
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --arch=x86_64
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only

# SDL examples; skip Vulkan and SDL GPU runtime tests:
scripts/build.sh --example=sdl3-ohos --minimal
scripts/build.sh --example=sdl3 --minimal
```

`--arch` accepts `arm64-v8a` (default), `armeabi-v7a` and `x86_64`; only arm64-v8a/x86_64 are
recorded as verified. Default native outputs are:

| Selection | Output |
| --- | --- |
| `demo_native` | `build/<arch>/example/demo_native/libdemo_native.so` |
| `plugins` | `build/<arch>/plugins/libentry.so` |
| `sdl3-ohos` | `build/<arch>/sdl3-ohos/libentry.so` |
| `sdl3` | `build/<arch>/sdl3/example/sdl3/libsdl3_example.so` |

`--build-dir` overrides the build root. `--install-dir=/path/to/libs/<abi>` explicitly copies
the resulting `.so`; it does not install a HAP. `--plugins=a,b` is only supported for
`--example=plugins`. `--minimal` disables core IME/display/node; it also disables historical
demo adapters, or selects no plugins in the plugin example unless `--plugins` is supplied.
The plugin template itself always disables core IME/display/node. `--sdl-source=/path/to/SDL`
avoids fetching SDL; supply the exact version expected by the chosen SDL example.

For just the library and selected plugins, configure the root directly:

```bash
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
"$SDK_NATIVE/build-tools/cmake/bin/cmake" -S . -B build/library -G Ninja \
  -DCMAKE_MAKE_PROGRAM="$SDK_NATIVE/build-tools/cmake/bin/ninja" \
  -DCMAKE_TOOLCHAIN_FILE="$SDK_NATIVE/build/cmake/ohos.toolchain.cmake" \
  -DOHOS_ARCH=arm64-v8a -DOH_ABILITY_ALL_PLUGINS=ON
"$SDK_NATIVE/build-tools/cmake/bin/cmake" --build build/library --parallel
```

Use a fresh directory to test aggregate defaults. Build full, trimmed and core-only selections
after changing dependency wiring. Check linked platform dependencies when claiming a plugin
has been removed. A HAP build uses its own `externalNativeOptions` and rebuilds from source.

## Maintain named contracts

The peer repository's [plugin development standard](https://github.com/harmony-contrib/openharmony-activity/blob/fc7b5d3/docs/plugin-development-standard.md)
is authoritative for IDs, mode, required contexts, actions, request/response typeNames and
reverse events. Update paired Rust/ArkTS contracts before generating their C facade. Use
new action/typeName identifiers for incompatible changes. Preserve existing legacy wire
spellings such as `silentLogin` and `downloadAndInstall`.

1. Update the matching Rust/ArkTS implementation and named contract declarations together.
2. Run the AST inventory against that checkout; review modes, contexts, optional/nested fields,
   explicit JS field names and both outbound/reverse routes.
3. Update reviewed helper-route/timeout overrides in the generator if needed. Unknown shapes
   must fail generation. Never hand-edit generated headers/facades as the only source of a change.
4. Regenerate and review the checked-in native types/codecs, route metadata and `plugins/API.md`.
5. Add meaningful validation/ownership cases for new shapes. Build the full plugin matrix and
   a trimmed selection, then verify affected platform behavior on a device/emulator.

```bash
mkdir -p build
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
cargo run --manifest-path tools/contract-inventory/Cargo.toml \
  --target-dir build/contract-inventory-target -- ../openharmony-activity \
  > build/contract-inventory-ast.json
python3 tools/generate-plugins.py build/contract-inventory-ast.json \
  --clang-format "$SDK_NATIVE/llvm/bin/clang-format"
python3 tools/generate-plugins.py build/contract-inventory-ast.json \
  --clang-format "$SDK_NATIVE/llvm/bin/clang-format" --check
```

The inventory uses `syn` over source modules, excluding tests. `tools/plugin-contracts.json`
is build-time metadata, never a runtime bridge payload. Consumers compile checked-in C and
never run Rust/Python generation. See [tools documentation](../tools/README.md).

C facade inputs must preserve absent versus present false/zero/empty fields, reject invalid
numbers/UTF-8 NUL, and respect allocation/depth limits. Async payloads are copied before return;
completion runs exactly once after acceptance. Reverse replies stay within the active callback.
Do not retain Env, platform values or callbacks in workers. Native SDK integrations must handle
cancellation, stale generations and repeated session destruction. Public headers remain C99/C++
compatible; errors use `OHAbility_Error` and typed platform outcomes.

## Core transport extension points

Use typed plugin facades for application code. New custom plugins may use the lower-level API
in [oh_ability.h](../ability/include/oh_ability.h):

| API | Contract |
| --- | --- |
| `OHAbility_RegisterPlugin` | Copy native descriptor before host init; exact factory ID/mode/contexts |
| `OHAbility_CallAsync` | Any thread, copies route names; native builder payload only |
| `OHAbility_CallAsyncPromise` | Build in an active main-thread callback; builder data borrowed until return |
| `OHAbility_CallSync` | Active N-API main-thread callback only |
| `OHAbility_CallSyncFromWorker` | Non-main thread, borrows builder/responder contexts until return |
| `OHAbility_WithMainThread` | After acceptance, one callback with live env/OK or NULL/CANCELLED |

For raw `CallAsync`, an immediate error invokes neither destructor nor responder: the caller
retains both contexts. After acceptance, the optional builder destructor runs once after build
or cancellation, before the responder. The responder owns its context cleanup. During environment
teardown it may receive `env=NULL`; do only native cleanup. A late Promise cannot reuse released
contexts. Raw worker-sync builders must have no destructor; if execution has started, return
waits for its callbacks. Timed-out/cancelled queued work never executes later. Check the status
because a skipped callback does not consume its context. Raw async timeout zero selects 15s;
raw worker-sync timeout zero selects 60s.

Host exports are implemented by the framework, not the business module:
`init`, `disposeBridge`, `render`, `disposeRender`, `disposeAllRenders`, `onBridgeSyncEvent`,
`onBridgeLifecycle`, `onBackPressIntercept`, and `readContinueSnapshot`. Keep owner identity checks,
per-module hidden native symbols, bridge availability before rendering and pre-detach cleanup
when evolving the host ABI.

## Verification and contributions

```bash
scripts/test.sh --asan
scripts/test-plugins.sh --asan
git diff --check
```

The suites use real Node N-API and SDK/render doubles. They cover core cancellation/ownership,
worker timeouts, queue backpressure, reentrant lifecycle handlers and session recreation;
plugin tests cover all 187 models, 116 outbound routes, 26 typed reverse routes and a separate
resource native-object event. Native helper tests cover resource leases, controller generations,
scheme sealing, copied JS proxy tables and continuation snapshots. These counts describe the
current baseline, not a promise that every system service ran on the emulator. macOS ASan tests
disable leak detection; do not report them as a leak-sanitizer pass.

For a contract change, run the peer repository's applicable checks as well. OHOS-linked Rust
unit executables cannot normally run on macOS; a cross-build alone is not a passed unit test.
Device validation must report actual results, denials, unavailable capabilities and partial
behavior. Update [plugin](../example/plugins/VALIDATION.md) or [SDL](../example/sdl3-ohos/VALIDATION.md)
records when behavior changes. Do not run Vulkan rendering/SDL GPU tests on the emulator.

Keep changes focused, describe user-visible behavior and validation in commits/PRs, and update
English/Chinese docs together. Public C sources follow the SDK clang-format style; run it on
changed handwritten C/headers. Generated files use the generator's formatter. Keep downloads,
build outputs and signing secrets untracked. Retain upstream copyright/license notices, and
update [third-party notices](../THIRD_PARTY_NOTICES.md) when introducing dependencies/assets.
Project-owned contributions follow `MIT OR Apache-2.0`.

## Native drag, accessibility, secrets and audio

The core exports these APIs through `oh_ability.h`. All four implementations are
pure C. CMake links `udmf`, `pixelmap`, `asset_ndk` and `ohaudio` in addition to the
existing ArkUI dependencies. The installed SDK is the authority for native API
availability; the generic custom-node accessibility accessor requires API 23.

`OHAbility_GetMountedNode()` returns a borrowed node under the state lock. Use it
on the UI thread while the render is mounted. Drag configuration and
`OHAbility_StartDrag()` also run on that thread. Drops start disabled. Enable them
with `OHAbility_SetDropEnabled(true)` and select copy (0) or move (1). Drag input
contains UTF-8 text, newline-separated `file://` URIs, an active pointer ID and an
optional tightly packed RGBA8888 preview. Inputs are copied into native objects;
source resources are retained through completion and reclaimed at the next drag
or render detach. Queued enter/move/leave/drop/end events own their strings;
coordinates are window-relative pixels. Enter/drop attempt UDMF extraction; an
unavailable payload is represented by empty strings. A drop succeeds when its
event can be queued; applications should configure the operation before delivery.

`OHAbility_FocusSurface(window_id)` transfers keyboard focus to the current
native surface on the UI thread; workers can schedule it with
`OHAbility_WithMainThread()`. ID 0 selects the main surface. The operation looks
up the mount when executed, retains no node, and does not raise a window. It
preserves ArkUI focus errors, rejects detached surfaces and wrong-thread calls,
and reports unsupported when the public API-15 focus entry point is unavailable.

`OHAbility_UpdateAccessibilityTree()` atomically replaces an owned snapshot from
any thread, even before mount. Supply a single root with parent `-1`, consistent
child edges, unique nonnegative IDs, screen-pixel bounds and at most 4096 nodes.
IDs must fit signed 32-bit because the installed NDK element setters have that
limit. Invalid updates leave the previous snapshot intact. The provider supports
ID/subtree/text searches, input and accessibility focus, spatial and sequential
focus traversal, cursor queries and queued actions. Text actions carry the text;
cursor actions carry a decimal UTF-16 offset; selection carries `start,end`.
The cursor initially follows the end of the value, and cursor actions update it.
The application updates its snapshot after applying actions. Accessibility focus
is tracked separately from the supplied input-focus flag. The generic provider
accessor accepts custom nodes only; the existing XComponent mount uses
[the XComponent provider fallback](https://github.com/openharmony/docs/blob/master/en/application-dev/ui/ndk-accessibility-xcomponent.md).

Secrets use Asset Kit on OHOS, scoped by an unambiguous service/account alias,
with device-unlocked accessibility and synchronization disabled. Service/account
must be nonempty and total at most 255 UTF-8 bytes; secret values are binary,
1–1024 bytes. `SecretGet` returns an independent allocation freed with `free()`.
Missing entries return `NOT_FOUND`; host storage is a mutex-protected volatile
in-memory table. Stored and temporary secret buffers are wiped before release.

Audio accepts interleaved mono/stereo float PCM and converts it to S16LE in a
bounded, one-second ring. Writes are all-or-nothing (`QUEUE_FULL` means retry);
underruns and nonfinite samples become silence. The renderer callback never
waits for a producer's mutex. Serialize close with writes; closing stops the
renderer before freeing callback storage. `AudioPlaySystemSound` provides three
synthesized cues (notification/warning/error) through the notification audio
route, with one cue active at a time. Host output reports `NOT_READY`.

`tests/native.c` exercises deep event ownership, binary secret replacement and
concurrency, tree ownership/query/action/backpressure, and PCM clipping, wrap and
silence using small NDK output doubles. `scripts/test.sh --asan` adds sanitizer
coverage. Device checks are still required for actual drag gestures, screen-reader
integration, Asset permissions/persistence and audible output.

## 2026-11-15

[Capability additions and runtime boundaries](capability-completion.md).
