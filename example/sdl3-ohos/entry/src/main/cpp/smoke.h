/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef SDL_ABILITY_SMOKE_H
#define SDL_ABILITY_SMOKE_H
#include <SDL3/SDL.h>
#include <napi/native_api.h>
#ifdef SDL_OHOS_VERIFY
void sdl_smoke_start(void);
void sdl_smoke_tick(napi_env env);
void sdl_smoke_stop(void);
#else
static inline void sdl_smoke_start(void) {}
static inline void sdl_smoke_tick(napi_env env) { (void)env; }
static inline void sdl_smoke_stop(void) {}
#endif
#endif
