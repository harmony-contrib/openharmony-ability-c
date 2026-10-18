# Third-party notices / 第三方许可说明

The repository's `MIT OR Apache-2.0` choice applies to project-owned code. It does not replace
licenses or other applicable terms for third-party source, assets, template material, SDKs or
linked packages. The MIT and Apache license texts at the repository root remain unchanged.

本仓库自有代码使用 `MIT OR Apache-2.0`。该选择不替代第三方源码、资源、模板、SDK 或链接依赖
本身的适用条款。根目录 MIT 与 Apache 完整许可正文保持不变。

## SDL

| Component / 组件 | Source / 来源 | Terms / 条款 |
| --- | --- | --- |
| SDL 3.4.18 software example dependency | [release-3.4.18](https://github.com/libsdl-org/SDL/tree/release-3.4.18) | zlib; preserve that release's `LICENSE.txt` |
| SDL official OHOS backend dependency | [7080301cf85a06dc0936ed63b5844b6371e47d2e](https://github.com/libsdl-org/SDL/tree/7080301cf85a06dc0936ed63b5844b6371e47d2e) | zlib; snapshot in [licenses/SDL3.txt](licenses/SDL3.txt) |
| Official callback examples | `examples/` in the pinned SDL tree | Selected source files declare public-domain status in their headers; preserve per-file notices |
| SDL test library / recording program | `src/test/`, `test/` in the pinned tree | Preserve per-file notices and the [test license](licenses/SDL3-test.txt) / [COPYING](licenses/SDL3-test-COPYING.txt) |
| Copied runtime assets | `test/sample.png`, `gamepad_front.png`, `speaker.png`, `icon2x.png`, `sample.wav` | Preserve upstream asset notices, including the WAV attribution below |

SDL copyright: **Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org>**, as recorded in the
pinned upstream license. The full license and test-directory notices above are copied without
changes from that revision. Preserve additional file-specific/dependency notices in a redistributed
SDL source tree, including those in its `LICENSES` directory where applicable.

`sample.wav` is an excerpt of **The Living Proof**, publisher **5 Guys Named Will**,
**Copyright 1996 Will Provost**. SDL's test notice records permission to distribute the sample
with SDL. It is not covered by this project's MIT/Apache choice; preserve the upstream notice
when redistributing the example assets. This repository does not assert a broader asset license.
Other test assets retain their individual upstream notices; do not infer that all assets are
public domain from the sample source-code headers.

SDL is downloaded only for the selected example; generated rawfile assets are not committed.
The OHOS example makes marked local embedding changes with
[patch_sdl.py](example/sdl3-ohos/entry/src/main/cpp/patch_sdl.py). Those changes are not claimed
to be unmodified official SDL. The selected official sample programs are compiled unchanged.

SDL 核心保留 zlib 许可；所选官方示例源码按文件头声明为公有领域，测试程序及资源仍需分别查看
上游声明。`sample.wav` 为 Will Provost 的歌曲片段，上游记录的是随 SDL 分发许可，不能据此认为
本项目对音频授予 MIT/Apache 或更广授权。分发示例资源时保留上述署名和原始 notice。
SDL OHOS 构建副本已标记本地嵌入修改，不能将其描述为完全未修改的官方库。

## DevEco Native C++ templates

The `example/plugins` and `example/sdl3-ohos` project skeletons come from the official templates
bundled with **Huawei DevEco Studio 26.0.0.821**. They were rendered using its bundled FreeMarker
engine rather than created with the IDE wizard. The template paths, original generation
parameters and hashes are recorded in:

- [Plugin example provenance](example/plugins/TEMPLATE-ORIGIN.json)
- [SDL example provenance](example/sdl3-ohos/TEMPLATE-ORIGIN.json)

Generated template source, configuration and resources retain any applicable vendor terms.
The provenance manifests are attribution records, not grants of rights. This repository does
not assign an invented open-source license to vendor template material. No DevEco binaries,
FreeMarker engine or SDK binaries are included here. The example package license fields describe
project-owned integration code and are subject to these third-party exceptions.

两个官方模板示例保留来源记录。模板代码、配置与图像等资源仍受其适用的厂商条款约束；
来源清单不等同授权文件，本仓库不为厂商模板材料自行声明开源许可。示例包的 license 字段
描述本项目自有接入代码，第三方部分按本说明保留原条款。

## Host, SDK and development dependencies

The ArkTS host and plugin HAR sources are provided by
[openharmony-activity](https://github.com/harmony-contrib/openharmony-activity), under its
`MIT OR Apache-2.0` choice. The examples use sibling source dependencies; retain their notices
when packaging HARs. OpenHarmony/HarmonyOS platform SDK libraries and development/test packages
retain their own licenses and distribution terms. Consult the actual locked dependency versions
and their supplied notices when distributing an application.

ArkTS 宿主与插件遵循对应仓库的双许可证；打包 HAR 时保留其 notice。平台 SDK 和开发/测试依赖
保留各自条款，应用分发时需按实际锁定版本附带对应许可。本文件记录本仓库涉及的来源与已知例外，
不将平台能力可用性或模板来源解释为额外授权。
