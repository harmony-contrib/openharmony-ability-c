# 可选 C 插件

[English](README.md) | 简体中文 · [接入指南](../docs/usage.zh-CN.md)

全部 22 项能力均提供 C facade：20 个具名桥接插件，加 continuation 和 screenshot helper。
core `ability/` 不依赖具体插件，C 使用方不需要 Rust、Python 或生成器。

| 插件 | CMake target 后缀 | action 数 | 所需 context |
| --- | --- | ---: | --- |
| accessibility | `plugin_accessibility` | 5 | ability |
| account | `plugin_account` | 3 | ability |
| app-control | `plugin_app_control` | 4 | ability |
| autostart | `plugin_autostart` | 3 | ability |
| clipboard | `plugin_clipboard` | 10 | ability |
| continuation | `plugin_continuation` | 0 | native / 无 |
| deep-link | `plugin_deep_link` | 2 | ability |
| fault-injection | `plugin_fault_injection` | 4 | 无 |
| files | `plugin_files` | 1 | ability |
| global-shortcut | `plugin_global_shortcut` | 3 | ability |
| menu | `plugin_menu` | 4 | ui-context |
| notification | `plugin_notification` | 2 | ability |
| permission | `plugin_permission` | 1 | ability |
| process | `plugin_process` | 1 | 无 |
| resource | `plugin_resource` | 0 | ability |
| screenshot | `plugin_screenshot` | 0 | native / 无 |
| statusbar | `plugin_statusbar` | 6 | ability |
| system-state | `plugin_system_state` | 4 | ability |
| updater | `plugin_updater` | 2 | ability |
| url | `plugin_url` | 4 | ability |
| webview | `plugin_webview` | 23 | ui-context |
| window | `plugin_window` | 34 | ui-context |

完整 target 使用 `openharmony::` 命名空间。statusbar 链接 menu，screenshot 链接 webview；
resource 只在选中时链接 rawfile，webview 只在选中时链接 ohweb。Continuation 无桥接声明，
screenshot 使用 WebView 声明。除 app-control 为主线程同步模式外，其余桥接插件为异步模式。

## 按需接入

```cmake
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
add_subdirectory("/path/to/openharmony-ability-c" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
target_link_libraries(entry PRIVATE openharmony::plugin_permission)
```

用 `OH_ABILITY_PLUGIN_<NAME>` 单独启用，名称大写、连字符改为下划线；
`OH_ABILITY_ALL_PLUGINS=ON` 为首次配置提供全量默认值。示例与具体插件默认关闭。
显式构建历史 demo 时会启用其选中的适配器。库不会自动注册：在 host `init` 前调用
`<Plugin>_RegisterPlugin()`，桥接依赖也需注册，例如 Statusbar 对应的 Menu。
ArkTS 侧列出匹配 `LazyPlugin` factory，由 native 注册表选择安装。完整可编译示例见
[使用指南](../docs/usage.zh-CN.md)，所有 action 和反向事件见 [API.md](API.md)。

超时默认与 Rust facade 一致：权限 60 秒，文件对话框/交互登录/提示 300 秒，通知发布 120 秒，
截图/取色 60 秒。非 NULL options 可覆盖；`timeout_ms=0` 显式选择宿主默认值。
异步 action 提供 `<Action>Promise(env, request, options)` 便利函数；App-control 提供主线程同步
和 `FromWorker` 版本，N-API 主线程不能阻塞等待 worker 的桥接调用。

## 所有权与错误

- 请求零初始化，可选值使用 `has_<field>`，保留缺失与 false/0/空值的区别。
  字符串为无嵌入 NUL 的 UTF-8，列表使用 typed pointer/length；字节按 Rust `Vec<u8>` 契约映射为数值数组。
- 异步调用返回前复制请求。立即报错不执行 completion；接受后包括取消在内恰好回调一次。
  结果及错误仅在 completion 期间借用，销毁取消回调只能做 native 清理。
- `<Type>_Clone` 返回 malloc 自有深拷贝，`Destroy` 释放整个对象，`Clear` 只释放嵌套字段并清零自有栈输出。
  不要对借用输入或回调结果直接 Clear/Destroy，保留前先 Clone，复用自有输出前先 Clear。
- 反向事件用 typed reply 在 handler 返回前同步回复一次，reply context 不可保存；需保留请求时 Clone。
  默认允许导航，拒绝下载/新窗口，并确认通知类事件。业务准入需显式配置 handler。
- 传输/校验错误用 `OHAbility_Error`；`accepted=false`、`success=false`、权限拒绝或空可选值可能是
  传输成功后的真实平台结果，业务必须检查，C facade 不会改成成功。
- 单个 native 值树最多 64 MiB、128 层。整数遵守 JS 精确安全范围，拒绝非有限数、窄整数截断和 NUL。
  缺失/null 可选值解码为 absent。map 只处理 own enumerable key，安全定义 `__proto__` 数据属性。
- handler/userdata 必须保持 module 生命周期，注册跨 Ability 重建保留；订阅/快捷键可通过生命周期 hook
  重新建立。facade 不保存 Env、JS 函数/对象/值或引用。

## native helper

[oh_ability_webview_native.h](webview/include/oh_ability_webview_native.h) 支持引擎初始化前 scheme 声明、
按 WebView 绑定 native protocol、复制 JS proxy 表、generation 安全的 tag 查找及可选引擎版本查询。
协议 body/header/stream IO 使用 ArkWeb C SDK，回调在 ArkWeb 线程执行，需线程安全，userdata
保持 module 生命周期。controller 创建后新增声明需显式调用 `OHAbility_Webview_InstallNativeServices`。

[oh_ability_resource_native.h](resource/include/oh_ability_resource_native.h) 在活跃回调转换 ResourceManager，
Acquire/Release 仅保留 native handle，Visit 串行执行 SDK 操作；lease 在 session 销毁后仍可用直到释放。

Continuation 是同步 native 状态，Take 读取会清空 launch 数据，source snapshot 由
`readContinueSnapshot` 读取。应用 continuation 载荷为不透明业务数据，不是插件分发协议。
Deep-link 另提供同步 Take helper；screenshot 委托 WebView typed 截图/取色路由。

## 验证与维护

`scripts/test-plugins.sh --asan` 使用真实 Node N-API，覆盖全部生成模型/路由/事件、嵌套数据复制、
拒绝、非法值、销毁及重建。SDK 边界使用平台替身，不代表每项设备服务已实测。真实结果见
[官方模板示例](../example/plugins/README.zh-CN.md)及其[验证记录](../example/plugins/VALIDATION.md)。

维护者通过 Rust `syn` AST 清单和 Python 生成器更新已提交源码，构建期 JSON 元数据不会进入桥接。
变更需同步 Rust/ArkTS，并更新 native fixtures，流程见[开发指南](../docs/development.zh-CN.md)。

## 许可证

本项目自有代码使用 [MIT](../LICENSE-MIT) 或 [Apache-2.0](../LICENSE-APACHE)。
第三方材料见[许可说明](../THIRD_PARTY_NOTICES.md)。
