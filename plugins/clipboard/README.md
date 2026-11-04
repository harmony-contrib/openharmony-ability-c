# Clipboard C plugin

English | [简体中文](README.zh-CN.md)

The generated `oh_ability_clipboard.h` facade preserves the existing typed
bridge protocol. The matching local ArkTS ClipboardPlugin is registration-only;
content operations for new native consumers use `oh_ability_clipboard_native.h`.

Enable `OH_ABILITY_PLUGIN_CLIPBOARD` and link `openharmony::plugin_clipboard`.
The native extension links pasteboard and UDMF; no clipboard HAR is required.
API 13 provides native content/observation, and mode 2 metadata needs API 14.

`Open(0, &status)` owns a read snapshot, `Open(1, &status)` owns a write builder,
and `Open(2, &status)` owns MIME metadata. Always Close a successful Open.
AddRecord precedes Add; Commit copies content into the system pasteboard.
Type strings and SDK record pointers are borrowed only through Close; Read
returns a malloc-owned byte buffer, which the caller frees (length is explicit).
Builders limit records/formats and content size; opaque empty data is rejected.
Plain text and HTML reject embedded NUL. Negative wrapper errors indicate
invalid input, allocation/size failure or unavailable native records; native
error codes otherwise pass through unchanged. Access permission remains an OS
decision and is not simulated by this plugin.

Observer callbacks may run on native service threads. Keep the caller's
userdata alive until Unobserve completes, enqueue application work only, and
never use N-API from the callback. Unobserve cancels subscription before
Destroy triggers the native context finalizer. Snapshot/builders are not
concurrently mutable; serialize their use and commit each builder once.

Plain text and HTML use typed UDS records. Other representations use general
entries: encoded PNG and application MIME payloads can round-trip, but foreign
pixel-map conversion and file-URI authorization need separate integration.
The plugin does not imply that every system clipboard record is readable as a
general entry.

Host bridge tests cover the generated facade and protocol. The native SDK
extension is compiled with the OHOS SDK and must be tested on a device or
emulator; the existing host ASAN suite does not cover those SDK objects.
