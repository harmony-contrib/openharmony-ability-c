# OpenHarmony Ability C 开发指南

[English](development.md) | 简体中文 · [README](../README.zh-CN.md)

## 环境

| 工作 | 工具要求 |
| --- | --- |
| core 与已生成 C 插件 | OpenHarmony native SDK、CMake、Ninja、Clang、Bash |
| DevEco HAP 示例 | DevEco Studio、配套 JDK/Hvigor、ArkTS 依赖、本地签名 |
| 主机传输测试 | Node.js、主机 Clang、SDK 头文件；插件测试另需 Python 3 |
| 重新生成契约 | Rust/Cargo、Python 3、SDK clang-format、匹配的 Rust/ArkTS 源码 |
| SDL OHOS 示例 | Python 3、可访问固定 SDL archive，或提供本地源码 |

已验证宿主为 macOS，DevEco Studio 版本为 26.0.0.821。native 交叉编译成功不代表设备能力已验证。
Windows/Linux 主机流程不在当前验证范围。C core 要求 CMake 3.16+，官方模板工程要求 3.20+，
建议使用配套工具链，同时满足上游 SDL 的构建要求。示例应用 profile 面向 API20，SDL native
适配按 API16+ 配置，具体平台服务可能需要更高 API。

[scripts/sdk.sh](../scripts/sdk.sh) 按以下顺序查找 SDK：

1. `OHOS_SDK_NATIVE`：直接指向 native SDK。
2. `OHOS_SDK`：native 目录，或其包含 `native/` 的直接父目录。
3. macOS 的 `~/.meat/ide/DevEco-Studio-*.app/Contents/sdk/default/openharmony/native`。

其他安装路径需显式设置：

```bash
export OHOS_SDK_NATIVE=/path/to/openharmony/native
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
```

仓库命令默认在根目录执行。构建 HAP 时使用同一 DevEco 安装中的 JDK/Hvigor，或直接使用 IDE；
签名配置和凭据保留在本地。

## 源码职责

```text
ability/include, ability/src     core 公开 ABI、session、传输、事件及渲染
plugins/contract                 共享的类型 codec 和调用所有权
plugins/<name>/include, src      可选 facade 与 native SDK helper
example/plugins                 官方 Native C++ 模板及可选插件演示
example/sdl3-ohos               官方 Native C++ 模板及固定版本 SDL OHOS 后端
example/sdl3                    软件渲染配套示例
example/demo_native             历史 demo 适配
tests/                          真实 Node N-API 回归及平台替身
tools/                          AST 清单、审定契约和 C 代码生成
scripts/                        SDK 查找、构建及测试入口
```

core 不得导入或链接具体插件，插件间依赖由各自 CMake target 表达。ArkTS 宿主持有平台对象，
plugin worker 只携带 native 数据。示例实现直接放在 `entry/src/main/cpp`，框架留在 `ability/`。
保留模板来源记录，修改上游 SDL 源码时明确标记。

## 构建矩阵

```bash
# 历史 demo，会显式开启自己的适配器。
scripts/build.sh
scripts/build.sh --minimal --build-dir=build/demo-minimal

# 官方模板插件示例。
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --arch=x86_64
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only

# SDL 示例，不执行 Vulkan 和 SDL GPU 运行时测试。
scripts/build.sh --example=sdl3-ohos --minimal
scripts/build.sh --example=sdl3 --minimal
```

`--arch` 接受 `arm64-v8a`（默认）、`armeabi-v7a`、`x86_64`，当前仅验证 arm64-v8a/x86_64。
默认 native 输出：

| 选择 | 输出 |
| --- | --- |
| `demo_native` | `build/<arch>/example/demo_native/libdemo_native.so` |
| `plugins` | `build/<arch>/plugins/libentry.so` |
| `sdl3-ohos` | `build/<arch>/sdl3-ohos/libentry.so` |
| `sdl3` | `build/<arch>/sdl3/example/sdl3/libsdl3_example.so` |

`--build-dir` 覆盖构建根目录；`--install-dir=/path/to/libs/<abi>` 显式复制 `.so`，不安装 HAP。
`--plugins=a,b` 仅用于 `--example=plugins`。`--minimal` 关闭 core IME/display/node，同时关闭
历史 demo 适配器，或在插件示例中不选任何插件；若显式传入 `--plugins` 则按该列表选择。
插件模板本身始终关闭 core IME/display/node。`--sdl-source=/path/to/SDL` 跳过源码下载，
需提供该 SDL 示例要求的精确版本。

只构建框架及插件库时直接配置根目录：

```bash
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
"$SDK_NATIVE/build-tools/cmake/bin/cmake" -S . -B build/library -G Ninja \
  -DCMAKE_MAKE_PROGRAM="$SDK_NATIVE/build-tools/cmake/bin/ninja" \
  -DCMAKE_TOOLCHAIN_FILE="$SDK_NATIVE/build/cmake/ohos.toolchain.cmake" \
  -DOHOS_ARCH=arm64-v8a -DOH_ABILITY_ALL_PLUGINS=ON
"$SDK_NATIVE/build-tools/cmake/bin/cmake" --build build/library --parallel
```

验证汇总默认值时使用新目录。修改依赖后构建完整、裁剪、core-only 三种选择；声称移除某插件时
检查最终平台链接依赖。HAP 构建使用自己的 `externalNativeOptions`，会从源码重新编译。

## 维护具名契约

