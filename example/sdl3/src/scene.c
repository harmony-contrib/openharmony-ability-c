/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "scene.h"

#define CANVAS 640.0f

bool scene_resize(Scene *scene, int width, int height) {
    if (scene->surface && scene->surface->w == width && scene->surface->h == height)
        return true;
    scene_destroy(scene);
    scene->surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA32);
    if (!scene->surface)
        return false;
    scene->renderer = SDL_CreateSoftwareRenderer(scene->surface);
    if (!scene->renderer) {
        scene_destroy(scene);
        return false;
    }
    if (!SDL_SetRenderLogicalPresentation(scene->renderer, 640, 640,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        scene_destroy(scene);
        return false;
    }
    return true;
}

void scene_destroy(Scene *scene) {
    SDL_DestroyRenderer(scene->renderer);
    SDL_DestroySurface(scene->surface);
    scene->renderer = NULL;
    scene->surface = NULL;
}

static void pointer(Scene *scene, float x, float y) {
    if (!scene->surface)
        return;
    const float w = (float)scene->surface->w, h = (float)scene->surface->h;
    const float scale = SDL_min(w, h) / CANVAS;
    scene->pointer_x = (x - (w - CANVAS * scale) * 0.5f) / scale;
    scene->pointer_y = (y - (h - CANVAS * scale) * 0.5f) / scale;
}

void scene_event(Scene *scene, const SDL_Event *event) {
    switch (event->type) {
    case SDL_EVENT_FINGER_DOWN:
    case SDL_EVENT_FINGER_MOTION:
        if (scene->surface)
            pointer(scene, event->tfinger.x * scene->surface->w,
                    event->tfinger.y * scene->surface->h);
        if (event->type == SDL_EVENT_FINGER_DOWN) {
            scene->interactions++;
            scene->paused = !scene->paused;
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        pointer(scene, event->motion.x, event->motion.y);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        pointer(scene, event->button.x, event->button.y);
        if (event->button.button == SDL_BUTTON_LEFT) {
            scene->interactions++;
            scene->paused = !scene->paused;
        }
        break;
    case SDL_EVENT_KEY_DOWN:
        if (!event->key.repeat && event->key.key == SDLK_SPACE) {
            scene->interactions++;
            scene->paused = !scene->paused;
        }
        break;
    default:
        break;
    }
}

bool scene_draw(Scene *scene, float elapsed_seconds) {
    SDL_Renderer *r = scene->renderer;
    if (!r)
        return false;
    if (!scene->paused)
        scene->seconds += SDL_min(elapsed_seconds, 0.1f);
    SDL_SetRenderDrawColor(r, 12, 18, 32, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 27, 39, 57, 255);
    for (int i = 32; i < 640; i += 32) {
        SDL_RenderLine(r, (float)i, 112, (float)i, 528);
        SDL_RenderLine(r, 32, (float)i, 608, (float)i);
    }
    const float t = scene->seconds;
    for (int i = 0; i < 48; i++) {
        const float angle = (float)i * SDL_PI_F / 24.0f + t * 0.35f;
        const float radius = 178.0f + 12.0f * SDL_sinf(t * 1.8f + (float)i * 0.4f);
        SDL_FRect dot = {320 + SDL_cosf(angle) * radius - 3, 320 + SDL_sinf(angle) * radius - 3, 6,
                         6};
        SDL_SetRenderDrawColor(r, 60, (Uint8)(130 + i * 2), 220, 255);
        SDL_RenderFillRect(r, &dot);
    }
    const SDL_FColor colors[] = {{0.24f, 0.9f, 0.78f, 1}, {0.35f, 0.5f, 1, 1}, {1, 0.4f, 0.55f, 1}};
    SDL_Vertex vertices[3];
    for (int i = 0; i < 3; i++) {
        const float angle = t * 0.7f + (float)i * SDL_PI_F * 2.0f / 3.0f;
        vertices[i] = (SDL_Vertex){
            {320 + SDL_cosf(angle) * 120, 320 + SDL_sinf(angle) * 120}, colors[i], {0, 0}};
    }
    SDL_RenderGeometry(r, NULL, vertices, 3, NULL, 0);
    if (scene->interactions) {
        SDL_SetRenderDrawColor(r, 255, 210, 120, 255);
        SDL_RenderLine(r, scene->pointer_x - 12, scene->pointer_y, scene->pointer_x + 12,
                       scene->pointer_y);
        SDL_RenderLine(r, scene->pointer_x, scene->pointer_y - 12, scene->pointer_x,
                       scene->pointer_y + 12);
    }
    SDL_SetRenderDrawColor(r, 232, 240, 255, 255);
    SDL_SetRenderScale(r, 2, 2);
    SDL_RenderDebugText(r, 20, 22, "SDL3 / OPENHARMONY");
    SDL_RenderDebugText(r, 20, 278, scene->paused ? "PAUSED" : "SOFTWARE RENDERER");
    SDL_SetRenderScale(r, 1, 1);
    SDL_SetRenderDrawColor(r, 140, 162, 191, 255);
    SDL_RenderDebugText(r, 40, 80, "OFFICIAL SDL 3.4.18  +  ABILITY C");
    SDL_RenderDebugText(r, 40, 600, "TAP / SPACE: PAUSE     DRAG: MOVE THE CROSSHAIR");
    return SDL_RenderPresent(r);
}
