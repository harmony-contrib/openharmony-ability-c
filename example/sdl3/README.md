# SDL3 software-rendering example

Uses **official SDL 3.4.18**, the latest stable release checked on 2026-10-17. CMake downloads
the release archive with a pinned SHA-256. SDL is statically linked into
`libsdl3_example.so`; no SDL runtime HAR or extra `.so` is required. The default C demo build
does not fetch or link SDL.

Stable SDL calls `pthread_setcanceltype`, which OHOS does not export. For that one SDL source
file, the build force-includes `cmake/ohos_pthread_compat.h` to skip asynchronous cancellation,
matching the guard already present in official SDL main. Downloaded sources are unchanged;
real pthread/TLS support is retained. The OHOS example requires CMake 3.18+.

## What is integrated

`NativeAbility` continues to own the Ability, component tree, surface and lifecycle.
On the C application thread, `SDL_Init(SDL_INIT_EVENTS)` establishes SDL's event thread;
`SDL_CreateSoftwareRenderer` draws geometry and debug text into an RGBA `SDL_Surface`.
The presenter requests an OHOS native-window buffer, waits for its acquire fence, maps it,
copies rows respecting the buffer stride, unmaps and flushes it. Buffer waits are bounded
so session teardown can join the application thread promptly.

Touch, left mouse button/movement and space key events enter SDL's public event queue.
Tap/space pauses the animation; drag moves the crosshair. Tap the canvas to give it keyboard
focus; mounting it does not steal focus from sibling components. Surface resize recreates the
software renderer. Unmount releases the surface/window reference while preserving application
state; remount resumes rendering. All SDL operations stay on the application thread. ArkTS
reads a mutex-protected plain-data snapshot with `getSdlStats()`.

This demonstrates CPU rendering and input. It does not provide `SDL_CreateWindow`, OpenGL,
Vulkan, SDL GPU, audio, gamepads, clipboard or IME integration. Large canvases incur a CPU
render and copy cost; use a native GPU renderer for demanding games.

## Build

```bash
scripts/build.sh --example=sdl3 --minimal
scripts/build.sh --example=sdl3 --minimal --arch=x86_64
# Optional: use an already extracted official 3.4.18 source directory (offline).
scripts/build.sh --example=sdl3 --minimal --sdl-source=/path/to/SDL3-3.4.18
# Explicit installation into an existing ArkTS host project:
scripts/build.sh --example=sdl3 --minimal --install-dir=/path/to/entry/libs/arm64-v8a
```

`--minimal` disables the core's optional IME/display/node capabilities, which this example
does not need. The SDK must provide API 12+ native-buffer APIs. CMake options are
`OH_ABILITY_BUILD_EXAMPLE=OFF` and `OH_ABILITY_BUILD_SDL3_EXAMPLE=ON`.

In an ArkTS application that already depends on `@ohos-rs/ability`:

1. Copy `EntryAbility.ets` and `Index.ets` into the entry module's `entryability` and `pages`
   directories. Ensure `pages/Index` is declared in its page profile.
2. Copy `types/libsdl3_example` to `entry/src/main/cpp/types/libsdl3_example`, then add the
   dependency `"libsdl3_example.so": "file:./src/main/cpp/types/libsdl3_example"` to
   `entry/oh-package.json5` and install dependencies.
3. Place the built `libsdl3_example.so` in `entry/libs/<abi>/`, assemble/install the HAP.
   A standalone `UIAbility` without `NativeAbility` will not initialize the C host contract.

The page shows animation, pixel size, FPS, input count and presentation failures. Use its
buttons to unmount/remount and resize. Device logs use tag `SDL3Example`:

```bash
hdc shell hilog -x -T SDL3Example
```

## Host verification

The host test uses the real SDL software renderer (no OHOS stubs) and checks pixels, animated
frame changes, SDL input delivery, paused-frame stability, resize and repeated recreation:

```bash
cmake -S example/sdl3/tests -B build/sdl3-test -G Ninja
cmake --build build/sdl3-test --parallel
ctest --test-dir build/sdl3-test --output-on-failure
```

For offline testing, add `-DFETCHCONTENT_SOURCE_DIR_SDL3=/path/to/SDL3-3.4.18` to configure.
These tests cannot verify native-window buffers; that requires the emulator/device page.

## Emulator results

Verified on 2026-10-17 with an arm64 OpenHarmony 7.0.0.105 emulator, using the upstream
`NativeAbility` host at `df95b35`:

- Animated geometry and text presented successfully; 2014 × 722 and 2014 × 494 pixel surfaces.
- Tap paused the scene; two captures of the paused canvas had identical pixels.
- Drag input reached SDL; space resumed after touching the canvas to acquire focus.
- Resize discarded the old-size queued buffer and continued with zero presentation failures.
- Unmount reached 0 FPS and released the window; remount resumed with input state preserved.
- Closing the window logged `SDL shutdown result=0`; reopening initialized a fresh scene.

Both arm64 and x86_64 modules compile. The host pixel/input test and the C transport suite
under AddressSanitizer pass. Native GPU rendering and the official development backend were
not exercised by these results.

## Official native OpenHarmony backend

The official development branch contains an OpenHarmony backend, currently SDL 3.5.0
(next stable series: 3.6). Stable 3.4.18 has no such backend. The native backend's documented
host uses its own ArkTS scaffold and XComponent; `provideArkTSObjects` takes over the
`UIAbility` lifecycle and its surface starts SDL's application entry. It does not currently
offer a public API to adopt this framework's existing surface/lifecycle. Using that backend
directly would require a separate host or upstream embedding support. This example therefore
uses stable public SDL APIs and leaves the framework's lifecycle intact.

Sources (checked 2026-10-17):

- [SDL 3.4.18 release](https://github.com/libsdl-org/SDL/releases/tag/release-3.4.18)
- [SDL_CreateSoftwareRenderer](https://wiki.libsdl.org/SDL3/SDL_CreateSoftwareRenderer)
- [Official HarmonyOS guide](https://github.com/libsdl-org/SDL/blob/7080301cf85a06dc0936ed63b5844b6371e47d2e/docs/README-harmonyos.md)
- [OpenHarmony host implementation](https://github.com/libsdl-org/SDL/blob/7080301cf85a06dc0936ed63b5844b6371e47d2e/src/core/openharmony/SDL_openharmony.c)
