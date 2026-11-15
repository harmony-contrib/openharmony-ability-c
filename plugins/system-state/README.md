# Native system proxy

`oh_ability_system_proxy.h` reads the current default HTTP proxy, exclusion
patterns and PAC URL through the API 15+ NetManager C API. The caller owns the
output structure; it contains no handles or borrowed memory. Errors are returned
unchanged and the output is cleared on failure. Querying does not change any
network settings.

The `system-state` target links `libnet_connection`. Applications need the
system's network information permission. PAC evaluation is deliberately left to
the caller: a nonempty PAC URL must not be interpreted as a direct connection.
The SDK's fixed 1024-byte PAC output buffer follows the
[OpenHarmony implementation](https://github.com/openharmony/communication_netmanager_base/blob/master/interfaces/kits/c/netconnclient/src/net_connection.cpp).

The generated facade additionally exposes typed `PreventSleep` / `ReleaseSleep`
actions paired with Ability's API 23+ idle running locks. These require the
matching ArkTS plugin and `ohos.permission.RUNNING_LOCK` in the application.

## Display origins

`oh_ability_display_layout.h` exposes `OHAbility_DisplayPosition_Get` (API 20+)
for physical display origins relative to the primary display. The owned snapshot
also includes source mode; the public SDK supplies actual positions for main and
extended displays, and zero for other modes. Errors clear the output. Only the
optional system-state target links `native_display_manager`.

`OHAbility_CreateSubWindowOnDisplay` preserves the original options struct and
adds an explicit display ID. Coordinates in these options are local physical
pixels. The window plugin's generated `GetGeometryOnDisplay` and
`SetBoundsOnDisplay` facades require the paired Ability actions.

## Display color capabilities

`OHAbility_DisplayColorCapabilities_Get` (API 14+) returns an owned snapshot for
an exact display, without creating a window. It copies the reported color-space
and HDR-format codes, retains unknown future codes and distinguishes absent
metadata from a present empty list. Free both arrays with
`OHAbility_DisplayColorCapabilities_Free` before reusing the output. Errors,
disconnected displays, malformed native lists and IDs outside uint32 fail
explicitly. Query again after a display change notification.

The codes follow the native display manager's
[DM_ColorSpace / DM_HDRFormat mapping](https://github.com/openharmony/window_window_manager/blob/master/dm/src/oh_display_manager_inner.h);
they are neither ArkTS `colorSpaceManager.ColorSpace` nor `OH_NativeBuffer_ColorSpace`
values. For example, native BT2020_PQ = 3, DISPLAY_P3 = 9, SRGB = 10. The
[NDK conversion](https://github.com/openharmony/window_window_manager/blob/master/dm/src/oh_display_manager.cpp)
maps these separately from ArkTS. Display capabilities alone do not prove
that a chosen EGL configuration, window buffer or renderer supports HDR output.
