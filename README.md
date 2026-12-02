# OpenHarmony Ability C

English | [简体中文](README.zh-CN.md)

A C99 native framework for OpenHarmony applications, sharing the ArkTS host and named N-API
plugin contracts of [OpenHarmony Ability](https://github.com/harmony-contrib/openharmony-activity).
Use it from C or C++ with an application-thread callback loop, optional platform plugins, or
the official SDL3 OpenHarmony backend.

**Status:** under development; the public C API is not yet stable. The current contract baseline
is `openharmony-activity` commit `fc7b5d3`. Use a matching ArkTS checkout for the examples.

## Features

- Ability/session lifecycle, XComponent surfaces, input, IME, window/configuration snapshots
  and `init / event / iterate / quit` callbacks on a native application thread.
- 23 optional capability facades, including bridge plugins, native continuation state and WebView-based
  screenshot helpers. Requests, responses and reverse events use typed native structures and
  named N-API values, without a JSON dispatch protocol.
- CMake targets with explicit plugin selection and registration. The core does not depend on
  concrete plugins. Ordinary C/C++ consumers need no Rust toolchain or code generator.
- DevEco Native C++ template examples. Native integration lives directly in each example's
  `entry/src/main/cpp`; the reusable framework stays in `ability/`.

## Architecture

```text
ArkTS page / NativeAbility / DefaultXComponent
    │ owns Ability, Window, UIContext and platform objects
    ▼ named N-API requests, responses and synchronous platform events
ability/                         plugins/<capability>/
    │ lifecycle, transport          │ optional typed C facades
    └───────────────────────────────┘
                 C / C++ application
```

One native module has one active session and one mounted component at a time. Use distinct
modules for concurrent components/windows. N-API values stay inside active main-thread callbacks;
worker payloads contain native data only.

## Quick start

Install DevEco Studio with its OpenHarmony native SDK, CMake/Ninja and Clang. Native-only builds
require Bash; running a HAP also requires the DevEco JDK, Hvigor, ArkTS dependencies and signing.
macOS is the verified development host. See [development setup](docs/development.md).

Keep the checkouts next to each other:

```text
ohos-rs/
├── openharmony-activity/       # matching ArkTS host and plugin HAR sources
└── openharmony-ability-c/
```

Run from this repository root:

```bash
# Set this if automatic discovery cannot find your DevEco installation.
export OHOS_SDK_NATIVE=/path/to/openharmony/native

# Official-template example, selecting permission and URL only:
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url

# Full plugin example or core-only example:
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only
```

The first build produces `build/permission-url/libentry.so`, not a HAP. To run the application,
install workspace dependencies with `ohpm-rs install --prefix "$PWD/example/plugins"`, open
`example/plugins` in DevEco, configure local signing, and build/run `entry`. Select plugins for
the HAP separately with `ABILITY_EXAMPLE_PLUGINS`; a standalone native build does not change the
DevEco profile. The [usage guide](docs/usage.md) gives the complete integration steps.

## Embed in an existing project

Keep native sources in the DevEco project's standard `entry/src/main/cpp` directory. After
creating the `entry` shared-library target, add:

```cmake
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_URL ON CACHE BOOL "" FORCE)
add_subdirectory("/path/to/openharmony-ability-c" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
target_link_libraries(entry PRIVATE openharmony::ability
    openharmony::plugin_permission openharmony::plugin_url)
```

Call `OHAbility_RegisterModule(env, exports)` in the existing N-API initializer, then explicitly
register each selected plugin before the host calls `init`. Add corresponding `LazyPlugin`
factories to `NativeAbility.bridgePlugins`. See [C and ArkTS integration](docs/usage.md), the
[plugin catalog](plugins/README.md) and the [action reference](plugins/API.md).

## Build options

| CMake option | Default | Purpose |
| --- | --- | --- |
| `OH_ABILITY_ENABLE_IME` | `ON` | Native IME integration |
| `OH_ABILITY_ENABLE_DISPLAY` | `ON` | Display density queries |
| `OH_ABILITY_ENABLE_VIDEO` | `OFF` | AVPlayer, owned decoder frames and optional GLES views; [ownership and limits](docs/video.md) |
| `OH_ABILITY_PLUGIN_NODE` | `ON` | Core `ohos.node` facade |
| `OH_ABILITY_PLUGIN_<NAME>` | `OFF` | Concrete plugin; uppercase name, hyphens become underscores |
| `OH_ABILITY_ALL_PLUGINS` | `OFF` | Default selection for all concrete plugins on a fresh configure |
| `OH_ABILITY_BUILD_EXAMPLE` | `OFF` | Historical native demo |
| `OH_ABILITY_BUILD_SDL3_EXAMPLE` | `OFF` | SDL3 software-rendering example |

Use a fresh build directory when changing aggregate defaults: CMake caches individual options.
`scripts/build.sh` explicitly selects an example and defaults to the historical demo.
`statusbar` links `menu`; `screenshot` links `webview`. Register bridge dependencies explicitly.
The built-in node facade is separate from the 22 optional capability libraries.

## Examples and verification

| Example | Purpose | Native build |
| --- | --- | --- |
| [plugins](example/plugins/README.md) | Official DevEco template, optional C facades | `scripts/build.sh --example=plugins` |
| [sdl3-ohos](example/sdl3-ohos/README.md) | Official SDL OpenHarmony backend and callback programs | `scripts/build.sh --example=sdl3-ohos --minimal` |
| [sdl3](example/sdl3/README.md) | SDL 3.4.18 software renderer in an XComponent | `scripts/build.sh --example=sdl3 --minimal` |
| [demo_native](example/demo_native/CMakeLists.txt) | Historical transport/demo adapters | `scripts/build.sh` |

The two DevEco projects were rendered from bundled official Native C++ FreeMarker templates;
their `TEMPLATE-ORIGIN.json` files record provenance. Both use `com.ohos.ability_demo`, so installing
one replaces the other. SDL is fetched only for its selected example. The OHOS example pins
commit `7080301cf85a06dc0936ed63b5844b6371e47d2e` with marked local embedding changes.

```bash
scripts/test.sh --asan
scripts/test-plugins.sh --asan
scripts/test-video.sh
scripts/test-window-color.sh
```

Host tests use real Node N-API with platform doubles. All 22 plugin libraries have been built for
arm64-v8a and x86_64; armeabi-v7a is accepted by the script but has not been verified. Actual
services depend on device, permissions, app configuration and SDK level. See the [plugin
validation record](example/plugins/VALIDATION.md) and [SDL validation record](example/sdl3-ohos/VALIDATION.md)
for measured results and limitations. Vulkan rendering and SDL GPU runtime tests are excluded.

## Documentation

| Topic | English | 简体中文 |
| --- | --- | --- |
| Integration, ownership and troubleshooting | [Usage](docs/usage.md) | [使用指南](docs/usage.zh-CN.md) |
| Build, contracts, tests and contributions | [Development](docs/development.md) | [开发指南](docs/development.zh-CN.md) |
| Optional plugin catalog | [Plugins](plugins/README.md) | [插件](plugins/README.zh-CN.md) |
| Official-template plugin example | [Example](example/plugins/README.md) | [示例](example/plugins/README.zh-CN.md) |
| Official SDL OHOS example | [Example](example/sdl3-ohos/README.md) | [示例](example/sdl3-ohos/README.zh-CN.md) |

Public headers: [core](ability/include/oh_ability.h), [events](ability/include/oh_ability_events.h).
Maintainer tooling: [contract generation](tools/README.md). Generated action/typeName catalog:
[API reference](plugins/API.md).

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for reporting issues, development checks and contribution terms.

## License

Project-owned code is available under [MIT](LICENSE-MIT) **or** [Apache-2.0](LICENSE-APACHE),
at your option (`MIT OR Apache-2.0`). See [LICENSE](LICENSE) and [NOTICE](NOTICE). Third-party code, SDL sample assets
and DevEco template material retain their applicable terms; see [third-party notices](THIRD_PARTY_NOTICES.md).
