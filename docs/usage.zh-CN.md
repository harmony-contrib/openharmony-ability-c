# OpenHarmony Ability C 使用指南

[English](usage.md) | 简体中文 · [README](../README.zh-CN.md)

## 1. 准备宿主工程

使用 DevEco 官方 **Native C++** 模板创建工程，或从[插件示例](../example/plugins/README.zh-CN.md)
开始。业务 C/C++ 源码放在 `entry/src/main/cpp`，通过 CMake 链接本仓库，框架保留在 `ability/`。
示例通过同级 `openharmony-activity` 仓库解析 ArkTS 包，版本需匹配根 README 中的契约基线。
单独编译 C 库不需要该仓库。

在模板创建 `entry` target 后，只链接需要的插件：

```cmake
set(OH_ABILITY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_PERMISSION ON CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_URL ON CACHE BOOL "" FORCE)
add_subdirectory("/path/to/openharmony-ability-c" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
target_link_libraries(entry PRIVATE openharmony::ability
    openharmony::plugin_permission openharmony::plugin_url)
```

target 会传递头文件路径、功能宏和 SDK 依赖。具体插件及示例默认关闭，
`OH_ABILITY_ALL_PLUGINS=ON` 只提供初次配置的默认值，已有单项 cache 优先。
Statusbar 自动链接 menu，screenshot 自动链接 WebView；链接不会注册桥接声明，依赖仍需显式注册。
Continuation 没有 ArkTS factory，screenshot 共用 WebView factory，22 项能力见[插件目录](../plugins/README.zh-CN.md)。

## 2. 注册 native module

保留模板的 module descriptor、构造函数及已有导出。将下面的 C 函数加入 `entry` 的源码，
在 `napi_init.cpp` 中以 C linkage 声明，并在已有 `Init` 回调末尾调用它，替换最后的 `return exports`：

```c
#include <oh_ability.h>
#include <oh_ability_permission.h>
#include <oh_ability_url.h>

static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    *state = NULL;
    return 0;
}

static void app_event(void *state, const OHAbility_Event *event) {
    (void)state;
    (void)event; /* 在这里处理 surface、输入及生命周期事件。 */
}

napi_value RegisterAbility(napi_env env, napi_value exports) {
    if (OHAbility_RegisterModule(env, exports) != OH_ABILITY_ERROR_OK ||
        OHAbility_Permission_RegisterPlugin(NULL, NULL) != OH_ABILITY_ERROR_OK ||
        OHAbility_Url_RegisterPlugin(NULL, NULL) != OH_ABILITY_ERROR_OK) {
        napi_throw_error(env, NULL, "Ability registration failed");
        return NULL;
    }
    const OHAbility_AppCallbacks callbacks = {
        .init = app_init,
        .event = app_event,
    };
    if (OHAbility_StartApp(&callbacks) != OH_ABILITY_ERROR_OK) {
        napi_throw_error(env, NULL, "Application callback registration failed");
        return NULL;
    }
    return exports;
}
```

在 `napi_init.cpp` 声明 `extern "C" napi_value RegisterAbility(napi_env env, napi_value exports);`，
已有 `Init` 的最后一行改为 `return RegisterAbility(env, exports);`。若新 C 文件名为 `ability_entry.c`，
通过 `target_sources(entry PRIVATE ability_entry.c)` 加入编译。

`OHAbility_StartApp` 注册回调，直到第一个 surface 创建后才启动应用线程。`init` 和 `event`
必填，`iterate` 和 `quit` 可选。这些回调在应用线程执行，不在 N-API 主线程执行。
提供 `iterate` 时空闲循环会调用它，避免无意义忙循环或阻塞退出。session 销毁会 join 应用线程，
所以 `quit` 不能等待主线程工作。

每次 module 初始化只注册一次框架导出，再在 Ability `init` 前注册插件和可选 host hook。
宿主活跃时注册表被冻结。descriptor 和 handler 表会复制，native userdata 必须在 module 生命周期内有效。

## 3. 装配 ArkTS

在应用 `oh-package.json5` 安装匹配的 `@ohos-rs/ability` 和插件 HAR。对于仓库内插件示例，
在 C 仓库根目录执行：

```bash
ohpm-rs install --prefix "$PWD/example/plugins"
```

此命令使用同级源码 workspace；`ohpm-rs` 安装方式见宿主仓库开发说明。独立业务也可以使用
版本匹配的已打包 HAR，不能混用不兼容的 action/typeName 契约。

继承 `NativeAbility`，将选中的 factory 合入注册表：

