/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Host doubles verify ownership, metadata and GL state only. They do not
 * validate a device's EGLImage/native-buffer implementation. */
#include "video_internal.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <GLES2/gl2ext.h>
#include <assert.h>
#include <math.h>
#include <native_buffer/native_buffer.h>
#include <stdio.h>
#include <string.h>

static EGLContext current_context = (EGLContext)2;
static EGLDisplay current_display = (EGLDisplay)1;
static int fail, images, textures, binding = 73, finishes, released, color_matrix = 5,
                                   color_transfer = 1;
static GLenum gl_error;
static OH_NativeBuffer_Config config = {
    .width = 8, .height = 4, .format = NATIVEBUFFER_PIXEL_FMT_YCBCR_P010};

EGLDisplay eglGetCurrentDisplay(void) { return current_display; }
EGLContext eglGetCurrentContext(void) { return current_context; }
static EGLImageKHR create_image(EGLDisplay d, EGLContext c, EGLenum target, EGLClientBuffer buffer,
                                const EGLint *attrs) {
    assert(d == current_display && c == EGL_NO_CONTEXT && target == EGL_NATIVE_BUFFER_OHOS &&
           buffer && attrs);
    if (fail == 3)
        return EGL_NO_IMAGE_KHR;
    images++;
    return (EGLImageKHR)9;
}
static EGLBoolean destroy_image(EGLDisplay d, EGLImageKHR image) {
    assert(d == current_display && image == (EGLImageKHR)9 && images == 1);
    images--;
    return EGL_TRUE;
}
static void bind_image(GLenum target, GLeglImageOES image) {
    assert(target == GL_TEXTURE_EXTERNAL_OES && image == (GLeglImageOES)9 && binding == 17);
    if (fail == 4)
        gl_error = GL_INVALID_OPERATION;
}
__eglMustCastToProperFunctionPointerType eglGetProcAddress(const char *name) {
    if (fail == 2)
        return NULL;
    if (!strcmp(name, "eglCreateImageKHR"))
        return (__eglMustCastToProperFunctionPointerType)create_image;
    if (!strcmp(name, "eglDestroyImageKHR"))
        return (__eglMustCastToProperFunctionPointerType)destroy_image;
    if (!strcmp(name, "glEGLImageTargetTexture2DOES"))
        return (__eglMustCastToProperFunctionPointerType)bind_image;
    assert(false);
    return NULL;
}
void glGetIntegerv(GLenum name, GLint *value) {
    if (name == GL_NUM_EXTENSIONS)
        *value = fail == 1 ? 0 : 1;
    else {
        assert(name == GL_TEXTURE_BINDING_EXTERNAL_OES);
        *value = binding;
    }
}
const GLubyte *glGetStringi(GLenum name, GLuint index) {
    assert(name == GL_EXTENSIONS && index == 0);
    return (const GLubyte *)"GL_OES_EGL_image_external_essl3";
}
void glGenTextures(GLsizei n, GLuint *names) {
    assert(n == 1 && textures == 0);
    *names = fail == 5 ? 0 : 17;
    textures = *names != 0;
}
void glBindTexture(GLenum target, GLuint name) {
    assert(target == GL_TEXTURE_EXTERNAL_OES);
    binding = name;
}
void glTexParameteri(GLenum target, GLenum key, GLint value) {
    assert(target == GL_TEXTURE_EXTERNAL_OES && binding == 17);
    assert((key == GL_TEXTURE_MIN_FILTER || key == GL_TEXTURE_MAG_FILTER)
               ? value == GL_LINEAR
               : value == GL_CLAMP_TO_EDGE);
}
void glDeleteTextures(GLsizei n, const GLuint *names) {
    assert(n == 1);
    if (*names) {
        assert(*names == 17 && textures == 1);
        textures--;
    }
}
GLenum glGetError(void) {
    GLenum e = gl_error;
    gl_error = GL_NO_ERROR;
    return e;
}
void glFinish(void) {
    assert(images == 1 && textures == 1);
    finishes++;
}
int32_t OH_NativeBuffer_FromNativeWindowBuffer(OHNativeWindowBuffer *w, OH_NativeBuffer **out) {
    assert(w);
    *out = (OH_NativeBuffer *)3;
    return fail == 6 ? 81 : 0;
}
void OH_NativeBuffer_GetConfig(OH_NativeBuffer *buffer, OH_NativeBuffer_Config *out) {
    assert(buffer == (OH_NativeBuffer *)3);
    *out = config;
}
int oh_video_native_color(OHAbility_VideoNativeFrame *frame, int *matrix, int *transfer) {
    assert(frame);
    *matrix = color_matrix;
    *transfer = color_transfer;
    return fail == 7 ? 82 : 0;
}
void OHAbility_VideoNativeFrameRetain(OHAbility_VideoNativeFrame *frame) {
    atomic_fetch_add(&frame->refs, 1);
}
void OHAbility_VideoNativeFrameRelease(OHAbility_VideoNativeFrame *frame) {
    assert(atomic_load(&frame->refs) > 0);
    if (atomic_fetch_sub(&frame->refs, 1) == 1) {
        assert(!images && !textures && finishes > 0);
        released++;
    }
}
int OHAbility_VideoNativeFrameSize(OHAbility_VideoNativeFrame *frame, int32_t *w, int32_t *h) {
    bool turn = frame->transform == 1 || frame->transform == 3 || frame->transform == 6 ||
                frame->transform == 7 || frame->transform == 10 || frame->transform == 11;
    *w = turn ? frame->height : frame->width;
    *h = turn ? frame->width : frame->height;
    return 0;
}

