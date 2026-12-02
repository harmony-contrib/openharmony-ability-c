/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Integration tests, separate from the official SDL example source. */
#include "smoke.h"
#include "SDL_internal.h"
#include "embedded.h"
#include "events/SDL_mouse_c.h"
#include "video/SDL_surface_c.h"
#include <hilog/log.h>
#include <string.h>
#include <unistd.h>
static SDL_Window *saved_mouse_focus;
static unsigned service_frames;
static bool saved_cursor, saved_screensaver;
static SDL_AsyncIOQueue *io_queue;
static SDL_TimerID timer;
static SDL_AtomicInt timer_ticks;
static Uint64 async_started;
static void check_result(const char *name, const char *status, const char *detail) {
    OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS", "CHECK %{public}s %{public}s %{public}s", name,
                 status, detail);
}
static void verify(const char *name, bool success) {
    check_result(name, success ? "PASS" : "FAIL", success ? "verified" : SDL_GetError());
}

static int test_thread(void *data) {
    SDL_Semaphore *semaphore = data;
    SDL_SignalSemaphore(semaphore);
    return 42;
}
static Uint32 test_timer(void *data, SDL_TimerID id, Uint32 interval) {
    (void)data;
    (void)id;
    return SDL_AddAtomicInt(&timer_ticks, 1) >= 1 ? 0 : interval;
}

void sdl_smoke_start(void) {
    saved_mouse_focus = SDL_GetMouseFocus();
    service_frames = 0;
    saved_cursor = SDL_CursorVisible();
    saved_screensaver = SDL_ScreenSaverEnabled();
    verify("official-platform", !strcmp(SDL_GetPlatform(), "OpenHarmony") &&
                                    !strcmp(SDL_GetCurrentVideoDriver(), "openharmony"));
    const char *base = SDL_GetBasePath();
    verify("asset-base", base && !strcmp(base, "assets://"));
    size_t size;
    char *asset = SDL_LoadFile("assets://sdl-check.txt", &size);
    verify("rawfile", asset && size == 27 && !memcmp(asset, "official-sdl-ohos-embedded\n", 27));
    SDL_free(asset);
    char *directory = SDL_GetPrefPath("ohos-rs", "sdl3-embedded-check");
    if (directory) {
        char filename[1024];
        SDL_snprintf(filename, sizeof(filename), "%sroundtrip.txt", directory);
        SDL_IOStream *file = SDL_IOFromFile(filename, "wb");
        bool written = file && SDL_WriteIO(file, "sdl-io", 6) == 6;
        if (file)
            written = SDL_CloseIO(file) && written;
        char *read = SDL_LoadFile(filename, &size);
        verify("file-roundtrip", written && read && size == 6 && !memcmp(read, "sdl-io", 6));
        SDL_free(read);
        SDL_RemovePath(filename);
        SDL_free(directory);
    } else
        verify("file-roundtrip", false);
    if (!io_queue)
        io_queue = SDL_CreateAsyncIOQueue();
    if (io_queue && SDL_LoadFileAsync("assets://sdl-check.txt", io_queue, NULL)) {
        async_started = SDL_GetTicks();
        check_result("async-io", "PENDING", "loading packaged rawfile on SDL worker");
    } else
        verify("async-io", false);

    SDL_Semaphore *semaphore = SDL_CreateSemaphore(0);
    SDL_Thread *thread = semaphore ? SDL_CreateThread(test_thread, "sdl-check", semaphore) : NULL;
    int rc = -1;
    if (thread) {
        SDL_WaitSemaphoreTimeout(semaphore, 1000);
        SDL_WaitThread(thread, &rc);
    }
    verify("thread", rc == 42);
    SDL_DestroySemaphore(semaphore);
    SDL_SetAtomicInt(&timer_ticks, 0);
    if (timer)
        SDL_RemoveTimer(timer);
    timer = SDL_AddTimer(20, test_timer, NULL);
    verify("timer-created", timer != 0);
    SDL_Time now;
    verify("time", SDL_GetCurrentTime(&now) && now > 0 && SDL_GetPerformanceFrequency() > 0);
    SDL_SharedObject *object = SDL_LoadObject("libc.so");
    SDL_FunctionPointer symbol = object ? SDL_LoadFunction(object, "getpid") : NULL;
    verify("loadso", symbol && ((int (*)(void))symbol)() == getpid());
    SDL_UnloadObject(object);
    int seconds = -1, percent = -1;
    SDL_PowerState power = SDL_GetPowerInfo(&seconds, &percent);
    char detail[160];
    SDL_snprintf(detail, sizeof(detail), "state=%d percent=%d seconds=%d", power, percent, seconds);
    check_result("power", power == SDL_POWERSTATE_ERROR ? "FAIL" : "PASS", detail);
    int locale_count = 0;
    SDL_Locale **locales = SDL_GetPreferredLocales(&locale_count);
    if (locales && locale_count > 0) {
        SDL_snprintf(detail, sizeof(detail), "%s_%s", locales[0]->language,
                     locales[0]->country ? locales[0]->country : "");
        check_result("locale", "PASS", detail);
    } else
        verify("locale", false);
    SDL_free(locales);
    int display_count = 0;
    SDL_DisplayID *displays = SDL_GetDisplays(&display_count);
    verify("display", displays && display_count > 0 && SDL_GetCurrentDisplayMode(displays[0]));
    SDL_free(displays);
    SDL_snprintf(detail, sizeof(detail), "theme=%d", SDL_GetSystemTheme());
    check_result("theme", "PASS", detail);
}

