# 原生视频

[English](video.md) | 简体中文

启用 `OH_ABILITY_ENABLE_VIDEO` 并包含 `oh_ability_video.h`。该可选能力链接
AVPlayer、NativeImage、NativeBuffer 和 native media core；调用
`OHAbility_VideoOpen` 前不创建播放器或定时器，无需 ArkTS 插件。

在 worker 上串行调用所有方法。`Wake` 可能来自原生线程，只能通知 worker，不能
在回调内调用播放器或等待 worker。打开后异步准备；收到通知后读取状态，就绪后
设置控制项，并循环读取帧直到 `ReadFrame` 返回 1（没有新帧）。关闭时同步释放
生产者，再释放数据源、监听器、窗口及消费者。

文件和 HTTP(S) URL 来源要求 API 20+；内存来源要求 API 21，旧系统返回
`OH_ABILITY_ERROR_UNSUPPORTED`。打开时复制至多 512 MiB 输入；文件描述符持有至
关闭。URL 播放需要 `ohos.permission.INTERNET`，编解码器及流媒体协议支持由系统
决定。支持播放／暂停、跳转、循环、0.125–4 倍速及音量。静音通过音量零实现，
宿主应保留非静音时的目标音量。

输出为独立分配、紧密排列的预乘 RGBA，使用后 `free(frame.rgba)`。当前采用 CPU
映射和复制，不是 GPU 零复制。实现检查分配长度、平面、偏移和步长，裁去解码器
填充，并应用 surface 旋转／翻转；每个维度限制为 4096。支持 RGBA/BGRA/RGBX 及
8 位 YUV420 平面／半平面格式，转换支持 BT.601/709 的有限／全范围。HDR、10 位
以及未知颜色空间／格式明确失败。缺少颜色空间元数据时，720 行及以上按有限范围
BT.709 处理，其余按有限范围 BT.601 处理。

失败返回负数 `OHAbility_Error` 或原生平台错误码；仅 `ReadFrame` 使用正数 1 表示
没有新帧。关闭后不可再次调用。

`scripts/test-video.sh` 以 ASAN/UBSAN 检查像素边界和转换，并用 NDK double 运行
真实 facade，覆盖部分打开失败清理、数据源生命期、关闭时回调抑制及帧所有权。
宿主检查不能证明设备媒体服务可用。Ability Go 集成示例另有真实解码像素及 MyGo
界面探针；实际结论以其产物和运行记录为准。

生命周期依据平台的 [AVPlayer 视频指南](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/using-ndk-avplayer-for-video-playback/)
及[原生资源所有权指南](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/native-common-mistakes/)。
