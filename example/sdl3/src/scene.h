/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef SDL3_EXAMPLE_SCENE_H
#define SDL3_EXAMPLE_SCENE_H

#include <SDL3/SDL.h>

typedef struct Scene {
    SDL_Surface *surface;
    SDL_Renderer *renderer;
    float seconds;
    float pointer_x;
    float pointer_y;
    unsigned interactions;
    bool paused;
} Scene;

bool scene_resize(Scene *scene, int width, int height);
void scene_destroy(Scene *scene);
void scene_event(Scene *scene, const SDL_Event *event);
bool scene_draw(Scene *scene, float elapsed_seconds);

#endif
