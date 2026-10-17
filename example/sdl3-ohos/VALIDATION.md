# Emulator validation — 2026-10-17

Environment: arm64 DevEco emulator, OpenHarmony 7.0.0.105, DevEco 26.0.0.821. Application assembled
with Hvigor from this Native C++ template project, signed with a local debug profile, installed
via hdc, and run as EntryAbility. Signing credentials are not committed.

| Capability | Result | Evidence / limitation |
| --- | --- | --- |
| Native C++ template | PASS | `Hello World`; template N-API `add(2, 3)` returns 5 |
| Official video backend | PASS | `video=openharmony`, `renderer=opengles2`; official primitives displayed |
| Foreground / background | PASS | Minimize delivers SDL event 260 synchronously; restore delivers 262 |
| Resize | PASS | Native window resize delivers SDL window-resized events |
| GLES readback | PASS | Nonempty `SDL_RenderReadPixels` result from the official sample renderer |
| Keyboard | PASS | Physical direction key produces `SDL_EVENT_KEY_DOWN` |
| Touch | PASS | Native finger events reach SDL; official clipboard Copy button works |
| IME | PASS | Template text starts SDL input; native insertText reaches `SDL_EVENT_TEXT_INPUT` |
| Playback | PASS | Official sine-wave sample uses OHAudio and queues PCM successfully; audible output was not independently measured |
| Microphone | PASS | Official `testaudiorecording`; positive PCM reads after holding the surface |
| Camera capture | PASS | `camera=ohcamera`; permission granted and actual frames acquired/displayed |
| Camera image correctness | PARTIAL | Emulator picture has color/rotation issues; upstream driver contains image-format/stride FIXME comments |
| Clipboard write | PASS | Official clipboard example Copy button succeeds |
| Clipboard read | BLOCKED | READ_PASTEBOARD cannot be granted by the available debug profile; declaring it makes installation fail with 9568289 |
| Rawfile and writable file I/O | PASS | Exact fixture contents verified and writable-file round trip completed |
| Async I/O | PASS | SDL worker completion returns exact fixture bytes |
| Thread / semaphore / timer | PASS | Worker returns 42; two timer callbacks observed |
| Time / shared library | PASS | Clock/performance counter and `libc.so` getpid verified |
| Locale / power / display / theme | PASS | `zh_CN`, battery 100%, display mode and light theme queried |
| Keep screen on | PASS | Actual Window property becomes true, then restores false |
| Cursor visibility | PARTIAL | Hide request confirmed; after show the emulator SDK still reports invisible |
| Mouse wheel | PASS | Native axis input injected with uinput reaches SDL wheel events |
| Graceful teardown | PASS | Close emits one sample-stop, then WindowStage/Ability destruction |
| Vulkan / SDL GPU | SKIPPED | User explicitly excluded emulator Vulkan validation |

Unsupported upstream OHOS facilities (haptic, HIDAPI/joystick, sensors, pen, native dialogs,
process creation and storage backends) are not reported as passing. SDL clipboard read needs
an appropriately authorized application profile; this example does not bypass that restriction.

The camera observation is a real limitation, even though frame acquisition succeeds. No camera
images or microphone recordings are committed as test artifacts.
