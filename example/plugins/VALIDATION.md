# Validation record — 2026-10-17

Paired sources: this C branch and the matching structured menu/statusbar contracts in
`openharmony-activity` commit `fc7b5d3`. Toolchain: DevEco Studio 26.0.0.821 SDK; arm64 HarmonyOS 7.0.0.105
emulator at 3120×2080. No Vulkan or SDL GPU rendering test was run.

## Build and native ABI

- All 22 C plugin targets compile for arm64-v8a and x86_64 with warnings treated as errors.
- The complete official-template native module links all selected libraries successfully.
- A `permission,url` selection builds only those two facades and the common contract layer.
- A core-only selection builds no concrete plugin or contract library. The historical C demo
  also builds with its full/default and minimal selections; window/app-control now register
  real public facades instead of reserved placeholders.
- Public headers compile together as C++20; native implementations compile as C99.
- Real Node N-API with ASan passes 187 model deep-copy cases (present/absent optionals), 116
  outbound routes, 26 typed reverse events, malformed values, platform rejection, cancellation
  and session recreation. Resource's additional native-object inbound event is exercised with
  an SDK conversion double and native Acquire/Visit/Release leases across disposal.
- Native state tests cover scheme sealing and conflicts, copied proxy names/method tables,
  idempotent attachment, stale controller removal, and continuation drain/peek semantics.
- The Rust workspace and changed contract tests pass `cargo check`. Native unit executables
  cross-compile, but were not executed successfully: the shell loader cannot access the
  emulator's ArkJS runtime library. Host `cargo test` also cannot link OHOS platform libraries.
  A host link-placeholder experiment does not provide a valid test runtime and is not counted
  as a passing test. Rust unit tests are therefore not reported as passed.
- Both the existing Rust demo HAP and this Native C++ example HAP compile, including the new
  ArkTS menu/statusbar contracts. Existing SDK availability/lint warnings remain.

## Actual emulator observations

Clicking the official Hello World control preserves `add(2, 3) = 5` and runs the C checks.
The installed Ability accepted all 20 bridge declarations, including their execution modes
and required contexts. The checks received these actual outcomes through the typed C facade:

| Capability | Observed result |
|---|---|
| ResourceManager push and native rawfile access | PASS; one raw resource entry |
| Continuation source snapshot | PASS; owned copy; normal launch restore=false |
| Main-thread app-control color mode | PASS; system default restored |
| System state | PASS; thermal=0, one display, 3120×1955 available area, bundle directory |
| Accessibility | PASS; fontScale=1.0; accessibility and touch exploration disabled |
| Deep-link initial/latest queries | PASS; absent on a normal launch |
| URL scheme query | PASS; declared=false for this sample's undeclared query scheme |
| Current window ID / stack | PASS; real current ID returned; no tracked sub-window |
| Autostart query | PASS; disabled |
| Structured menu items | PASS; File/Edit rendered from native arrays |
| Menu reverse callbacks | PASS; menu-open and clicked item `hello` reached typed C handlers |
| Native custom protocol | PASS; `abilityc://index` served HTML on ArkWeb IO thread |
| Native JS proxy | PASS; copied `native.ping` declaration called with one argument |
| Script evaluation | PASS; page title `C Plugins` |
| Screenshot | PASS; PNG 2092×683, 85,060 base64 characters |

Menu regression used actual taps and a virtual mouse. One tap opens File, the next tap on
File closes it. With File open, hover on Edit switches the visible menu without a tap;
clicking Edit then closes it. Clicking an item delivers its typed callback and dismisses the
menu. The same native popup window is reused while hovering. Native menu subwindows take
focus while open and return focus when closed; that SDK focus transition remains. No Ability
or component teardown/recreation was observed during those operations. The premature
hide/reopen race was removed by synchronizing on completed menu disappearance.

The official API documents controlled `isShow` visibility and the subwindow option:
[OpenHarmony menu control](https://github.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-universal-attributes-menu.md).
The installed Huawei SDK additionally documents API20 `ModalMode.NONE` to pass events outside
the menu. Hover switching is application interaction policy, not claimed as a mandated
HarmonyOS design rule. Older ROMs retain their SDK default and were not device-tested here.

## Coverage limits

The complete contract/ownership suite uses platform doubles. It does not establish that every
system service, permission or vendor capability works on this emulator. Account authorization,
store update/download, real cross-device continuation, process restart/terminate, autostart
changes, global shortcut registration, file/permission dialogs, clipboard reads/writes and
notification publication were not automatically triggered in this example. Their complete C
requests/responses and existing ArkTS actions are available; these scenarios require the
appropriate app configuration and explicit user interaction. Multi-module/multi-window plugin
coordination was not covered by this single-module example. No credentials or local signing
material are included in the repository.
