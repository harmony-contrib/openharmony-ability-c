# 能力补齐记录，2026-11-15

[English](capability-completion.md) · [开发说明](development.zh-CN.md)

本次能力供 Viva／MyGo 适配器复用，Ability C 不依赖这两个框架。以成对的 Rust／ArkTS
具名契约生成 C facade，当前为 23 个插件、225 个对象、143 个 action、32 个事件。
原有通知和 Cookie action 的 ABI 保持不变。

| 能力 | 行为与边界 |
| --- | --- |
| `OHAbility_StartDragWithEntries` | 按实际窗口挂载节点发起拖放；自定义二进制数据携带类型和 item 索引，最多 4096 项、总计 16 MiB、类型名 255 字节，源 item 小于 1024。HTML 使用 UDMF 具名 HTML 类型。保留旧 `StartDrag`。 |
| 拖放事件 | 深拷贝类型和二进制数据，支持零字节；用现有事件清理 API 释放。自定义格式保留 record 分组，旧文本／文件摘要仍可用。 |
| `OHAbility_SystemPointer_Get` | API 20，返回显示器 ID 和鼠标坐标；不可用或非有限值报错。需要物理鼠标及系统允许的焦点状态，不虚构多显示器虚拟桌面原点。 |
| `OHAbility_Webview_BindStream` | API 20，URL／方法／重复头／上传数据／取消回调；scheme 在引擎及控制器创建前注册。绑定和 userdata 生命周期为整个原生模块。 |
| `OHAbility_WebStream_*` | 回复头、每次不超过 64 KiB 的数据、结束／失败。失效 token 报错；回调参数仅在回调期间借用。上传采用原生总容量 64 MiB、同时 32 请求的限制；最多 1024 个头、总计 1 MiB。响应不在本层整包累积，但不保证 ArkWeb 内部缓存和网络背压。HEAD／204／304 不发送响应体。 |
| system-state facade | 查询系统配置 PAC、完整首选语言列表。上层必须保留 PAC 优先级，不得把解析错误当成 DIRECT。 |
| notification facade | 数字角标、独立头像 action；`ShowSocial` 复用可空头像请求，映射到社交通信分类；静音使用 API 23+ 声音／振动关闭标记；分类和头像不代表系统会话身份。 |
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


## 后续补齐（Ability PR #128）

- 新增 `BindDuplex`/`ReadUpload`/`CloseUpload`：每请求一个 64 KiB 缓冲，按需拉取；不再受总上传 64 MiB 和 32 个请求上限限制。旧 `BindStream` 保持兼容。
- 原生视频帧用引用计数持有 consumer buffer，播放器关闭后仍可安全读取并释放。支持 P010/P010-VU、RGB10A2，以及 PQ/HLG 转 SDR；GPU 导入通过 EGLImage 和 external texture 完成，不经过 CPU 像素映射。
- GPU 路径仍有一次 GPU 转换，不等于全链路零复制，也不等于 HDR 显示保真；不能把尚未实现的更高规格输出说成系统不支持。
- 新增资源缓存、JavaScript 存储、HTTP 认证缓存三个精确默认存储操作，来自 [Ability PR #128](https://github.com/harmony-contrib/openharmony-ability/pull/128)，不依赖活跃控制器；它们不等于 MyGo `SiteDataAll` 或各数据类型精确掩码。
- C ASAN/UBSAN 覆盖大上传、40 请求、取消和晚到回调、播放器先关闭的帧生命周期及 10-bit 像素转换。宿主 GLES/Metal 验证着色器的 12 种变换、透明度、PQ/HLG 转换；OHOS 原生缓冲区导入仍须签名 HAP 真机验收。

这些条目更新上文历史阶段的对应能力边界，完整新接口语义见[英文记录](capability-completion.md)。

拖放补充：文本、文件 URI、超链接、HTML 和自定义格式均保留 UDMF record 分组；结构化格式优先于旧摘要，避免重复记录。原始 URI 列表保留多 URL 和注释，单个文件／链接另附原生类型。最多 1024 个 item、4096 个表示和 16 MiB 总数据，保留原先 1024 文件的范围。宿主边界测试及 Go 分组回归通过不等于真机跨应用验收。

`ShowSocial` 依赖 Ability PR #128 中对应的 `show-social` action。生成 facade／codec 的 ASAN 检查及 Go integration arm64 原生链接通过；通知 UI 和设备回归尚未完成。