```ts
import { LazyPlugin, NativeAbility } from "@ohos-rs/ability";
import { PermissionPlugin } from "@ohos-rs/ability-plugin-permission";
import { UrlPlugin } from "@ohos-rs/ability-plugin-url";

export default class EntryAbility extends NativeAbility {
  public moduleName: string = "entry";
  public defaultPage: boolean = false;
  public bridgePlugins = [
    new LazyPlugin(() => new PermissionPlugin()),
    new LazyPlugin(() => new UrlPlugin()),
  ];
}
```

`defaultPage=false` 时，通过受保护的 `loadWindowStageContent` hook 加载业务页面，见
[示例 Ability](../example/plugins/entry/src/main/ets/entryability/EntryAbility.ets)。在页面挂载
`DefaultXComponent({ moduleName: "entry" })`，名称需与 N-API descriptor 及 `libentry.so` 一致。
保留基类生命周期链，扩展生命周期时调用 `super`，不要替换宿主生命周期或组件回调。

每个 session 使用新插件实例。factory 的 ID、执行模式、所需 context 必须与 native 声明完全一致，
宿主会强校验。`LazyPlugin` 只有被 native 注册表选中才实例化。若还要减少 HAR 打包体积，需同时删除
无用 factory import 和包依赖。Clipboard、notification 要配置业务 MIME type/scheme；
account、updater 及特权能力需要实际应用的平台配置。

## 4. 发起具名调用

使用插件头文件，不手工拼接字符串路由。下面函数可在 Ability context 就绪后的应用 worker 调用。
请求前先在应用 manifest 声明 CAMERA 权限：

```c
#include <oh_ability_permission.h>
#include <stdio.h>

static void camera_result(int status, const OHAbility_PermissionResponsePayload *result,
                          const char *error, void *userdata) {
    (void)userdata;
    if (status != OH_ABILITY_ERROR_OK) {
        fprintf(stderr, "permission: %s (%d)\n", error ? error : "cancelled", status);
        return;
    }
    if (result->codes.length == 1 && result->codes.data[0] == 0) {
        puts("Camera permission granted");
    } else {
        puts("Camera permission denied or unexpected result");
    }
}

int RequestCamera(void) {
    const char *names[] = { "ohos.permission.CAMERA" };
    const OHAbility_PermissionRequestPayload request = {
        .permissions = { .data = names, .length = 1 },
    };
    return OHAbility_Permission_Request(&request, NULL, camera_result, NULL);
}
```

异步 facade 在返回前深拷贝请求，栈上字符串和数组随后可以离开作用域。立即返回负值表示不会执行
completion，调用方需处理错误并释放自己的回调状态。返回 `OK` 后，completion 在 N-API 主线程
恰好执行一次，取消也会回调。不要阻塞该线程。结果及错误字符串仅在回调期间借用。
传输成功仍可能包含权限拒绝、`accepted=false` 或其他平台否定结果，业务必须检查。

异步 action 还提供 `<Action>Promise(env, request, options)`，用于活跃的主线程 N-API 回调。
App-control 提供主线程同步和 `FromWorker` 版本；worker 同步调用会阻塞 worker，不能在 N-API
主线程等待这个 worker 完成。

`options=NULL` 选择与 Rust facade 一致的默认超时；传入非 NULL 且 `timeout_ms=0` 则显式选择
宿主默认值 15 秒。权限默认 60 秒；文件对话框、交互登录和窗口提示默认 300 秒；通知发布 120 秒；
WebView 快照、截图和取色 60 秒。详见 [API.md](../plugins/API.md)。

## 5. 管理 native 数据所有权

| 数据 | 有效期 / 释放方式 |
| --- | --- |
| 请求字符串、数组及结构体 | 借用至调用返回，异步 facade 会复制 |
| completion 结果及错误 | 回调内借用，保留前 Clone |
| `<Type>_Clone` 结果 | 自有深拷贝，使用 `<Type>_Destroy` 释放 |
| 自有栈上输出 | `<Type>_Clear` 释放嵌套字段并清零 |
| 配置快照 | 复用前调用 `OHAbility_FreeConfiguration` |
| `Copy*` / `Take*` 字符串快照 | `free()`；Take 会清空原槽位 |
| 已 Acquire 的 native window | `OHAbility_ReleaseNativeWindow` |
| 应用事件字段 | 仅事件回调期间借用 |
| 成功取得的 `OHAbility_PollEvent` 输出 | 始终调用 `OHAbility_FreeEvent` |

