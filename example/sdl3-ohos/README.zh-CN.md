# SDL3 官方 OpenHarmony 后端示例

[English](README.md) | 简体中文 · [使用指南](../../docs/usage.zh-CN.md)

工程来自 DevEco Studio 26.0.0.821 的官方 **Native C++ 模板**，使用配套 FreeMarker 2.3.34
渲染，并非 IDE 向导生成。[TEMPLATE-ORIGIN.json](TEMPLATE-ORIGIN.json) 记录模板路径、参数及 SHA-256。
保留 Hello World 页面和 native `add(2, 3)`，点击文字还会触发 SDL 文本输入。

目录遵循标准 DevEco 布局：`AppScope`、`entry`、`hvigor` 及工程 profile。
**所有 native 接入逻辑直接放在 `entry/src/main/cpp`**，CMake 链接根目录 `ability/`，不复制或迁移框架。

SDL 来自 libsdl-org/SDL 官方仓库，固定提交 `7080301cf85a06dc0936ed63b5844b6371e47d2e`
（3.5.0 开发版本），archive SHA-256 为
`80fd0ab64efea456f66f41b2b83c25309783f5000fb014930ef362cf70f969dd`。
稳定版 3.4.18 软件渲染示例保留在 `../sdl3`。

## 构建

使用 DevEco 打开本目录，ArkTS 依赖要求同级 `openharmony-activity/native_ability` 源码。
运行 `ohpm install`，配置本地调试签名后构建运行 `entry`。仓库 profile 不保存签名凭据。
bundle 为 `com.ohos.ability_demo`，安装会替换使用相同 ID 的其他示例。

在 C 仓库根目录只构建 native module：

```bash
scripts/build.sh --example=sdl3-ohos --minimal
# 可选的离线源码覆盖，必须使用匹配固定提交。
scripts/build.sh --example=sdl3-ohos --minimal --sdl-source=/path/to/pinned/SDL
```

输出 `build/arm64-v8a/sdl3-ohos/libentry.so`，不生成 HAP。native API 按 API16+ 配置，
DevEco 应用 profile 面向 API20。

在 `entry/build-profile.json5` → `buildOption.externalNativeOptions.arguments` 中通过
`-DSDL_OHOS_SAMPLE=<name>` 选择**未修改的 SDL 官方程序**：

| 名称 | 固定 SDL 源码路径 |
| --- | --- |
| `primitives`（默认） | `examples/renderer/02-primitives/primitives.c` |
| `playback` | `examples/audio/01-simple-playback/simple-playback.c` |
| `recording` | `test/testaudiorecording.c` |
| `camera` | `examples/camera/01-read-and-draw/read-and-draw.c` |
| `clipboard` | `examples/misc/02-clipboard/clipboard.c` |
| `locale` | `examples/misc/03-locale/locale.c` |
| `power` | `examples/misc/01-power/power.c` |
| `asyncio` | `examples/asyncio/01-load-bitmaps/load-bitmaps.c` |
| `snake` | `examples/demo/01-snake/snake.c` |

CMake 将官方 PNG/WAV 复制到 `resources/rawfile`，生成资源不入库。工程声明 camera 和 microphone
权限，仅 recording 主动请求 microphone，camera 访问由 SDL 官方后端请求。

## 嵌入改动

`patch_sdl.py` 校验精确源码标记，在构建副本中应用明确标记的修改，不修改原下载目录：

- NativeAbility 持有生命周期、module 注册和 XComponent 回调，SDL 不替换 UIAbility 原型，不注册第二个 N-API module。
- 宿主提供有引用的 native window，真实 `openharmony` video 后端管理 EGL/GLES、renderer 和输入，渲染固定为 `opengles2`。
- `driver.c` 在 N-API 主线程通过 SDL 主回调分发器调用官方 `SDL_AppInit/Event/Iterate/Quit`，
  包括即时生命周期事件，不进入 `libmain.so` launcher，示例结束不调用 `exit()`。
- 关键生命周期在原始 N-API 回调中同步消费，不依赖后台 timer；其他事件由 `OHAbility_PollEvent`
  取得。适配真实 touch、keyboard、mouse、wheel、focus、resize 和应用状态，多点触控保留变化 contact 身份。
- 光标连接官方 pointer 服务并提供默认 cursor，修正 screen-saver/keep-screen-on 布尔语义。
- pre-detach 在 NodeContent 移除 surface 前退出 SDL、释放 EGL；session dispose 清理平台引用、
  TSFN、locale/display listener 和资源管理器；异步权限/IME 回调拒绝过期 generation。
- 该示例关闭框架 native IME，由 SDL 官方后端管理自己的 IME controller；其他应用仍可使用框架应用线程模型。

这些是本地嵌入扩展，不是上游 SDL API。官方后端当前每个 SDL 实例支持一个 native window，
本示例只挂载一个 component/module。

## 验证

`-DSDL_OHOS_VERIFY=ON` 额外编译独立于官方示例源码的 `cpp/smoke.c`，通过链接 wrapper
观察 PCM 读写、camera frame、剪贴板写入与 GLES 像素回读。资源/文件、异步 IO、线程、semaphore、
timer、时间、dlopen、locale、power、display 和 theme 结果写入 `SDL3OHOS` 日志。

设备结果与限制见 [VALIDATION.md](VALIDATION.md)：camera 画面格式/旋转和指针恢复仍部分通过，
剪贴板读取受系统权限限制。按用户要求跳过 Vulkan 渲染和 SDL GPU 测试。

自有适配代码使用根目录双许可证；SDL、官方示例、资源及 DevEco 模板保留各自条款，
见[第三方说明](../../THIRD_PARTY_NOTICES.md)。
