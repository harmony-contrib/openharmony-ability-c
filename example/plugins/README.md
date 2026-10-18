# Optional C plugin example — DevEco Native C++ template

English | [简体中文](README.zh-CN.md)

This is the official DevEco Native C++ project/module/ability skeleton, rendered from the
bundled DevEco Studio 26.0.0.821 FreeMarker templates. It retains the template's `add(2, 3)`
and Hello World screen. [TEMPLATE-ORIGIN.json](TEMPLATE-ORIGIN.json) records the exact source
files, hashes and original generation parameters. Generation used the bundled FreeMarker
engine, not the IDE wizard. Native integration was added directly to `entry/src/main/cpp`.
The reusable framework remains at repository-root `ability/`; plugin libraries are in `plugins/`.

This example lists every existing plugin factory as a `LazyPlugin`. The native C registry
selects which are instantiated. Twenty bridge declarations cover the 22 capability crates:
continuation is native lifecycle state; screenshot uses the WebView declaration. None of
the C facades uses a JSON dispatch protocol or keeps N-API values in worker state.

## Select and build

Keep `openharmony-activity` next to this repository. The example's workspace resolves
its core/plugin HAR sources from that checkout; use the matching menu/statusbar structured
contract baseline (`fc7b5d3`) listed in the root README. Run from this repository root:

```sh
ohpm-rs install --prefix "$PWD/example/plugins"
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only
```

`ABILITY_EXAMPLE_PLUGINS` is a CMake semicolon-separated selection. Its default includes
all 22 libraries so the full example is easy to review. Dependencies are linked automatically;
the example explicitly registers every selected bridge dependency. The default native module
is `build/arm64-v8a/plugins/libentry.so`. Native-only compilation and the DevEco HAP build use
the same `entry/src/main/cpp/CMakeLists.txt`.

Open `example/plugins` as a project in DevEco, configure local signing, and build/install the
HAP normally. SDK/JDK must point at your installed DevEco toolchain when invoking Hvigor.
Signing material is intentionally absent from the tracked profile. The default template
bundle is `com.ohos.ability_demo`, also used by the SDL template example: installing one
replaces the other test application.

## Run

Click **Hello World**. The original template logs `add(2, 3) = 5`, then C submits typed native
requests and displays their actual outcomes. The checks query resources, system state,
accessibility, initial/latest URI, URI scheme availability, window state and autostart status;
copy a continuation snapshot; set the application color mode back to the system default;
and populate two structured menus. Native callback results are copied to a native text buffer
for the page to display. They never retain an Env or JS object.

When WebView is selected, the example declares `abilityc` before engine initialization,
serves HTML from a native ArkWeb protocol handler, installs a copied `window.native.ping`
proxy before first load, evaluates JavaScript, and captures a PNG through the screenshot
facade. Click **Call C proxy** in that page to exercise the native callback manually.

Plugin headers expose all actions and reverse handlers, including operations requiring user
interaction or app configuration. Startup checks do not log in to an account, install updates,
restart/terminate the app, change system autostart, register global shortcuts, replace clipboard
content, open file/permission dialogs or publish notifications. Those flows must be invoked
explicitly with their typed facade and the app's real permission/account/store configuration.
A platform refusal is reported as an error or typed negative result, never converted into PASS.

See [VALIDATION.md](VALIDATION.md) for what was actually exercised, and
[plugins/README.md](../../plugins/README.md) for C ownership, errors and integration examples.
No Vulkan or SDL GPU rendering test is included.

For HAP plugin selection, set `-DABILITY_EXAMPLE_PLUGINS=permission;url` in
`entry/build-profile.json5` → `buildOption.externalNativeOptions.arguments`. Use an empty
selection for core-only. Standalone build-script options do not update this profile. Remove
unneeded factory imports and package dependencies to trim HAR packaging too. See the
[usage guide](../../docs/usage.md). Project-owned code uses the root dual license; see
[third-party notices](../../THIRD_PARTY_NOTICES.md) for template and dependency terms.
