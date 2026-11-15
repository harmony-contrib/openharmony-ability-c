# 原生视频

[English](video.md) | 简体中文

新增 `VideoNativeFrameGetColorInfo`，无需 GL 上下文或像素映射即可读取传递函数与色域，
供宿主在导入帧之前选择呈现格式。错误与 SDR 元数据分别返回。

`VideoNativeFrameUploadGLWithOptions` 的 `EXTENDED_SRGB` 输出写入已有的
RGBA16F／RGBA32F 纹理，保留 HDR 亮度和色域转换后的负值／超出 1 的分量，采用
预乘 alpha。8-bit／整数目标明确拒绝，不能静默截断高光。`reference_white_nits`
范围为 1–10000，定义 RGB 1 对应的亮度；`hlg_peak_nits` 范围为 400–10000，定义
HLG 参考显示峰值。HLG 使用零参考黑位和
[BT.2100-3 表 5／注 5f](https://www.itu.int/rec/R-REC-BT.2100) 的亮度 OOTF 与 gamma。
输出没有色调映射或色域裁剪；PQ 输入限定在标称 [0,1]，HLG／sRGB／线性输入保留
有符号的范围余量。原 `UploadGL` 继续输出 SDR，使用 203 nit 参考白和 1000 nit
HLG 参考峰值。宿主仍须协商窗口缓冲格式、转换并标记输出颜色空间；新增转换接口
本身不等于 HDR 显示已经接通。

`tests/video_shader.py --libraries <ANGLE目录> --sdk-native <native SDK>` 会在真实
宿主 GLES 执行转换与 C 上传函数，检查浮点高光、宽色域、alpha、参考亮度边界、
目标格式拒绝、状态恢复和释放。导入器／external sampler 使用仅测试的 2D 替身，
这些结果不证明 OHOS allocator、external OES 或设备 HDR 呈现。

启用 `OH_ABILITY_ENABLE_VIDEO` 并包含 `oh_ability_video.h`。该可选能力链接
AVPlayer、NativeImage、NativeBuffer、native media core 和 codecbase；调用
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

原生帧采用引用计数：`AcquireFrame` 返回一个拥有的引用，所有 `Retain` 都需要配对
`Release`。保留的帧在播放器关闭后仍有效。消费者可以选择三条路径：

- `CopyRGBA`／`ReadFrame` 映射并复制为紧密排列的预乘 RGBA8，使用后释放像素。
  检查分配长度、平面、步长、填充及旋转／翻转；支持 RGBA/BGRA/RGBX、8 位 YUV420、
  P010/P010-VU、RGB10A2。PQ／HLG 和广色域转换为 SDR，不保留 HDR 显示效果。
  未知格式／颜色空间明确失败。
- `UploadGL` 将解码帧导入 EGLImage／external OES 纹理，再经 GPU 转换写入调用方的
  RGBA8 纹理。没有 CPU 像素复制，但仍有 GPU 转换 pass，输出仍为 SDR。
- `ImportGL` 返回可直接采样的 `VideoGLFrame`，不分配中间颜色缓冲、不绘制转换 pass。
  `GetInfo` 提供 external 纹理、可见尺寸、裁剪、旋转／翻转、传递函数、色域和 RGB 范围。
  渲染器必须使用 `samplerExternalOES` 并正确处理这些信息与输出颜色空间。导入到释放
  期间必须保持创建时的 EGL context 有效且 current，通常限定在一次渲染调用内。
  `VideoGLFrameRelease` 等待 GPU 读取结束后释放生产者缓冲；context 不匹配时返回
  NOT_READY 且不消费句柄，应恢复原 context 后重试。导入保留 GL 绑定；释放会删除
  返回的纹理，调用方应先恢复自己改变的绑定。

API 22+ 在缓冲区颜色元数据不可用时读取所选视频轨道信息。准备过程是异步的，
worker 会在获取帧时重试，并将结果复制到每个帧引用中，关闭播放器后仍有效。
已知源颜色属性按其实际值处理，不认识的传递函数／色域组合明确拒绝。已映射的
紧密 RGB 分配缺少平面描述时使用原生字节步长；YUV 仍要求真实平面布局。
Ability Go 已在 DevEco 模拟器验证 CPU 解码路径，GLES 呈现仍需单独验收。

每个维度限制为 4096。源和缓冲区均未指定颜色属性时，720 行及以上按有限范围 BT.709，
其余按有限范围 BT.601。外部采样器契约见
[OES_EGL_image_external_essl3](https://registry.khronos.org/OpenGL/extensions/OES/OES_EGL_image_external_essl3.txt)。
直接导入 API 本身不代表框架已完成零复制或 HDR 保真，仍需渲染器接线和设备验证。

失败返回负数 `OHAbility_Error` 或原生平台错误码；仅 `ReadFrame` 使用正数 1 表示
没有新帧。关闭后不可再次调用。

`scripts/test-video.sh` 以 ASAN/UBSAN 检查像素边界和转换；GL double 覆盖导入失败、
状态恢复、元数据、context 不匹配以及原始帧释放后的持有期，并用 NDK double 运行
真实 facade，覆盖部分打开失败清理、数据源生命期、关闭时回调抑制及帧所有权。
宿主检查不能证明设备媒体服务可用。Ability Go 集成示例另有真实解码像素及 MyGo
界面探针；实际结论以其产物和运行记录为准。

生命周期依据平台的 [AVPlayer 视频指南](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/using-ndk-avplayer-for-video-playback/)
及[原生资源所有权指南](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/native-common-mistakes/)。
