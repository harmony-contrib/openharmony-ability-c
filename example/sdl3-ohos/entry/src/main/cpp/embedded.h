/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef SDL_OHOS_EXAMPLE_EMBEDDED_H
#define SDL_OHOS_EXAMPLE_EMBEDDED_H
#include "oh_ability.h"
#include <SDL3/SDL.h>
#include <napi/native_api.h>

/* Local embedding extension to the pinned official backend; these are not upstream APIs. */
#ifdef __cplusplus
extern "C" {
#endif
bool SDL_OpenHarmonyEmbeddedIsConfigured(void);
int OHOS_SDL_Register(napi_env env, napi_value exports);
void SDL_OpenHarmonyEmbeddedSetSurface(void *window, int w, int h);
void SDL_OpenHarmonyEmbeddedConfiguration(napi_env env);
void SDL_OpenHarmonyEmbeddedRestoreServices(napi_env env);
int SDL_OpenHarmonyEmbeddedServiceState(napi_env env, bool *visible, bool *keep_on);
int SDL_OpenHarmonyEmbeddedRegister(napi_env env, napi_value exports);
void SDL_OpenHarmonyEmbeddedDispose(napi_env env);
void embedded_event_reset(void);
void embedded_event(SDL_Window *window, const OHAbility_Event *event);
#ifdef __cplusplus
}
#endif
#endif
