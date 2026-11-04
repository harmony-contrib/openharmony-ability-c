# Clipboard C 插件

[English](README.md) | 简体中文

生成的 `oh_ability_clipboard.h` 保留原有类型化桥协议。配套 ArkTS
ClipboardPlugin 目前只提供注册；新的原生调用方通过
`oh_ability_clipboard_native.h` 操作内容。

启用 `OH_ABILITY_PLUGIN_CLIPBOARD` 并链接 `openharmony::plugin_clipboard`。
原生扩展链接 pasteboard 和 UDMF，不需要 clipboard HAR。内容与订阅要求
API 13，模式 2 的 MIME 元数据查询要求 API 14。

`Open(0, &status)` 创建读取快照，`Open(1, &status)` 创建写入构造器，
`Open(2, &status)` 获取 MIME 元数据。成功 Open 后必须 Close。
先 AddRecord，再 Add 各种格式；Commit 将内容复制到系统剪贴板。
Type 字符串及 SDK record 指针只在 Close 前有效；Read 返回 malloc
分配的字节缓冲，调用方按显式长度使用并负责 free。

构造器限制记录数、格式数及总大小，拒绝空的不透明数据；纯文本和 HTML
不允许内嵌 NUL。负数包装错误表示非法输入、分配／大小限制或无可用记录，
其余原生错误码原样返回。剪贴板访问权限由系统决定。

观察者回调可能运行于原生服务线程，只应投递应用任务，不能调用 N-API。
调用方必须保持 callback 和 userdata 有效直至 Unobserve 返回。
Unobserve 先取消订阅，再销毁对象并由原生 finalizer 释放上下文。
快照及构造器不能并发修改；应串行使用，每个构造器仅提交一次。

纯文本和 HTML 使用类型化 UDS 记录；编码后的 PNG 和应用 MIME 数据使用
通用条目。外部 pixel-map 转换、文件 URI 授权仍需单独接入，并非所有系统
剪贴板记录都可以作为通用条目读取。

Host 测试覆盖生成的 facade 和协议。新增 NDK 扩展通过 OHOS SDK 编译，
运行行为需在真机或模拟器验证；现有 host ASAN 不覆盖这些 SDK 对象。