int main(void) {
    OHAbility_VideoNativeFrame frame = {
        .window_buffer = (OHNativeWindowBuffer *)4, .width = 6, .height = 3};
    atomic_init(&frame.refs, 1);
    pthread_mutex_init(&frame.access_lock, NULL);
    OHAbility_VideoColorInfo color = {99, 99};
    assert(OHAbility_VideoNativeFrameGetColorInfo(&frame, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_VideoNativeFrameGetColorInfo(NULL, &color) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(!color.transfer && !color.gamut);
    current_context = EGL_NO_CONTEXT;
    assert(!OHAbility_VideoNativeFrameGetColorInfo(&frame, &color));
    assert(color.transfer == 1 && color.gamut == 1 && !images && !textures);
    color_matrix = 7;
    color_transfer = 2;
    assert(!OHAbility_VideoNativeFrameGetColorInfo(&frame, &color));
    assert(color.transfer == 2 && color.gamut == 2);
    fail = 7;
    assert(OHAbility_VideoNativeFrameGetColorInfo(&frame, &color) == 82);
    assert(!color.transfer && !color.gamut);
    fail = 0;
    color_matrix = 5;
    color_transfer = 1;
    current_context = (EGLContext)2;
    OHAbility_VideoGLFrame *view = (void *)99;
    assert(OHAbility_VideoNativeFrameImportGL(NULL, &view) == OH_ABILITY_ERROR_INVALID_ARG &&
           !view);
    assert(OHAbility_VideoNativeFrameImportGL(&frame, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    for (fail = 1; fail <= 7; ++fail) {
        assert(OHAbility_VideoNativeFrameImportGL(&frame, &view) != 0 && !view);
        assert(binding == 73 && !images && !textures && atomic_load(&frame.refs) == 1 && !gl_error);
    }
    fail = 0;
    current_context = EGL_NO_CONTEXT;
    assert(OHAbility_VideoNativeFrameImportGL(&frame, &view) == OH_ABILITY_ERROR_NOT_READY &&
           !view);
    current_context = (EGLContext)2;
    config.width = 5;
    assert(OHAbility_VideoNativeFrameImportGL(&frame, &view) == OH_ABILITY_ERROR_UNSUPPORTED &&
           !view);
    config.width = 8;
    const int rotations[] = {0, 1, 2, 3, 0, 0, 1, 1, 2, 2, 3, 3};
    const int flips[] = {0, 0, 0, 0, 1, 2, 1, 2, 1, 2, 1, 2};
    for (int transform = 0; transform < 12; transform++) {
        frame.transform = transform;
        assert(!OHAbility_VideoNativeFrameImportGL(&frame, &view));
        assert(binding == 73 && atomic_load(&frame.refs) == 2 && finishes == transform);
        OHAbility_VideoGLFrameInfo info;
        assert(!OHAbility_VideoGLFrameGetInfo(view, &info));
        assert(info.texture == 17 && info.target == GL_TEXTURE_EXTERNAL_OES && info.transfer == 1 &&
               info.gamut == 1);
        assert(info.crop_x == .75f && info.crop_y == .75f && info.range_offset == 0 &&
               info.range_scale == 1);
        assert(info.rotation == rotations[transform]);
        assert(info.flip == flips[transform]);
        int32_t w, h;
        OHAbility_VideoNativeFrameSize(&frame, &w, &h);
        assert(info.width == w && info.height == h);
        current_context = (EGLContext)5;
        assert(OHAbility_VideoGLFrameRelease(view) == OH_ABILITY_ERROR_NOT_READY);
        assert(images == 1 && textures == 1 && atomic_load(&frame.refs) == 2);
        current_context = (EGLContext)2;
        assert(!OHAbility_VideoGLFrameRelease(view));
        assert(binding == 73 && !images && !textures && atomic_load(&frame.refs) == 1);
    }
    config.format = NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    color_matrix = 6;
    color_transfer = 2;
    assert(!OHAbility_VideoNativeFrameImportGL(&frame, &view));
    OHAbility_VideoGLFrameInfo info;
    assert(!OHAbility_VideoGLFrameGetInfo(view, &info));
    assert(info.gamut == 2 && info.transfer == 2 &&
           fabsf(info.range_offset - 64.f / 1023) < 1e-6f &&
           fabsf(info.range_scale - 1023.f / 876) < 1e-6f);
    // The original lease/player can go away while the renderer holds its view.
    OHAbility_VideoNativeFrameRelease(&frame);
    assert(atomic_load(&frame.refs) == 1 && !released);
    assert(!OHAbility_VideoGLFrameRelease(view));
    assert(atomic_load(&frame.refs) == 0 && released == 1 && finishes == 13);
    memset(&info, 1, sizeof(info));
    assert(OHAbility_VideoGLFrameGetInfo(NULL, &info) == OH_ABILITY_ERROR_INVALID_ARG &&
           !info.texture && !info.target);
    assert(!OHAbility_VideoGLFrameRelease(NULL));
    pthread_mutex_destroy(&frame.access_lock);
    puts("video GL import ownership/state/metadata: passed");
}