请求先零初始化。可选字段用 `has_<field>` 加 native 值表示，区分缺失与 false/0/空值。
字符串为不含嵌入 NUL 的 UTF-8，列表为带长度的类型化指针。不能对借用输入或回调结果直接
Clear/Destroy；复用已有自有输出前先 Clear。worker 只能保存复制后的 native 数据，不能保存
`napi_env`、N-API 值/引用、ArkTS 对象或 JS 回调。销毁时的取消回调只做 native 清理。

反向事件 handler 接收 native 请求和 typed `reply`，必须在返回前同步回复一次，reply context
不能逃逸；需保留请求时先 Clone。默认行为允许导航、拒绝下载/新窗口、确认通知类事件，
需要准入决策时由应用显式配置 handler。

## 6. 遵守 session 与图形生命周期

宿主先打开桥接传输，再挂载渲染。组件消失本身不关闭 bridge session。一个 module 不能同时挂载
两个组件，多组件或窗口使用不同 module；过期 owner 无法销毁替换后的 session 或挂载。

收到 `SURFACE_DESTROYED` 后停止渲染，native-window 引用只保护对象，不延长 surface 生命周期。
session 销毁会取消调用、停止并 join 应用、卸载渲染并释放快照。路径 getter 字符串借用到 session
销毁，外部读者必须提前停止。handler 注册跨 session 重建保留，显式订阅和快捷键注册按需在
生命周期 hook 中重新建立。

外部主线程渲染器可以用 `OHAbility_PollEvent` 和 `OHAbility_SetHostCallbacks` 代替
`OHAbility_StartApp`，两种事件消费模式不能混用。`before_render_detach` 必须在 NodeContent
移除 surface 前释放图形资源。hook 在框架 mutex 外调用，环境销毁时可能收到 `env=NULL`，
此时只能释放 native 资源。`main_thread_event` 返回 true 表示已同步消费事件，返回 false
保留队列投递，见[SDL 适配器](../example/sdl3-ohos/README.zh-CN.md)。

ResourceManager 在活跃的反向回调中转换，只保留 native Acquire/Release lease，通过 Visit
串行执行 SDK 操作；即使 session 已销毁仍要释放已获取的 lease，rawfile 工作在 Visit 内完成。
WebView scheme 必须在引擎初始化前声明，protocol 和 proxy 尽量在 controller 创建前绑定；
后续新增需显式调用 `OHAbility_Webview_InstallNativeServices` 并处理 completion。
Native protocol IO 在 ArkWeb 线程执行，回调必须线程安全，userdata 保持 module 生命周期。
详见[native helper 说明](../plugins/README.zh-CN.md)。

## 7. 构建、运行与排查

插件示例默认选择全部 22 项库。为 **HAP** 构建选择插件时，在 `entry/build-profile.json5` 的
`buildOption.externalNativeOptions.arguments` 中设置，例如：

```json5
"arguments": "-DABILITY_EXAMPLE_PLUGINS=permission;url"
```

只使用 core 时设 `-DABILITY_EXAMPLE_PLUGINS=`。这是现有 profile 中的字段片段，不能替换整个
profile。`scripts/build.sh --plugins=...` 只影响本次独立 native 构建。通过 DevEco 配置本地签名，
再构建安装 `entry`；仓库不保存签名凭据。两个官方模板示例共用 bundle ID，安装会相互替换。

| 现象 | 检查项 |
| --- | --- |
| 找不到 SDK | `OHOS_SDK_NATIVE` 指向包含 `build/cmake/ohos.toolchain.cmake` 的目录 |
| 头文件/target 缺失 | 在 `add_subdirectory` 前启用插件，并链接公开 target |
| 插件声明被拒绝 | native 与 factory 的 ID/mode/contexts、源码基线是否一致 |
| `NOT_READY` | session/所需 context 是否就绪、插件是否注册、是否需要 surface |
| 没有 completion | 检查立即返回值，拒绝时不安排回调 |
| 被拒绝或返回 false | manifest、用户授权、设备能力和应用平台配置 |
| 销毁时死锁 | 主线程/worker 循环等待，或 `quit` 等待主线程 |
| 裁剪后仍保留插件 | CMake cache、独立的 HAP 参数、HAR import 和包依赖 |
| SDL 源码不匹配 | 使用固定提交，补丁会校验精确标记 |

服务覆盖和模拟器限制见[插件验证记录](../example/plugins/VALIDATION.md)及
[SDL 验证记录](../example/sdl3-ohos/VALIDATION.md)。保持跳过 Vulkan 渲染与 SDL GPU 运行时测试。
