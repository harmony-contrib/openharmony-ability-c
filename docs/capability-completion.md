# Capability additions, 2026-11-15

[简体中文](capability-completion.zh-CN.md) · [Development](development.md)

These additions support the Viva/MyGo adapters without importing either framework into Ability C.
The paired Rust/ArkTS contracts are the source of truth; regeneration now covers 23 plugins,
223 named objects, 143 actions and 32 events. Existing notification and cookie actions remain intact.

## Public interfaces

| Interface | Behavior and limits |
| --- | --- |
| `OHAbility_StartDragWithEntries` | Routes to the actual mounted window. Each entry carries a UDMF type, owned binary bytes and an item/record index. At most 128 entries, 16 MiB total, type IDs up to 255 bytes, source item indices below 128. HTML uses typed UDMF HTML. Existing `StartDrag` remains available. |
| Drag events | Deep-copy type names and binary data, including embedded zero bytes. Consumers release events through the existing event clear API. Legacy text/file summaries remain available; custom representations retain their record grouping. |
| `OHAbility_SystemPointer_Get` | API 20 pointer location with display ID; rejects unavailable/nonfinite data. Native service requires a physical pointer and platform focus eligibility. This does not manufacture virtual desktop origins. |
| `OHAbility_Webview_BindStream` | API 20 custom scheme handler: URL, method, repeated headers, upload bytes, cancellation and chunked responses. Declare/register schemes before engine/controller creation. Bindings and userdata have module lifetime. |
| `OHAbility_WebStream_*` | Respond, write (up to 64 KiB per call), finish/fail. Expired tokens fail. Callback arguments are borrowed until callback return. Request uploads are buffered with a 64 MiB aggregate native capacity budget and 32 active requests; header limits are 1024 fields / 1 MiB. Response data is forwarded without accumulating the full response. ArkWeb downstream buffering is not a socket backpressure guarantee. HEAD/204/304 response bodies are suppressed. |
| Generated system-state | PAC evaluation of the system configuration, full preferred language list. Consumers must preserve PAC directive order. |
| Generated notification | Numeric badge count, separate avatar action preserving the old ABI. Actual silent flags require API 23+. Avatar is an image, not an OS conversation identity. |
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
concealed/no-history clipboard content, or independent named WebView stores. Existing video
output is CPU RGBA8; HDR/10-bit preservation and GPU zero-copy remain unsupported.
