# Native video

English | [简体中文](video.zh-CN.md)

Enable `OH_ABILITY_ENABLE_VIDEO` and include `oh_ability_video.h`. The optional
target links AVPlayer, NativeImage, NativeBuffer, native media core and codecbase. It starts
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

Native frames are reference-counted decoder-buffer leases: `AcquireFrame` returns
one reference, and `Retain`/`Release` balance every owner. A retained frame remains
valid after closing the player. Consumers choose one of these paths:

- `CopyRGBA` / `ReadFrame` map and copy into tightly packed premultiplied RGBA8;
  free the returned pixels. They validate allocation sizes, planes and strides,
  crop padding and apply rotation/flip. Inputs include RGBA/BGRA/RGBX, 8-bit YUV420,
  P010/P010-VU and RGB10A2. PQ/HLG and wide gamut are converted to SDR, not preserved
  as HDR display output. Unknown formats/colorspaces fail explicitly.
- `UploadGL` imports an EGLImage/external OES texture and converts it into the
  caller's existing RGBA8 texture. It avoids CPU pixel copies but uses a GPU
  conversion pass. This compatibility path still outputs SDR.
- `UploadGLWithOptions` with `EXTENDED_SRGB` writes premultiplied extended
  sRGB into a renderable RGBA16F/RGBA32F texture. It preserves HDR luminance and
  negative/out-of-range components from gamut conversion. An 8-bit or integer
  destination is rejected. `reference_white_nits` (1–10000) defines what RGB 1
  means; 203 is the default here. `hlg_peak_nits` (400–10000) selects the HLG
  reference display, using the luminance-dependent OOTF and system gamma in
  [BT.2100-3, Table 5 / Note 5f](https://www.itu.int/rec/R-REC-BT.2100).
  HLG uses reference black zero; this converts into the working space and does
  not adjust to a physical display's black level. There is no output tone
  mapping or gamut clipping. PQ input is bounded to its nominal [0,1] domain;
  HLG, sRGB and linear inputs retain signed range headroom. The caller still
  has to negotiate the window format and convert/tag its presentation buffer.
- `ImportGL` returns an owned `VideoGLFrame` for direct GLES3 sampling, without
  allocating a color buffer or drawing a conversion pass. `GetInfo` supplies the
  external texture name/target, visible size, crop, orientation, transfer, gamut
  and RGB range. The renderer must use `samplerExternalOES`, apply this metadata
  and choose an appropriate output color space. It must hold the creating EGL
  context current until `VideoGLFrameRelease`, normally within one render call.
  Release completes queued GPU reads before returning the producer buffer. A
  wrong-context release returns NOT_READY without consuming the handle; restore
  the creating context and retry. Import preserves GL bindings; release deletes
  the returned texture, so callers must restore any bindings they changed.

`VideoNativeFrameGetColorInfo` reads the same transfer/gamut metadata without
requiring a GL context or mapping pixels, so an adapter can choose its output
before importing a frame. It reports errors separately from an SDR result.

On API 22+, unavailable allocator color metadata can fall back to the selected
video track description. Preparation is asynchronous, so the worker retries the
query when acquiring a frame and copies the description into each frame lease.
It remains valid after closing the player. Supported source color metadata is
used explicitly; unknown transfer/gamut combinations are rejected. Packed RGB
allocations with no plane descriptors use the native byte stride, while YUV
still requires the allocator's plane layout. These paths have been exercised by
Ability Go's DevEco emulator CPU decode probes; GLES presentation remains a
separate runtime check.

The core `oh_ability_window_color.h` facade provides
`OHAbility_NativeWindowSetColorSpace` for a caller-owned window. It tags encoded
sRGB, Display P3 or BT.2020 PQ pixels, and sets the HDR type to HDR10 for PQ.
Selecting sRGB or P3 clears a previous HDR type with `OH_VIDEO_NONE` (API 13+).
It neither creates an EGL surface nor chooses its precision: callers must
negotiate a compatible format, render matching encoded values and serialize
window access with drawing and disposal. Errors preserve the native status;
a partially configured window must not be presented until configuration succeeds.
It does not invent mastering-display or content-light metadata. Host regression
checks for transitions and native failures are in `scripts/test-window-color.sh`.

Dimensions are limited to 4096 per axis. When color metadata is absent, the
fallback is limited-range BT.709 at 720 lines or higher, BT.601 otherwise. The
external sampler contract follows
[OES_EGL_image_external_essl3](https://registry.khronos.org/OpenGL/extensions/OES/OES_EGL_image_external_essl3.txt).
The direct view API alone does not prove a consuming framework renders zero-copy
or preserves HDR; those require renderer wiring and device validation.

Failures return negative `OHAbility_Error` values or native platform codes.
Only `ReadFrame` uses positive 1 for an empty queue. Calls after close are invalid.

`scripts/test-video.sh` runs ASAN/UBSAN pixel bounds/conversion tests and an NDK
double against the real facade, including partial-open cleanup, source lifetime,
callback suppression and frame ownership. A GL double covers import failures,
state restoration, metadata, context mismatch and release after the original
frame is dropped. These host checks do not validate the
device media service. The Ability Go integration example supplies separate real
decoded-pixel and MyGo UI probes; consult its recorded artifact/runtime results.

`tests/video_shader.py --libraries <ANGLE directory> --sdk-native <native SDK>`
also executes the C upload against real host GLES with a test-only 2D importer.
It checks floating-point output, rejection of normalized destinations, GL state
restoration and cleanup. The shader reference checks cover PQ/HLG, wide primaries,
signed components, alpha, reference-white/HLG-peak boundaries and SDR regressions.
This does not validate external OES, an OHOS allocator, or HDR presentation.

The lifecycle follows the platform's [AVPlayer video guide](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/using-ndk-avplayer-for-video-playback/)
and [native resource ownership guidance](https://developer.huawei.com/consumer/en/doc/harmonyos-guides/native-common-mistakes/).
