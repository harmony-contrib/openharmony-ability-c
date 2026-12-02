/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Runs unmodified official SDL callback examples in the NativeAbility-owned surface. */
#include "SDL_internal.h"
#include "embedded.h"
#include "main/SDL_main_callbacks.h"
#include "smoke.h"
#include <SDL3/SDL_main.h>
#include <hilog/log.h>
extern SDL_AppResult SDL_AppInit(void **state, int argc, char **argv);
extern SDL_AppResult SDL_AppIterate(void *state);
extern SDL_AppResult SDL_AppEvent(void *state, SDL_Event *event);
extern void SDL_AppQuit(void *state, SDL_AppResult result);
static OHNativeWindow *native_window;
static SDL_Window *sdl_window;
static SDL_AppResult quit_result = SDL_APP_SUCCESS;
static bool initialized, finished;
static unsigned frames;
static void stop_sample(napi_env env, void *unused) {
    (void)unused;
    if (initialized) {
        sdl_smoke_stop();
        SDL_QuitMainCallbacks(quit_result);
        SDL_OpenHarmonyEmbeddedRestoreServices(env);
        initialized = false;
        sdl_window = NULL;
        OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS",
                     "sample=%{public}s stopped frames=%{public}u", SDL_OHOS_SAMPLE_NAME, frames);
    }
    SDL_OpenHarmonyEmbeddedSetSurface(NULL, 0, 0);
    OHAbility_ReleaseNativeWindow(native_window);
    native_window = NULL;
}
static void dispose_session(napi_env env, void *unused) {
    stop_sample(env, unused);
    SDL_OpenHarmonyEmbeddedDispose(env);
    finished = false;
}
static SDL_AppResult trace_event(void *state, SDL_Event *event) {
    if (event->type == SDL_EVENT_DID_ENTER_BACKGROUND ||
        event->type == SDL_EVENT_DID_ENTER_FOREGROUND || event->type == SDL_EVENT_WINDOW_RESIZED ||
        event->type == SDL_EVENT_WINDOW_FOCUS_GAINED || event->type == SDL_EVENT_WINDOW_FOCUS_LOST)
        OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS", "lifecycle=%{public}u", event->type);
    if (event->type == SDL_EVENT_KEY_DOWN || event->type == SDL_EVENT_FINGER_DOWN ||
        event->type == SDL_EVENT_TEXT_INPUT || event->type == SDL_EVENT_MOUSE_WHEEL)
        OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS", "input=%{public}u text=%{public}s",
                     event->type, event->type == SDL_EVENT_TEXT_INPUT ? event->text.text : "");
    return SDL_AppEvent(state, event);
}

static napi_value tick(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    napi_get_undefined(env, &result);
    if (!SDL_OpenHarmonyEmbeddedIsConfigured() || !*OHAbility_GetBasePath())
        return result;
    OHAbility_Event event;
    while (OHAbility_PollEvent(&event) == 1) {
        if (event.kind == OH_ABILITY_EVENT_SURFACE_CREATED)
            finished = false;
        if (!finished && !initialized && event.kind == OH_ABILITY_EVENT_SURFACE_CREATED) {
            native_window = OHAbility_AcquireNativeWindow();
            if (native_window) {
                SDL_OpenHarmonyEmbeddedSetSurface(native_window, event.data.surface.width,
                                                  event.data.surface.height);
                SDL_SetMainReady();
                SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengles2");
                char *args[] = {"SDL3Ability", NULL};
                initialized = true;
                embedded_event_reset();
                frames = 0;
                quit_result = SDL_APP_SUCCESS;
                SDL_AppResult status = SDL_InitMainCallbacks(1, args, SDL_AppInit, SDL_AppIterate,
                                                             trace_event, SDL_AppQuit);
                int count = 0;
                SDL_Window **windows = SDL_GetWindows(&count);
                sdl_window = count ? windows[0] : NULL;
                SDL_free(windows);
                OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS",
                             "sample=%{public}s init=%{public}d video=%{public}s audio=%{public}s "
                             "camera=%{public}s error=%{public}s",
                             SDL_OHOS_SAMPLE_NAME, status, SDL_GetCurrentVideoDriver(),
                             SDL_GetCurrentAudioDriver(), SDL_GetCurrentCameraDriver(),
                             SDL_GetError());
                if (status != SDL_APP_CONTINUE) {
                    finished = true;
                    quit_result = status;
                    stop_sample(env, NULL);
                } else {
                    SDL_Renderer *renderer = sdl_window ? SDL_GetRenderer(sdl_window) : NULL;
                    OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS", "renderer=%{public}s",
                                 renderer ? SDL_GetRendererName(renderer) : "none");
                    SDL_ClearError();
                    sdl_smoke_start();
                }
            }
        }
        if (initialized) {
            if (event.kind == OH_ABILITY_EVENT_CONFIG_CHANGED)
                SDL_OpenHarmonyEmbeddedConfiguration(env);
            embedded_event(sdl_window, &event);
        }
        OHAbility_FreeEvent(&event);
    }
    if (!initialized)
        return result;
    SDL_AppResult status = SDL_IterateMainCallbacks(true);
    sdl_smoke_tick(env);
    if (++frames % 120 == 0)
        OH_LOG_Print(LOG_APP, LOG_INFO, 0, "SDL3OHOS",
                     "sample=%{public}s frames=%{public}u error=%{public}s", SDL_OHOS_SAMPLE_NAME,
                     frames, SDL_GetError());
    if (status != SDL_APP_CONTINUE) {
        finished = true;
        quit_result = status;
        stop_sample(env, NULL);
    }
    return result;
}
static napi_value text_input(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value result;
    napi_get_undefined(env, &result);
    if (sdl_window)
        SDL_StartTextInput(sdl_window);
    return result;
}
static napi_value sample_name(napi_env env, napi_callback_info info) {
    (void)info;
    napi_value value;
    napi_create_string_utf8(env, SDL_OHOS_SAMPLE_NAME, NAPI_AUTO_LENGTH, &value);
    return value;
}
static bool immediate_event(napi_env env, const OHAbility_Event *event, void *data) {
    (void)env;
    (void)data;
    if (!initialized)
        return false;
    switch (event->kind) {
    case OH_ABILITY_EVENT_START:
    case OH_ABILITY_EVENT_STOP:
    case OH_ABILITY_EVENT_RESUME:
    case OH_ABILITY_EVENT_PAUSE:
    case OH_ABILITY_EVENT_LOW_MEMORY:
        embedded_event(sdl_window, event);
        return true;
    default:
        return false;
    }
}

int OHOS_SDL_Register(napi_env env, napi_value exports) {
    OHAbility_HostCallbacks hooks = {.before_render_detach = stop_sample,
                                     .session_disposed = dispose_session,
                                     .main_thread_event = immediate_event};
    int status = OHAbility_SetHostCallbacks(&hooks, NULL);
    if (status != 0)
        return status;
    status = OHAbility_RegisterModule(env, exports);
    if (status != 0)
        return status;
    status = SDL_OpenHarmonyEmbeddedRegister(env, exports);
    if (status != 0)
        return status;
    napi_property_descriptor methods[] = {
        {.utf8name = "getSampleName", .method = sample_name, .attributes = napi_default},
        {.utf8name = "tickSdl", .method = tick, .attributes = napi_default},
        {.utf8name = "startTextInput", .method = text_input, .attributes = napi_default},
    };
    return napi_define_properties(env, exports, 3, methods) == napi_ok ? 0 : -1;
}
