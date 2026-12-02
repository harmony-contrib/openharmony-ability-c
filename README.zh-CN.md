# OpenHarmony Ability C

[English](README.md) | 简体中文

面向 OpenHarmony 应用的 C99 native 框架，与 [OpenHarmony
Ability](https://github.com/harmony-contrib/openharmony-activity) 共用 ArkTS 宿主和具名 N-API
插件契约。支持 C/C++ 应用线程回调、按需平台插件，以及 SDL3 官方 OpenHarmony 后端接入。

**项目状态：**仍在开发中，公开 C API 尚未稳定。当前契约基线为 `openharmony-activity`
提交 `fc7b5d3`，运行示例时请使用匹配的 ArkTS 源码版本。

## 功能

- Ability/session 生命周期、XComponent surface、输入、IME、窗口与配置快照，以及运行于
  native 应用线程的 `init / event / iterate / quit` 回调。
- 22 项可选能力 facade：20 个桥接插件、native continuation 状态及基于 WebView 的截图助手。
  请求、响应和反向事件使用原生类型结构及具名 N-API 值，不使用 JSON 分发协议。
- CMake 按需选择与显式插件注册，core 不依赖具体插件；普通 C/C++ 使用方无需 Rust 工具链或生成器。
- DevEco Native C++ 官方模板示例。示例 native 源码直接放在 `entry/src/main/cpp`，框架仍位于
  根目录 `ability/`。

## 架构

```text
ArkTS 页面 / NativeAbility / DefaultXComponent
    │ 持有 Ability、Window、UIContext 和平台对象
    ▼ 具名 N-API 请求、响应及同步平台事件
ability/                         plugins/<capability>/
    │ 生命周期、传输                │ 按需 typed C facade
    └───────────────────────────────┘
                 C / C++ 业务应用
```

一个 native module 同时只能有一个活跃 session 和一个挂载组件；并发组件或窗口使用不同
module。N-API 值仅在活跃的主线程回调中使用，worker 队列只携带 native 数据。

## 快速开始

安装 DevEco Studio 及其 OpenHarmony native SDK、CMake/Ninja 和 Clang。只构建 native 库需要
Bash；运行 HAP 还需要 DevEco JDK、Hvigor、ArkTS 依赖和签名。已验证的开发宿主为 macOS，
完整要求见[开发环境](docs/development.zh-CN.md)。

将两个仓库放在同一父目录：

```text
ohos-rs/
├── openharmony-activity/       # 匹配版本的 ArkTS 宿主与插件 HAR 源码
└── openharmony-ability-c/
```

在本仓库根目录执行：

```bash
# 自动发现无法定位 DevEco 安装时设置。
export OHOS_SDK_NATIVE=/path/to/openharmony/native

# 官方模板示例，只选择 permission 和 url。
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url

# 全插件示例，或只保留 core 的示例。
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only
```

第一条构建命令生成 `build/permission-url/libentry.so`，不生成 HAP。运行应用时，先执行
`ohpm-rs install --prefix "$PWD/example/plugins"` 安装 workspace 依赖，再用 DevEco 打开
`example/plugins`，配置本地签名并构建运行 `entry`。HAP 中的插件需要单独通过
`ABILITY_EXAMPLE_PLUGINS` 选择；独立 native 构建不会修改 DevEco 工程配置。
完整步骤见[使用指南](docs/usage.zh-CN.md)。

## 接入已有工程

保留 DevEco Native C++ 工程的标准目录，将业务 native 源码放在 `entry/src/main/cpp`。
创建 `entry` 共享库 target 后添加：

```cmake
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_URL ON CACHE BOOL "" FORCE)
add_subdirectory("/path/to/openharmony-ability-c" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
target_link_libraries(entry PRIVATE openharmony::ability
    openharmony::plugin_permission openharmony::plugin_url)
```

在已有 N-API 初始化函数中调用 `OHAbility_RegisterModule(env, exports)`，并在 ArkTS 宿主调用
`init` 前显式注册选中的插件。在 `NativeAbility.bridgePlugins` 添加对应的 `LazyPlugin`
factory。完整代码见[C 与 ArkTS 接入指南](docs/usage.zh-CN.md)，另见[插件概览](plugins/README.zh-CN.md)
和[action 参考](plugins/API.md)。

## 构建选项

| CMake 选项 | 默认值 | 用途 |
| --- | --- | --- |
| `OH_ABILITY_ENABLE_IME` | `ON` | native IME 接入 |
| `OH_ABILITY_ENABLE_DISPLAY` | `ON` | 显示密度查询 |
| `OH_ABILITY_ENABLE_VIDEO` | `OFF` | AVPlayer、原生帧引用及可选 GLES 视图；[所有权和限制](docs/video.zh-CN.md) |
| `OH_ABILITY_PLUGIN_NODE` | `ON` | core 内置的 `ohos.node` facade |
| `OH_ABILITY_PLUGIN_<NAME>` | `OFF` | 具体插件，名称大写，连字符替换为下划线 |
| `OH_ABILITY_ALL_PLUGINS` | `OFF` | 首次配置时所有具体插件的默认选择 |
| `OH_ABILITY_BUILD_EXAMPLE` | `OFF` | 历史 native demo |
| `OH_ABILITY_BUILD_SDL3_EXAMPLE` | `OFF` | SDL3 软件渲染示例 |

修改汇总默认值时请使用新构建目录，单项选项会保留在 CMake cache 中。`scripts/build.sh`
会显式选择示例，默认构建历史 demo。`statusbar` 链接 `menu`，`screenshot` 链接 `webview`，
桥接依赖仍需显式注册。内置 node facade 不计入 22 项可选能力库。

## 示例与验证

| 示例 | 用途 | native 构建 |
| --- | --- | --- |
| [plugins](example/plugins/README.zh-CN.md) | DevEco 官方模板，可选 C facade | `scripts/build.sh --example=plugins` |
| [sdl3-ohos](example/sdl3-ohos/README.zh-CN.md) | SDL 官方 OpenHarmony 后端及回调程序 | `scripts/build.sh --example=sdl3-ohos --minimal` |
| [sdl3](example/sdl3/README.md) | XComponent 内的 SDL 3.4.18 软件渲染 | `scripts/build.sh --example=sdl3 --minimal` |
| [demo_native](example/demo_native/CMakeLists.txt) | 历史传输测试与 demo 适配 | `scripts/build.sh` |

两个 DevEco 工程均由安装包内的官方 Native C++ FreeMarker 模板渲染而来，来源记录在各自的
`TEMPLATE-ORIGIN.json`。二者均使用 `com.ohos.ability_demo`，安装其中一个会替换另一个。
只有选择 SDL 示例时才下载 SDL 源码；OHOS 示例固定提交
`7080301cf85a06dc0936ed63b5844b6371e47d2e`，并标记本地嵌入修改。

```bash
scripts/test.sh --asan
scripts/test-plugins.sh --asan
scripts/test-video.sh
```

主机测试使用真实 Node N-API 与平台替身。全部 22 个插件库已验证 arm64-v8a 和 x86_64 构建；
脚本接受 armeabi-v7a，但该架构尚未验证。实际系统能力取决于设备、权限、应用配置和 SDK 等级。
实测结果及限制见[插件验证记录](example/plugins/VALIDATION.md)与[SDL 验证记录](example/sdl3-ohos/VALIDATION.md)。
不执行 Vulkan 渲染与 SDL GPU 运行时测试。

## 文档

| 主题 | English | 简体中文 |
| --- | --- | --- |
| 接入、所有权和问题排查 | [Usage](docs/usage.md) | [使用指南](docs/usage.zh-CN.md) |
| 构建、契约、测试和贡献 | [Development](docs/development.md) | [开发指南](docs/development.zh-CN.md) |
| 可选插件目录 | [Plugins](plugins/README.md) | [插件](plugins/README.zh-CN.md) |
| 官方模板插件示例 | [Example](example/plugins/README.md) | [示例](example/plugins/README.zh-CN.md) |
| SDL 官方 OHOS 示例 | [Example](example/sdl3-ohos/README.md) | [示例](example/sdl3-ohos/README.zh-CN.md) |

公开头文件：[core](ability/include/oh_ability.h)、[事件](ability/include/oh_ability_events.h)。
维护工具：[契约生成](tools/README.md)。生成的 action/typeName 目录：[API 参考](plugins/API.md)。

## 贡献

问题报告、开发检查和贡献条款见[贡献指南](CONTRIBUTING.zh-CN.md)。

## 许可证

本项目自有代码可任选 [MIT](LICENSE-MIT) 或 [Apache-2.0](LICENSE-APACHE)，SPDX 表达式为
`MIT OR Apache-2.0`，见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE)。第三方代码、SDL 示例资源和 DevEco 模板材料保留
其适用条款，见[第三方许可说明](THIRD_PARTY_NOTICES.md)。
