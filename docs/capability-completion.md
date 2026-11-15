# Capability additions, 2026-11-15

[简体中文](capability-completion.zh-CN.md) · [Development](development.md)

These additions support the Viva/MyGo adapters without importing either framework into Ability C.
The paired Rust/ArkTS contracts are the source of truth; regeneration now covers 23 plugins,
225 named objects, 149 actions and 32 events. Existing notification and cookie actions remain intact.

The follow-up uses Ability commit `e0f8fa8` ([PR #128](https://github.com/harmony-contrib/openharmony-ability/pull/128)) for the new default-store actions.

## Public interfaces

| Interface | Behavior and limits |
| --- | --- |
| `OHAbility_StartDragWithEntries` | Routes to the actual mounted window. Each entry carries a UDMF type, owned binary bytes and an item/record index. At most 4096 entries, 16 MiB total, type IDs up to 255 bytes, source item indices below 1024. HTML uses typed UDMF HTML. Existing `StartDrag` remains available. |
| Drag events | Deep-copy type names and binary data, including embedded zero bytes. Consumers release events through the existing event clear API. Legacy text/file summaries remain available; text, file URI, hyperlink, HTML and custom representations retain their record grouping. Raw URI lists preserve multiple URLs and comments; single file/link items also carry a typed native alias. Structured entries suppress duplicate legacy summary records. |
| `OHAbility_SystemPointer_Get` | API 20 pointer location with display ID; rejects unavailable/nonfinite data. Native service requires a physical pointer and platform focus eligibility. This does not manufacture virtual desktop origins. |
| `OHAbility_Webview_BindStream` | API 20 custom scheme handler: URL, method, repeated headers, upload bytes, cancellation and chunked responses. Declare/register schemes before engine/controller creation. Bindings and userdata have module lifetime. |
| `OHAbility_WebStream_*` | Respond, write (up to 64 KiB per call), finish/fail. Expired tokens fail. Callback arguments are borrowed until callback return. Request uploads are buffered with a 64 MiB aggregate native capacity budget and 32 active requests; header limits are 1024 fields / 1 MiB. Response data is forwarded without accumulating the full response. ArkWeb downstream buffering is not a socket backpressure guarantee. HEAD/204/304 response bodies are suppressed. |
| `OHAbility_Webview_BindDuplex` | New pull-upload contract: receive headers immediately, read on a worker via `ReadUpload`, close unread uploads independently of responses. One 64 KiB buffer per active request; no fixed total upload length or 32-request ceiling. Legacy `BindStream` retains its compatibility limits. |
| Native video frames | `VideoAcquireFrame` yields a reference-counted consumer-buffer lease, valid after player close. `CopyRGBA` supports 8-bit, P010/P010-VU and RGB10A2; PQ/HLG and wide-gamut input converts to the SDR RGBA8 contract. `UploadGL` imports an EGLImage/external texture and converts on GPU, with no CPU pixel mapping; it is a GPU copy, not end-to-end zero-copy or HDR display preservation. GL state is restored, and GPU reads finish before imported resources are destroyed. CPU fallback remains available. |
| Generated default Web data | Separate resource-cache (RAM/disk, API 18), JavaScript storage and HTTP-auth operations. They do not promise CacheStorage, HSTS, DRM, service-worker removal or a selective data-kind mask. No controller is required. |
| Generated system-state | PAC evaluation of the system configuration, full preferred language list. Consumers must preserve PAC directive order. |
| Generated notification | Numeric badge count and separate avatar action preserve the old ABI. `ShowSocial` reuses the avatar request (avatar optional) and selects SOCIAL_COMMUNICATION through the paired Ability action. Actual silent flags require API 23+. Category and image do not establish an OS conversation identity. |
| Generated WebView | Default-cookie list/set/clear actions work without a controller. They use the application default store, not independent named profiles. |

Enable only the needed CMake plugin options. `system-state` links `ohinput` and `net_connection`;
`webview` owns `stream.c` and its ArkWeb dependency. Core-only configurations link neither plugin.
`CancelAll` retires all stream requests in this native module; it does not destroy bindings.
Callers must keep callbacks/userdata valid for the module lifetime and must not retain borrowed inputs.

## Verification and remaining runtime work

On macOS with DevEco API 26: generated-source check, core and plugin ASAN tests,
stream ASAN/UBSAN tests, and full/trimmed/core-only arm64 native builds passed.
The stream suite covers POST upload chunks, repeated response headers, MIME/charset,
responses larger than 64 MiB, HEAD, inline cancellation and callbacks arriving after stop.
The Go adapter repository records the representative HAP and its source digests.
Host doubles and cross-compilation do not establish device behavior.

```sh
export OHOS_SDK_NATIVE=/Applications/DevEco-Studio.app/Contents/sdk/default/openharmony/native
scripts/test.sh --asan
scripts/test-plugins.sh --asan
scripts/test-webview-stream.sh
python3 tools/generate-plugins.py build/contract-inventory-ast.json --check \
  --clang-format "$OHOS_SDK_NATIVE/llvm/bin/clang-format"
```

`tests/video_device.c` is an optional developer-shell video probe, expecting a 64x48
MP4 with red then blue one-second segments. It checks file/memory playback, paused seek,
rate/loop controls and close. Build it with the native SDK, `ability/src/video.c` and
`ability/src/video_pixels.c`, `OH_ABILITY_ENABLE_VIDEO`, and the AVPlayer/native image libraries.
Execution on the selected phone was denied by the device shell; it is **not a passed test**.
Do not use this probe as a substitute for signed HAP/UI testing.

No public SDK equivalent was found for forcibly canceling an active native drag gesture,
concealed/no-history clipboard content, or independent named WebView stores. HDR display
preservation and direct decoder-texture sampling remain different from the SDR GPU conversion
path; they must not be labeled system-impossible. The current MyGo picture/rendering contract
and both existing CPU/GL outputs are SDR.

Follow-up host validation covers >80 MiB pull uploads, 40 active requests, canceled/closed
readers and late callbacks, native-frame lifetime after close, P010 channel order/range/bounds,
RGB10A2 alpha, and PQ/HLG tone mapping. `tests/video_shader.py --libraries /path/to/ANGLE`
executes the real shader arithmetic with a host 2D sampler on GLES/Metal: all 12 transforms,
alpha and HDR-to-SDR cases pass. It does **not** validate OHOS EGLImage or YUV allocator behavior.
The matching representative HAP must still pass signed-device testing before other packages.

Transfer functions follow [ITU-R BT.2100](https://www.itu.int/rec/R-REC-BT.2100/en).
The fixed SDR tone-map policy uses a 203-nit input reference and 1000-nit shoulder; it does not
claim dynamic HDR metadata or display calibration. Native import uses the public
[OHOS EGLImage path](https://developer.huawei.com/consumer/en/doc/harmonyos-references/egl/).

`ShowSocial` requires the matching Ability `show-social` action in PR #128. Generated facade/codec ASAN checks and the Go integration arm64 native link passed; notification UI/device validation remains pending.
