# 能力补齐记录，2026-11-15

[English](capability-completion.md) · [开发说明](development.zh-CN.md)

本次能力供 Viva／MyGo 适配器复用，Ability C 不依赖这两个框架。以成对的 Rust／ArkTS
具名契约生成 C facade，当前为 23 个插件、223 个对象、143 个 action、32 个事件。
原有通知和 Cookie action 的 ABI 保持不变。

| 能力 | 行为与边界 |
| --- | --- |
| `OHAbility_StartDragWithEntries` | 按实际窗口挂载节点发起拖放；自定义二进制数据携带类型和 item 索引，最多 128 项、总计 16 MiB、类型名 255 字节，源 item 小于 128。HTML 使用 UDMF 具名 HTML 类型。保留旧 `StartDrag`。 |
| 拖放事件 | 深拷贝类型和二进制数据，支持零字节；用现有事件清理 API 释放。自定义格式保留 record 分组，旧文本／文件摘要仍可用。 |
| `OHAbility_SystemPointer_Get` | API 20，返回显示器 ID 和鼠标坐标；不可用或非有限值报错。需要物理鼠标及系统允许的焦点状态，不虚构多显示器虚拟桌面原点。 |
| `OHAbility_Webview_BindStream` | API 20，URL／方法／重复头／上传数据／取消回调；scheme 在引擎及控制器创建前注册。绑定和 userdata 生命周期为整个原生模块。 |
| `OHAbility_WebStream_*` | 回复头、每次不超过 64 KiB 的数据、结束／失败。失效 token 报错；回调参数仅在回调期间借用。上传采用原生总容量 64 MiB、同时 32 请求的限制；最多 1024 个头、总计 1 MiB。响应不在本层整包累积，但不保证 ArkWeb 内部缓存和网络背压。HEAD／204／304 不发送响应体。 |
| system-state facade | 查询系统配置 PAC、完整首选语言列表。上层必须保留 PAC 优先级，不得把解析错误当成 DIRECT。 |
| notification facade | 数字角标、独立头像 action；静音使用 API 23+ 声音／振动关闭标记；头像仅为图片展示，不代表系统会话身份。 |
| WebView facade | 默认 Cookie 查询／设置／清空无需已有控制器；不提供独立命名存储。 |

仅启用需要的 CMake 选项。system-state 自带 ohinput／net_connection 依赖，WebView 自带
stream.c／ArkWeb 依赖，core-only 不链接这些插件。CancelAll 取消本模块全部流式请求，
不销毁绑定。调用方需保持回调及 userdata 在模块生命周期内有效，不可缓存借用参数。

## 验证

DevEco API 26 下已通过生成一致性检查、core／插件 ASAN、流式 ASAN/UBSAN 和
full／trimmed／core-only arm64 编译。覆盖上传分块、重复头、MIME／charset、超过 64 MiB
的响应、HEAD、同步取消和取消后的延迟回调。命令见英文页。
这些宿主替身测试不能代替真机行为；代表 HAP、源码摘要及签名阻塞记录在 Ability Go 仓库。

`tests/video_device.c` 是可选的开发设备 shell 探针，输入 64×48、先红后蓝各一秒的 MP4，
检查文件／内存视频、暂停跳转、倍速／循环及关闭。在选定手机执行时被 shell 拒绝，
因此没有记为运行通过，也不能替代签名 HAP 验收。

公开 SDK 尚无等价的原生拖放强制取消、剪贴板 concealed／无历史语义、独立命名 WebView
存储。视频仍为 CPU RGBA8，不支持 HDR／10-bit 保真和 GPU 零复制。