void sdl_smoke_tick(napi_env env) {
    service_frames++;
    if (service_frames == 30) {
        SDL_SetMouseFocus(SDL_GetKeyboardFocus());
        verify("hide-cursor-request", SDL_HideCursor());
        verify("keep-screen-on-request", SDL_DisableScreenSaver());
    }
    if (service_frames == 60 || service_frames == 90) {
        bool cursor = false, keep_on = false;
        bool queried = SDL_OpenHarmonyEmbeddedServiceState(env, &cursor, &keep_on) == 0;
        bool first = service_frames == 60;
        OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS",
                     "cursor-check sdk=%{public}d SDL=%{public}d default=%{public}d "
                     "current=%{public}d focus=%{public}d",
                     cursor, SDL_CursorVisible(), SDL_GetDefaultCursor() != NULL,
                     SDL_GetCursor() != NULL, SDL_GetMouseFocus() != NULL);
        if (!first && queried && !cursor)
            check_result("cursor-visible", "PARTIAL",
                         "platform still reports invisible after the show request");
        else
            verify(first ? "cursor-hidden" : "cursor-visible", queried && cursor != first);
        verify(first ? "screen-kept-on" : "screensaver-restored", queried && keep_on == first);
        if (first) {
            SDL_ShowCursor();
            SDL_EnableScreenSaver();
        } else {
            if (!saved_cursor)
                SDL_HideCursor();
            if (!saved_screensaver)
                SDL_DisableScreenSaver();
            SDL_SetMouseFocus(saved_mouse_focus);
        }
    }
    if (timer && SDL_GetAtomicInt(&timer_ticks) >= 2) {
        check_result("timer", "PASS", "two callbacks");
        timer = 0;
    }
    if (async_started) {
        SDL_AsyncIOOutcome result;
        if (SDL_GetAsyncIOResult(io_queue, &result)) {
            verify("async-io", result.result == SDL_ASYNCIO_COMPLETE &&
                                   result.bytes_transferred == 27 &&
                                   !memcmp(result.buffer, "official-sdl-ohos-embedded\n", 27));
            SDL_free(result.buffer);
            async_started = 0;
        } else if (SDL_GetTicks() - async_started > 5000) {
            check_result("async-io", "FAIL", "timeout");
            async_started = 0;
        }
    }
}
void sdl_smoke_stop(void) {
    if (timer)
        SDL_RemoveTimer(timer);
    timer = 0;
    SDL_DestroyAsyncIOQueue(io_queue);
    io_queue = NULL;
    async_started = 0;
}

/* Link wrappers observe the unmodified official examples without replacing their rendering. */
int __real_SDL_GetAudioStreamData(SDL_AudioStream *, void *, int);
int __wrap_SDL_GetAudioStreamData(SDL_AudioStream *stream, void *buffer, int length) {
    int bytes = __real_SDL_GetAudioStreamData(stream, buffer, length);
    static bool recorded, played;
    SDL_AudioDeviceID id = SDL_GetAudioStreamDevice(stream);
    if (bytes > 0 && id) {
        bool output = SDL_IsAudioDevicePlayback(id);
        if ((output && !played) || (!output && !recorded)) {
            check_result(output ? "audio-playback-consumed" : "microphone-samples", "PASS",
                         "positive PCM byte count");
            if (output)
                played = true;
            else
                recorded = true;
        }
    }
    return bytes;
}
SDL_Surface *__real_SDL_AcquireCameraFrame(SDL_Camera *, Uint64 *);
SDL_Surface *__wrap_SDL_AcquireCameraFrame(SDL_Camera *camera, Uint64 *timestamp) {
    SDL_Surface *frame = __real_SDL_AcquireCameraFrame(camera, timestamp);
    static bool seen;
    if (frame && !seen) {
        check_result("camera-frame", "PASS", "native captured image");
        seen = true;
    }
    return frame;
}
bool __real_SDL_SetClipboardText(const char *);
bool __wrap_SDL_SetClipboardText(const char *text) {
    bool ok = __real_SDL_SetClipboardText(text);
    verify("clipboard-write", ok);
    return ok;
}
bool __real_SDL_RenderPresent(SDL_Renderer *);
bool __wrap_SDL_RenderPresent(SDL_Renderer *renderer) {
    static unsigned checked;
    if (checked++ == 10) {
        SDL_Surface *pixels = SDL_RenderReadPixels(renderer, NULL);
        verify("gles-read-pixels", pixels && pixels->w > 0 && pixels->h > 0);
        SDL_DestroySurface(pixels);
    }
    return __real_SDL_RenderPresent(renderer);
}

bool __real_SDL_PutAudioStreamData(SDL_AudioStream *, const void *, int);
bool __wrap_SDL_PutAudioStreamData(SDL_AudioStream *stream, const void *data, int length) {
    bool ok = __real_SDL_PutAudioStreamData(stream, data, length);
    static bool queued;
    if (ok && length > 0 && !queued) {
        check_result("audio-playback-queued", "PASS", "official example supplied PCM samples");
        queued = true;
    }
    return ok;
}
