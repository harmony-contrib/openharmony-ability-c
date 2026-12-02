/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "video_internal.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

/* Extension declarations require the base GL types above. */
#include <GLES2/gl2ext.h>
#include <native_buffer/native_buffer.h>
#include <stdlib.h>
#include <string.h>

struct OHAbility_VideoGLFrame {
    OHAbility_VideoNativeFrame *source;
    EGLDisplay display;
    EGLContext context;
    EGLImageKHR image;
    PFNEGLDESTROYIMAGEKHRPROC destroy;
    OHAbility_VideoGLFrameInfo info;
};

static bool external_supported(void) {
    GLint count = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &count);
    for (GLint i = 0; i < count; ++i) {
        const char *name = (const char *)glGetStringi(GL_EXTENSIONS, (GLuint)i);
        if (name && !strcmp(name, "GL_OES_EGL_image_external_essl3"))
            return true;
    }
    return false;
}

static int import_frame(OHAbility_VideoNativeFrame *source, OHAbility_VideoGLFrame **out) {
    EGLDisplay display = eglGetCurrentDisplay();
    EGLContext context = eglGetCurrentContext();
    if (display == EGL_NO_DISPLAY || context == EGL_NO_CONTEXT)
        return OH_ABILITY_ERROR_NOT_READY;
    PFNEGLCREATEIMAGEKHRPROC create =
        (PFNEGLCREATEIMAGEKHRPROC)eglGetProcAddress("eglCreateImageKHR");
    PFNEGLDESTROYIMAGEKHRPROC destroy =
        (PFNEGLDESTROYIMAGEKHRPROC)eglGetProcAddress("eglDestroyImageKHR");
    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC bind =
        (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
    if (!create || !destroy || !bind || !external_supported())
        return OH_ABILITY_ERROR_UNSUPPORTED;
    int matrix, transfer;
    int rc = oh_video_native_color(source, &matrix, &transfer);
    if (rc)
        return rc;
    OH_NativeBuffer *buffer = NULL;
    rc = OH_NativeBuffer_FromNativeWindowBuffer(source->window_buffer, &buffer);
    if (rc)
        return rc;
    OH_NativeBuffer_Config config = {0};
    OH_NativeBuffer_GetConfig(buffer, &config);
    if (source->width <= 0 || source->height <= 0 || config.width < source->width ||
        config.height < source->height)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    OHAbility_VideoGLFrame *view = calloc(1, sizeof(*view));
    if (!view)
        return OH_ABILITY_ERROR_NO_MEMORY;
    view->display = display;
    view->context = context;
    view->destroy = destroy;
    EGLint attrs[] = {EGL_IMAGE_PRESERVED_KHR, EGL_TRUE, EGL_NONE};
    view->image = create(display, EGL_NO_CONTEXT, EGL_NATIVE_BUFFER_OHOS,
                         (EGLClientBuffer)source->window_buffer, attrs);
    if (view->image == EGL_NO_IMAGE_KHR) {
        free(view);
        return OH_ABILITY_ERROR_UNSUPPORTED;
    }
    GLint previous;
    glGetIntegerv(GL_TEXTURE_BINDING_EXTERNAL_OES, &previous);
    glGenTextures(1, &view->info.texture);
    if (view->info.texture) {
        glBindTexture(GL_TEXTURE_EXTERNAL_OES, view->info.texture);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        bind(GL_TEXTURE_EXTERNAL_OES, view->image);
    }
    glBindTexture(GL_TEXTURE_EXTERNAL_OES, (GLuint)previous);
    if (!view->info.texture || glGetError() != GL_NO_ERROR) {
        glDeleteTextures(1, &view->info.texture);
        destroy(display, view->image);
        free(view);
        for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i) {
        }
        return OH_ABILITY_ERROR_UNSUPPORTED;
    }
    OHAbility_VideoGLFrameInfo *info = &view->info;
    info->target = GL_TEXTURE_EXTERNAL_OES;
    OHAbility_VideoNativeFrameSize(source, &info->width, &info->height);
    info->rotation = source->transform < 4   ? source->transform
                     : source->transform < 6 ? 0
                                             : 1 + (source->transform - 6) / 2;
    info->flip = source->transform < 4 ? 0 : source->transform & 1 ? 2 : 1;
    info->transfer = transfer;
    info->gamut = matrix >= 6 ? 2 : matrix >= 4 ? 1 : 0;
    info->crop_x = (float)source->width / config.width;
    info->crop_y = (float)source->height / config.height;
    bool rgb = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBX_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    bool limited = matrix == 0 || matrix == 1 || matrix == 4 || matrix == 6;
    bool ten = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    info->range_offset = rgb && limited ? ten ? 64.0f / 1023 : 16.0f / 255 : 0;
    info->range_scale = rgb && limited ? ten ? 1023.0f / 876 : 255.0f / 219 : 1;
    OHAbility_VideoNativeFrameRetain(source);
    view->source = source;
    *out = view;
    return 0;
}

int OHAbility_VideoNativeFrameImportGL(OHAbility_VideoNativeFrame *source,
                                       OHAbility_VideoGLFrame **out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    if (!source)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&source->access_lock);
    int rc = import_frame(source, out);
    pthread_mutex_unlock(&source->access_lock);
    return rc;
}

int OHAbility_VideoNativeFrameGetColorInfo(OHAbility_VideoNativeFrame *source,
                                           OHAbility_VideoColorInfo *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    if (!source)
        return OH_ABILITY_ERROR_INVALID_ARG;
    int matrix = 0, transfer = 0;
    pthread_mutex_lock(&source->access_lock);
    int rc = oh_video_native_color(source, &matrix, &transfer);
    pthread_mutex_unlock(&source->access_lock);
    if (!rc) {
        out->transfer = transfer;
        out->gamut = matrix >= 6 ? 2 : matrix >= 4 ? 1 : 0;
    }
    return rc;
}

int OHAbility_VideoGLFrameGetInfo(const OHAbility_VideoGLFrame *view,
                                  OHAbility_VideoGLFrameInfo *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    if (!view)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = view->info;
    return 0;
}

int OHAbility_VideoGLFrameRelease(OHAbility_VideoGLFrame *view) {
    if (!view)
        return 0;
    if (eglGetCurrentDisplay() != view->display || eglGetCurrentContext() != view->context)
        return OH_ABILITY_ERROR_NOT_READY;
    glFinish(); // All reads must finish before the producer can recycle its buffer.
    glDeleteTextures(1, &view->info.texture);
    bool destroyed = view->destroy(view->display, view->image);
    int rc = destroyed ? 0 : OH_ABILITY_ERROR_BRIDGE;
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i)
        rc = OH_ABILITY_ERROR_BRIDGE;
    OHAbility_VideoNativeFrameRelease(view->source);
    free(view);
    return rc;
}
