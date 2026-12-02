/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>

#include "../src/scene.h"

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            fprintf(stderr, "%s:%d: %s: %s\n", __FILE__, __LINE__, #condition, SDL_GetError());    \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)

static Uint64 checksum(const SDL_Surface *surface) {
    Uint64 sum = 14695981039346656037ull;
    for (int y = 0; y < surface->h; y++) {
        const Uint8 *row = (const Uint8 *)surface->pixels + y * surface->pitch;
        for (int x = 0; x < surface->w * 4; x++)
            sum = (sum ^ row[x]) * 1099511628211ull;
    }
    return sum;
}

int main(void) {
    SDL_SetMainReady();
    for (int session = 0; session < 2; session++) {
        CHECK(SDL_Init(SDL_INIT_EVENTS));
        Scene scene = {0};
        CHECK(scene_resize(&scene, 640, 640));
        CHECK(scene_draw(&scene, 0));
        Uint8 r, g, b, a;
        CHECK(SDL_ReadSurfacePixel(scene.surface, 320, 320, &r, &g, &b, &a));
        CHECK(r > 20 && g > 40 && b > 40 && a == 255);
        const Uint64 first = checksum(scene.surface);
        CHECK(scene_draw(&scene, 0.1f));
        CHECK(first != checksum(scene.surface));

        SDL_Event touch = {.type = SDL_EVENT_FINGER_DOWN};
        touch.tfinger.x = 0.4f;
        touch.tfinger.y = 0.6f;
        CHECK(SDL_PushEvent(&touch));
        SDL_Event event;
        while (SDL_PollEvent(&event))
            scene_event(&scene, &event);
        CHECK(scene.interactions == 1 && scene.paused);
        CHECK(scene_draw(&scene, 0.1f));
        const Uint64 paused = checksum(scene.surface);
        CHECK(scene_draw(&scene, 0.1f));
        CHECK(paused == checksum(scene.surface));

        touch.type = SDL_EVENT_FINGER_MOTION;
        touch.tfinger.x = 0.7f;
        scene_event(&scene, &touch);
        CHECK(scene_draw(&scene, 0));
        CHECK(paused != checksum(scene.surface));
        SDL_Event key = {.type = SDL_EVENT_KEY_DOWN};
        key.key.key = SDLK_SPACE;
        scene_event(&scene, &key);
        CHECK(!scene.paused && scene.interactions == 2);
        for (int mount = 0; mount < 3; mount++) {
            scene_destroy(&scene);
            CHECK(scene_resize(&scene, 360 + mount * 80, 240 + mount * 60));
            CHECK(scene_draw(&scene, 0.05f));
        }
        scene_destroy(&scene);
        scene_destroy(&scene);
        SDL_Quit();
    }
    puts("SDL3: rendering, input, pause, resize and recreation passed");
    return 0;
}
