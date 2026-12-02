/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "native_presenter.h"

#include <native_buffer/native_buffer.h>
#include <native_window/buffer_handle.h>
#include <poll.h>
#include <string.h>
#include <unistd.h>

void presenter_destroy(NativePresenter *p) {
    OHAbility_ReleaseNativeWindow(p->window);
    *p = (NativePresenter){0};
}

int presenter_prepare(NativePresenter *p, Scene *scene) {
    OHNativeWindow *current = OHAbility_AcquireNativeWindow();
    OHAbility_Rect rect = {0};
    if (!current || OHAbility_GetContentRect(&rect) != 0 || rect.width <= 0 || rect.height <= 0) {
        OHAbility_ReleaseNativeWindow(current);
        presenter_destroy(p);
        scene_destroy(scene);
        return 0;
    }
    const bool changed = current != p->window || rect.width != p->width || rect.height != p->height;
    if (!changed) {
        OHAbility_ReleaseNativeWindow(current);
        return 1;
    }
    presenter_destroy(p);
    p->window = current;
    const uint64_t usage = NATIVEBUFFER_USAGE_CPU_READ | NATIVEBUFFER_USAGE_CPU_WRITE |
                           NATIVEBUFFER_USAGE_MEM_DMA | NATIVEBUFFER_USAGE_HW_TEXTURE;
    if (OH_NativeWindow_NativeWindowHandleOpt(current, SET_BUFFER_GEOMETRY, rect.width,
                                              rect.height) ||
        OH_NativeWindow_NativeWindowHandleOpt(current, SET_FORMAT,
                                              NATIVEBUFFER_PIXEL_FMT_RGBA_8888) ||
        OH_NativeWindow_NativeWindowHandleOpt(current, SET_USAGE, usage) ||
        OH_NativeWindow_NativeWindowHandleOpt(current, SET_TIMEOUT, 50) ||
        !scene_resize(scene, rect.width, rect.height)) {
        presenter_destroy(p);
        return -1;
    }
    p->width = rect.width;
    p->height = rect.height;
    return 1;
}

int presenter_flush(NativePresenter *p, const SDL_Surface *surface) {
    OHNativeWindowBuffer *buffer = NULL;
    int fence = -1;
    if (OH_NativeWindow_NativeWindowRequestBuffer(p->window, &buffer, &fence) != 0)
        return -1;
    if (fence >= 0) {
        struct pollfd wait = {.fd = fence, .events = POLLIN};
        const int ready = poll(&wait, 1, 50);
        close(fence);
        if (ready <= 0 || !(wait.revents & POLLIN)) {
            OH_NativeWindow_NativeWindowAbortBuffer(p->window, buffer);
            return -1;
        }
    }
    BufferHandle *handle = OH_NativeWindow_GetBufferHandleFromNative(buffer);
    /* A resize may leave an old-size buffer queued. Return it and retry next frame. */
    if (handle && (handle->width != surface->w || handle->height != surface->h)) {
        OH_NativeWindow_NativeWindowAbortBuffer(p->window, buffer);
        return 0;
    }
    OH_NativeBuffer *native = NULL;
    void *pixels = NULL;
    if (!handle || handle->stride < surface->w * 4 ||
        handle->size / handle->stride < surface->h ||
        handle->format != NATIVEBUFFER_PIXEL_FMT_RGBA_8888 ||
        OH_NativeBuffer_FromNativeWindowBuffer(buffer, &native) != 0 ||
        OH_NativeBuffer_Map(native, &pixels) != 0) {
        OH_NativeWindow_NativeWindowAbortBuffer(p->window, buffer);
        return -1;
    }
    for (int y = 0; y < surface->h; y++)
        memcpy((Uint8 *)pixels + (size_t)y * handle->stride,
               (const Uint8 *)surface->pixels + (size_t)y * surface->pitch, (size_t)surface->w * 4);
    if (OH_NativeBuffer_Unmap(native) != 0 ||
        OH_NativeWindow_NativeWindowFlushBuffer(p->window, buffer, -1, (Region){0}) != 0) {
        OH_NativeWindow_NativeWindowAbortBuffer(p->window, buffer);
        return -1;
    }
    return 1;
}
