# Native video

English | [简体中文](video.zh-CN.md)

Enable `OH_ABILITY_ENABLE_VIDEO` and include `oh_ability_video.h`. The optional
target links AVPlayer, NativeImage, NativeBuffer and native media core. It starts
no player or timer until `OHAbility_VideoOpen`. No ArkTS plugin is required.

Serialize calls on a worker. `Wake` can run on a native thread; only signal the
worker there, never call back into the player or wait for the worker. Opening
prepares asynchronously. Read status after waking, apply controls after ready,
and drain `ReadFrame` until it returns 1 (no frame). Close synchronously releases
the producer before its source, listener, window and consumer.

File and HTTP(S) URL sources require API 20+. In-memory sources require API 21;
older systems return `OH_ABILITY_ERROR_UNSUPPORTED`. Open copies up to 512 MiB of
input bytes. A file descriptor remains owned until close. URL playback requires
`ohos.permission.INTERNET`; availability of codecs and streaming protocols is
determined by the OS. Controls include play/pause, seek, loop, rate 0.125–4 and
volume. Mute is volume zero; a host should retain the requested unmuted volume.

Frames are owned, tightly packed premultiplied RGBA; `free(frame.rgba)` after use.
This implementation maps and copies CPU-readable decoder buffers. It is not a
GPU zero-copy path. It checks allocation size, planes, offsets and strides, crops
decoder padding, and applies the surface rotation/flip. Dimensions are limited
to 4096 per axis. RGBA/BGRA/RGBX and 8-bit YUV420 planar/semiplanar formats are
supported, with BT.601/709 limited/full range conversion. HDR, 10-bit and unknown
color spaces/formats fail explicitly. If color space metadata is absent, the
fallback is limited-range BT.709 at 720 lines or higher, BT.601 otherwise.

Failures return negative `OHAbility_Error` values or native platform codes.
Only `ReadFrame` uses positive 1 for an empty queue. Calls after close are invalid.

`scripts/test-video.sh` runs ASAN/UBSAN pixel bounds/conversion tests and an NDK
double against the real facade, including partial-open cleanup, source lifetime,
callback suppression and frame ownership. These host checks do not validate the
device media service. The Ability Go integration example supplies separate real
decoded-pixel and MyGo UI probes; consult its recorded artifact/runtime results.

The lifecycle follows the platform's [AVPlayer video guide](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/using-ndk-avplayer-for-video-playback/)
and [native resource ownership guidance](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/native-common-mistakes/).
