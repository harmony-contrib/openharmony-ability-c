/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef SDL3_EXAMPLE_NATIVE_PRESENTER_H
#define SDL3_EXAMPLE_NATIVE_PRESENTER_H

#include "oh_ability.h"
#include "scene.h"

typedef struct NativePresenter {
    OHNativeWindow *window;
    int width;
    int height;
} NativePresenter;

/* All calls belong to the application's one rendering thread. */
void presenter_destroy(NativePresenter *presenter);
int presenter_prepare(NativePresenter *presenter, Scene *scene);
/* 1 = submitted, 0 = stale resize buffer (retry), -1 = error. */
int presenter_flush(NativePresenter *presenter, const SDL_Surface *surface);

#endif