宿主仓库[插件开发规范](https://github.com/harmony-contrib/openharmony-activity/blob/fc7b5d3/docs/plugin-development-standard.md)
是 ID、mode、context、action、请求/响应 typeName 和反向事件的权威定义。先同步 Rust/ArkTS
契约，再生成 C facade。不兼容变更使用新 action/typeName；保留既有 wire 名称，例如
`silentLogin`、`downloadAndInstall`。

1. 同步修改配对 Rust/ArkTS 实现及具名契约声明。
2. 对匹配源码运行 AST 清单，审查模式、context、可选/嵌套字段、显式 JS 字段名和双向路由。
3. 按需修改生成器中审定的 helper route/timeout 覆盖。未知类型必须生成失败；不能仅手改生成结果。
4. 重新生成并审查 C 类型、codec、路由元数据及 `plugins/API.md`。
5. 新数据形态补充有意义的校验/所有权用例，构建全量及裁剪矩阵，再在设备/模拟器验证涉及的真实能力。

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

清单通过 `syn` 解析源码模块，排除测试；`tools/plugin-contracts.json` 只是构建期元数据，
不作为运行时桥接载荷。使用方直接编译已提交 C 源码，无需运行 Rust/Python 生成器，见[工具说明](../tools/README.md)。

C facade 必须区分缺失与显式 false/0/空值，拒绝非法数值和字符串内 NUL，遵守分配/深度上限。
异步请求返回前复制，接受后恰好回调一次；反向回复必须留在活跃回调内。
worker 不保存 Env、平台值或回调。native SDK 适配必须处理取消、过期 generation 和重复 session
销毁。公开头文件兼容 C99/C++，错误使用 `OHAbility_Error`，并保留类型化平台结果。

## core 传输扩展点

业务优先使用 typed plugin facade。自定义插件可使用 [oh_ability.h](../ability/include/oh_ability.h)
的底层接口：

| API | 契约 |
| --- | --- |
| `OHAbility_RegisterPlugin` | host init 前复制 descriptor；ID/mode/contexts 与 factory 一致 |
| `OHAbility_CallAsync` | 任意线程，复制路由名，builder 载荷仅 native 数据 |
| `OHAbility_CallAsyncPromise` | 活跃主线程回调内构建，builder 数据借用至返回 |
| `OHAbility_CallSync` | 仅活跃 N-API 主线程回调 |
| `OHAbility_CallSyncFromWorker` | 非主线程调用，builder/responder context 借用至返回 |
| `OHAbility_WithMainThread` | 接受后回调一次，携带活跃 env/OK 或 NULL/CANCELLED |

底层 `CallAsync` 立即报错时不调用 destructor/responder，两份 context 仍由调用方持有。
接受后，可选 builder destructor 在构建或取消后执行一次，先于 responder；responder 自行清理
其 context。环境销毁时可能收到 `env=NULL`，只能做 native 清理。迟到 Promise 不会访问已释放
context。worker-sync builder 不能带 destructor；已开始执行时，返回会等待回调完成；
仍在队列中的超时/取消任务不会迟到执行。需检查返回状态，被跳过回调不会消费 context。
底层异步超时 0 选择 15 秒，底层 worker-sync 超时 0 选择 60 秒。

宿主使用的导出由框架实现，业务不要重写：`init`、`disposeBridge`、`render`、`disposeRender`、
`disposeAllRenders`、`onBridgeSyncEvent`、`onBridgeLifecycle`、`onBackPressIntercept`、
`readContinueSnapshot`。演进宿主 ABI 时保留 owner 身份校验、module 符号隐藏、先桥接后渲染，
以及 detach 前清理资源的顺序。

`OHAbility_FocusSurface(window_id)` 在 UI 线程把键盘焦点交回当前原生 surface；
worker 使用 `OHAbility_WithMainThread()` 调度。ID 0 表示主 surface。执行时才查找
当前挂载节点，不保留节点，也不抬升窗口。接口保留 ArkUI 焦点错误，拒绝已卸载
surface 和错误线程调用；公开 API 15 焦点入口不可用时明确返回 unsupported。

## 验证与贡献

```bash
scripts/test.sh --asan
scripts/test-plugins.sh --asan
git diff --check
```

测试使用真实 Node N-API 和 SDK/渲染替身。core 覆盖取消/所有权、worker 超时、队列反压、
可重入生命周期及 session 重建；插件测试覆盖当前基线的全部 187 个模型、116 个出站路由、
26 个 typed 反向路由，以及单独的 resource native-object 事件。native helper 测试覆盖 resource
lease、controller generation、scheme 封闭、proxy 表复制和 continuation 快照。
这些数字不代表每项系统服务都已在模拟器实测。macOS ASan 关闭 leak detection，不能声称通过泄漏检测。

契约变更还需执行宿主仓库对应检查。链接 OHOS 的 Rust 单测通常无法直接在 macOS 运行，交叉构建
不等于测试运行通过。设备验证如实记录拒绝、不可用和部分通过状态；行为变更时更新
[插件](../example/plugins/VALIDATION.md)或[SDL](../example/sdl3-ohos/VALIDATION.md)记录。
不在模拟器执行 Vulkan 渲染或 SDL GPU 测试。

提交/PR 聚焦具体行为并说明验证，中英文文档同步修改。手写 C/头文件使用 SDK clang-format，
生成文件通过生成器格式化。下载、构建产物和签名凭据不入库。保留上游版权与许可，新增依赖或
资源时更新[第三方说明](../THIRD_PARTY_NOTICES.md)。本项目自有贡献遵循 `MIT OR Apache-2.0`。

## 2026-11-15

[能力补齐及运行边界](capability-completion.zh-CN.md).
