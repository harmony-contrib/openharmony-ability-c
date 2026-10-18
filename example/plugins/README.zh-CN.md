# 可选 C 插件示例 — DevEco Native C++ 模板

[English](README.md) | 简体中文 · [使用指南](../../docs/usage.zh-CN.md)

工程骨架来自 DevEco Studio 26.0.0.821 安装包内官方 Native C++ 项目/module/ability 模板，
使用配套 FreeMarker 2.3.34 渲染，并非通过 IDE 向导生成。保留模板的 `add(2, 3)` 和 Hello World 页面。
[TEMPLATE-ORIGIN.json](TEMPLATE-ORIGIN.json) 记录原始模板、哈希和生成参数。
所有 native 接入代码直接在 `entry/src/main/cpp`，框架仍在根目录 `ability/`，插件库在 `plugins/`。

示例列出全部现有 `LazyPlugin` factory，由 C 注册表选择实际实例化的插件。22 项能力对应 20 个
桥接声明，continuation 使用 native 生命周期状态，screenshot 使用 WebView 声明。
C facade 不使用 JSON 分发协议，不将 N-API 值保存在 worker 中。

## 选择与构建

将匹配版本的 `openharmony-activity` 放在本仓库同级，使用根 README 所列契约基线。在 C 仓库根目录执行：

```bash
ohpm-rs install --prefix "$PWD/example/plugins"
scripts/build.sh --example=plugins
scripts/build.sh --example=plugins --plugins=permission,url --build-dir=build/permission-url
scripts/build.sh --example=plugins --minimal --build-dir=build/core-only
```

CMake 的 `ABILITY_EXAMPLE_PLUGINS` 使用分号列表，默认包含全部 22 项。依赖自动链接，示例显式注册
每个被选中的桥接依赖。默认输出为 `build/arm64-v8a/plugins/libentry.so`，不生成 HAP。
native-only 与 DevEco HAP 使用同一个 `entry/src/main/cpp/CMakeLists.txt`。

在 DevEco 打开本目录，配置本地签名后正常构建运行 HAP。命令行 Hvigor 需使用配套 SDK/JDK。
签名凭据不入库。若要裁剪 HAP 中的 native 插件，在 `entry/build-profile.json5` 的
`buildOption.externalNativeOptions.arguments` 设置 `-DABILITY_EXAMPLE_PLUGINS=permission;url`；
core-only 使用 `-DABILITY_EXAMPLE_PLUGINS=`。独立脚本参数不会修改 HAP profile。
要减少 HAR 打包体积，还需移除无用 factory import 与包依赖。

默认 bundle 为 `com.ohos.ability_demo`，与 SDL 模板示例相同，安装其中一个会替换另一个。

## 运行

点击 **Hello World**：模板先输出 `add(2, 3) = 5`，随后 C 发起 typed 请求并显示真实结果。
检查包括资源、系统状态、无障碍、初始/最新 URI、URI scheme 声明、窗口及自启动状态，复制
continuation 快照，将应用色彩模式恢复为系统默认，并填充两个结构化菜单。
回调结果复制到 native 文本缓冲区供页面展示，不保存 Env 或 JS 对象。

选择 WebView 后，示例在引擎初始化前声明 `abilityc`，通过 native ArkWeb protocol 返回 HTML，
首次加载前安装复制的 `window.native.ping` proxy，再执行 JavaScript 并通过 screenshot facade
截取 PNG。页面中的 **Call C proxy** 可手动触发 native 回调。

公开头文件还提供需要用户交互或应用配置的全部 action 和反向 handler。启动检查不会自动登录、
安装更新、重启/终止应用、修改自启动、注册全局快捷键、替换剪贴板、打开文件/权限对话框或发布通知。
这些流程需结合真实权限、帐号和商店配置显式调用。平台拒绝会保留为错误或 typed negative result，
不会转为 PASS。

实际覆盖范围见 [VALIDATION.md](VALIDATION.md)，所有权及错误见[插件说明](../../plugins/README.zh-CN.md)。
不包含 Vulkan 或 SDL GPU 渲染测试。自有代码使用根目录双许可证，模板及第三方材料见
[许可说明](../../THIRD_PARTY_NOTICES.md)。
