/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "oh_ability_camera.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <GLES2/gl2ext.h>
#include <assert.h>
#include <multimedia/image_framework/image/image_native.h>
#include <native_buffer/native_buffer.h>
#include <native_image/native_image.h>
#include <native_window/external_window.h>
#include <ohcamera/camera_manager.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ---- Host test doubles for OH_NativeImage / OH_NativeBuffer / EGL / GL / OHCamera ---- */

struct OH_NativeImage {
    uint64_t surface_id;
    OH_OnFrameAvailableListener listener;
    bool destroyed;
    int outstanding_buffers;
};

struct NativeWindow {
    int32_t transform;
};

struct OH_NativeBuffer {
    OH_NativeBuffer_Config cfg;
    uint8_t *bytes;
    size_t len;
    int map_count;
};

struct NativeWindowBuffer {
    struct OH_NativeBuffer buffer;
};

struct Camera_Manager {
    int dummy;
};
struct Camera_Input {
    Camera_Position pos;
    bool opened;
};
struct Camera_PreviewOutput {
    char surface_id[32];
    Camera_Profile profile;
};
struct Camera_PhotoOutput {
    OH_PhotoOutput_PhotoAvailable callback;
};
struct Camera_CaptureSession {
    bool configured;
    bool started;
    Camera_PhotoOutput *photo_output;
};
struct OH_PhotoNative {
    OH_ImageNative *main_image;
    bool released;
};
struct OH_ImageNative {
    struct OH_NativeBuffer buf;
    bool released;
};

static struct OH_NativeImage *g_last_image;
static struct NativeWindow g_fake_window = {.transform = 0};
static struct NativeWindowBuffer *g_next_buffer;
static Camera_Position g_opened_position = CAMERA_POSITION_UNSPECIFIED;
static int g_hardware_stopped;
static int g_native_image_destroyed;
static const uint8_t g_fake_jpeg[] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10,
                                      'J',  'F',  'I',  'F',  0xFF, 0xD9};

/* Fake EGL/GL state. */
static EGLDisplay g_egl_display = (EGLDisplay)0x1001;
static EGLContext g_egl_context = (EGLContext)0x2002;
static GLuint g_next_tex = 100;
static int g_images_live;
static int g_textures_live;

EGLDisplay eglGetCurrentDisplay(void) { return g_egl_display; }
EGLContext eglGetCurrentContext(void) { return g_egl_context; }

static EGLImageKHR fake_eglCreateImageKHR(EGLDisplay dpy, EGLContext ctx, EGLenum target,
                                          EGLClientBuffer buffer, const EGLint *attrib_list) {
    (void)ctx;
    (void)attrib_list;
    assert(dpy == g_egl_display);
    assert(target == EGL_NATIVE_BUFFER_OHOS);
    assert(buffer != NULL);
    g_images_live++;
    return (EGLImageKHR)0x3003;
}
static EGLBoolean fake_eglDestroyImageKHR(EGLDisplay dpy, EGLImageKHR image) {
    assert(dpy == g_egl_display);
    assert(image == (EGLImageKHR)0x3003);
    g_images_live--;
    return EGL_TRUE;
}
static void fake_glEGLImageTargetTexture2DOES(GLenum target, GLeglImageOES image) {
    assert(target == GL_TEXTURE_EXTERNAL_OES);
    assert(image == (GLeglImageOES)0x3003);
}

__eglMustCastToProperFunctionPointerType eglGetProcAddress(const char *procname) {
    if (!strcmp(procname, "eglCreateImageKHR"))
        return (__eglMustCastToProperFunctionPointerType)fake_eglCreateImageKHR;
    if (!strcmp(procname, "eglDestroyImageKHR"))
        return (__eglMustCastToProperFunctionPointerType)fake_eglDestroyImageKHR;
    if (!strcmp(procname, "glEGLImageTargetTexture2DOES"))
        return (__eglMustCastToProperFunctionPointerType)fake_glEGLImageTargetTexture2DOES;
    return NULL;
}

void glGetIntegerv(GLenum pname, GLint *data) {
    if (pname == GL_NUM_EXTENSIONS)
        *data = 1;
    else
        *data = 0;
}
const GLubyte *glGetStringi(GLenum name, GLuint index) {
    (void)name;
    (void)index;
    return (const GLubyte *)"GL_OES_EGL_image_external_essl3";
}
void glGenTextures(GLsizei n, GLuint *textures) {
    assert(n == 1);
    *textures = g_next_tex++;
    g_textures_live++;
}
void glDeleteTextures(GLsizei n, const GLuint *textures) {
    assert(n == 1 && textures && *textures != 0);
    g_textures_live--;
}
void glBindTexture(GLenum target, GLuint texture) {
    (void)target;
    (void)texture;
}
void glTexParameteri(GLenum target, GLenum pname, GLint param) {
    (void)target;
    (void)pname;
    (void)param;
}
void glFinish(void) {}
GLenum glGetError(void) { return GL_NO_ERROR; }

/* NativeImage / NativeBuffer / NativeWindow doubles. */
OH_NativeImage *OH_ConsumerSurface_Create(void) {
    struct OH_NativeImage *img = calloc(1, sizeof(*img));
    img->surface_id = 424242;
    g_last_image = img;
    return img;
}
OHNativeWindow *OH_NativeImage_AcquireNativeWindow(OH_NativeImage *image) {
    assert(image);
    return &g_fake_window;
}
void OH_NativeWindow_DestroyNativeWindow(OHNativeWindow *window) { (void)window; }
int32_t OH_NativeImage_GetSurfaceId(OH_NativeImage *image, uint64_t *surfaceId) {
    *surfaceId = image->surface_id;
    return 0;
}
int32_t OH_NativeImage_SetOnFrameAvailableListener(OH_NativeImage *image,
                                                   OH_OnFrameAvailableListener listener) {
    image->listener = listener;
    return 0;
}
void OH_NativeImage_Destroy(OH_NativeImage **image) {
    assert(image && *image);
    assert((*image)->outstanding_buffers == 0);
    (*image)->destroyed = true;
    g_native_image_destroyed++;
    free(*image);
    *image = NULL;
    g_last_image = NULL;
}
int32_t OH_NativeImage_AcquireNativeWindowBuffer(OH_NativeImage *image,
                                                 OHNativeWindowBuffer **nativeWindowBuffer,
                                                 int *fenceFd) {
    assert(image && !image->destroyed);
    *fenceFd = -1;
    if (!g_next_buffer)
        return 40601000;
    *nativeWindowBuffer = g_next_buffer;
    g_next_buffer = NULL;
    image->outstanding_buffers++;
    return 0;
}
int32_t OH_NativeImage_ReleaseNativeWindowBuffer(OH_NativeImage *image,
                                                 OHNativeWindowBuffer *nativeWindowBuffer,
                                                 int fenceFd) {
    (void)fenceFd;
    assert(image && !image->destroyed && nativeWindowBuffer);
    image->outstanding_buffers--;
    return 0;
}
int32_t OH_NativeWindow_NativeWindowHandleOpt(OHNativeWindow *window, int code, ...) {
    assert(window && code == GET_TRANSFORM);
    va_list ap;
    va_start(ap, code);
    int32_t *out = va_arg(ap, int32_t *);
    *out = window->transform;
    va_end(ap);
    return 0;
}
int32_t OH_NativeBuffer_FromNativeWindowBuffer(OHNativeWindowBuffer *nativeWindowBuffer,
                                               OH_NativeBuffer **buffer) {
    *buffer = &nativeWindowBuffer->buffer;
    return 0;
}
void OH_NativeBuffer_GetConfig(OH_NativeBuffer *buffer, OH_NativeBuffer_Config *config) {
    *config = buffer->cfg;
}
int32_t OH_NativeBuffer_MapPlanes(OH_NativeBuffer *buffer, void **virAddr,
                                  OH_NativeBuffer_Planes *outPlanes) {
    (void)buffer;
    (void)virAddr;
    (void)outPlanes;
    return -1; /* Exercise fallback to OH_NativeBuffer_Map */
}
int32_t OH_NativeBuffer_Map(OH_NativeBuffer *buffer, void **virAddr) {
    buffer->map_count++;
    *virAddr = buffer->bytes;
    return 0;
}
int32_t OH_NativeBuffer_Unmap(OH_NativeBuffer *buffer) {
    assert(buffer->map_count > 0);
    buffer->map_count--;
    return 0;
}
int32_t OH_NativeBuffer_Unreference(OH_NativeBuffer *buffer) {
    (void)buffer;
    return 0;
}

/* OHCamera + OHImage doubles. */
Camera_ErrorCode OH_Camera_GetCameraManager(Camera_Manager **cameraManager) {
    *cameraManager = calloc(1, sizeof(**cameraManager));
    return CAMERA_OK;
}
Camera_ErrorCode OH_Camera_DeleteCameraManager(Camera_Manager *cameraManager) {
    free(cameraManager);
    g_hardware_stopped++;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_GetSupportedCameras(Camera_Manager *cameraManager,
                                                      Camera_Device **cameras, uint32_t *size) {
    (void)cameraManager;
    Camera_Device *devs = calloc(2, sizeof(*devs));
    devs[0].cameraId = "back0";
    devs[0].cameraPosition = CAMERA_POSITION_BACK;
    devs[1].cameraId = "front1";
    devs[1].cameraPosition = CAMERA_POSITION_FRONT;
    *cameras = devs;
    *size = 2;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_DeleteSupportedCameras(Camera_Manager *cameraManager,
                                                         Camera_Device *cameras, uint32_t size) {
    (void)cameraManager;
    (void)size;
    free(cameras);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_GetSupportedCameraOutputCapability(
    Camera_Manager *cameraManager, const Camera_Device *camera,
    Camera_OutputCapability **cameraOutputCapability) {
    (void)cameraManager;
    (void)camera;
    Camera_OutputCapability *cap = calloc(1, sizeof(*cap));
    cap->previewProfilesSize = 2;
    cap->previewProfiles = calloc(2, sizeof(Camera_Profile *));
    cap->previewProfiles[0] = calloc(1, sizeof(Camera_Profile));
    cap->previewProfiles[0]->format = CAMERA_FORMAT_YUV_420_SP;
    cap->previewProfiles[0]->size.width = 640;
    cap->previewProfiles[0]->size.height = 480;
    cap->previewProfiles[1] = calloc(1, sizeof(Camera_Profile));
    cap->previewProfiles[1]->format = CAMERA_FORMAT_YUV_420_SP;
    cap->previewProfiles[1]->size.width = 1280;
    cap->previewProfiles[1]->size.height = 720;

    cap->photoProfilesSize = 1;
    cap->photoProfiles = calloc(1, sizeof(Camera_Profile *));
    cap->photoProfiles[0] = calloc(1, sizeof(Camera_Profile));
    cap->photoProfiles[0]->format = CAMERA_FORMAT_JPEG;
    cap->photoProfiles[0]->size.width = 1920;
    cap->photoProfiles[0]->size.height = 1080;

    *cameraOutputCapability = cap;
    return CAMERA_OK;
}
Camera_ErrorCode
OH_CameraManager_DeleteSupportedCameraOutputCapability(Camera_Manager *cameraManager,
                                                       Camera_OutputCapability *cap) {
    (void)cameraManager;
    for (uint32_t i = 0; i < cap->previewProfilesSize; ++i)
        free(cap->previewProfiles[i]);
    free(cap->previewProfiles);
    for (uint32_t i = 0; i < cap->photoProfilesSize; ++i)
        free(cap->photoProfiles[i]);
    free(cap->photoProfiles);
    free(cap);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_CreateCameraInput(Camera_Manager *cameraManager,
                                                    const Camera_Device *camera,
                                                    Camera_Input **cameraInput) {
    (void)cameraManager;
    Camera_Input *in = calloc(1, sizeof(*in));
    in->pos = camera->cameraPosition;
    g_opened_position = camera->cameraPosition;
    *cameraInput = in;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraInput_Open(Camera_Input *in) {
    in->opened = true;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraInput_Close(Camera_Input *in) {
    in->opened = false;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraInput_Release(Camera_Input *in) {
    free(in);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_CreatePreviewOutput(Camera_Manager *cameraManager,
                                                      const Camera_Profile *profile,
                                                      const char *surfaceId,
                                                      Camera_PreviewOutput **previewOutput) {
    (void)cameraManager;
    Camera_PreviewOutput *out = calloc(1, sizeof(*out));
    out->profile = *profile;
    snprintf(out->surface_id, sizeof(out->surface_id), "%s", surfaceId);
    *previewOutput = out;
    return CAMERA_OK;
}
Camera_ErrorCode OH_PreviewOutput_Release(Camera_PreviewOutput *out) {
    free(out);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_CreatePhotoOutputWithoutSurface(Camera_Manager *cameraManager,
                                                                  const Camera_Profile *profile,
                                                                  Camera_PhotoOutput **out) {
    (void)cameraManager;
    (void)profile;
    *out = calloc(1, sizeof(**out));
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoOutput_RegisterPhotoAvailableCallback(Camera_PhotoOutput *out,
                                                               OH_PhotoOutput_PhotoAvailable cb) {
    out->callback = cb;
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoOutput_UnregisterPhotoAvailableCallback(Camera_PhotoOutput *out,
                                                                 OH_PhotoOutput_PhotoAvailable cb) {
    (void)cb;
    out->callback = NULL;
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoOutput_Capture(Camera_PhotoOutput *out) {
    assert(out && out->callback);
    struct OH_PhotoNative *photo = calloc(1, sizeof(*photo));
    struct OH_ImageNative *img = calloc(1, sizeof(*img));
    img->buf.bytes = (uint8_t *)g_fake_jpeg;
    img->buf.len = sizeof(g_fake_jpeg);
    photo->main_image = img;
    out->callback(out, photo);
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoOutput_Release(Camera_PhotoOutput *out) {
    free(out);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CameraManager_CreateCaptureSession(Camera_Manager *mgr,
                                                       Camera_CaptureSession **session) {
    (void)mgr;
    *session = calloc(1, sizeof(**session));
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_BeginConfig(Camera_CaptureSession *s) {
    s->configured = true;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_AddInput(Camera_CaptureSession *s, Camera_Input *in) {
    assert(s->configured && in->opened);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_AddPreviewOutput(Camera_CaptureSession *s,
                                                    Camera_PreviewOutput *out) {
    assert(s->configured && strcmp(out->surface_id, "424242") == 0);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_AddPhotoOutput(Camera_CaptureSession *s,
                                                  Camera_PhotoOutput *out) {
    assert(s->configured && out);
    s->photo_output = out;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_CommitConfig(Camera_CaptureSession *s) {
    assert(s->configured);
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_Start(Camera_CaptureSession *s) {
    s->started = true;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_Stop(Camera_CaptureSession *s) {
    s->started = false;
    return CAMERA_OK;
}
Camera_ErrorCode OH_CaptureSession_Release(Camera_CaptureSession *s) {
    free(s);
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoNative_GetMainImage(OH_PhotoNative *photo, OH_ImageNative **mainImage) {
    *mainImage = photo->main_image;
    return CAMERA_OK;
}
Camera_ErrorCode OH_PhotoNative_Release(OH_PhotoNative *photo) {
    free(photo);
    return CAMERA_OK;
}
Image_ErrorCode OH_ImageNative_GetComponentTypes(OH_ImageNative *image, uint32_t **types,
                                                 size_t *typeSize) {
    (void)image;
    *typeSize = 1;
    if (types && *types)
        (*types)[0] = 4; /* JPEG */
    return IMAGE_SUCCESS;
}
Image_ErrorCode OH_ImageNative_GetByteBuffer(OH_ImageNative *image, uint32_t componentType,
                                             OH_NativeBuffer **nativeBuffer) {
    (void)componentType;
    *nativeBuffer = &image->buf;
    return IMAGE_SUCCESS;
}
Image_ErrorCode OH_ImageNative_GetBufferSize(OH_ImageNative *image, uint32_t componentType,
                                             size_t *size) {
    (void)componentType;
    *size = image->buf.len;
    return IMAGE_SUCCESS;
}
Image_ErrorCode OH_ImageNative_Release(OH_ImageNative *image) {
    free(image);
    return IMAGE_SUCCESS;
}

/* ---- Tests ---- */

static int g_wake_count;
static void test_wake(uintptr_t user) {
    assert(user == 0xBEEF);
    g_wake_count++;
}

int main(void) {
    assert(OHAbility_CameraOpen(NULL, NULL, 0, NULL) == OH_ABILITY_ERROR_INVALID_ARG);

    OHAbility_CameraOptions opts = {.front = true, .target_width = 640, .target_height = 480};
    OHAbility_Camera *cam = NULL;
    assert(OHAbility_CameraOpen(&opts, test_wake, 0xBEEF, &cam) == OH_ABILITY_ERROR_OK);
    assert(cam && g_opened_position == CAMERA_POSITION_FRONT);

    int32_t w = 0, h = 0;
    assert(OHAbility_CameraSize(cam, &w, &h) == OH_ABILITY_ERROR_OK && w == 640 && h == 480);

    /* Wake callback fires on frame arrival. */
    assert(g_last_image && g_last_image->listener.onFrameAvailable);
    g_last_image->listener.onFrameAvailable(g_last_image->listener.context);
    assert(g_wake_count == 1);

    /* No buffer queued -> returns 1 (no new frame). */
    OHAbility_CameraFrame *frame = NULL;
    assert(OHAbility_CameraAcquireFrame(cam, &frame) == 1 && !frame);

    /* Queue an NV21 4x2 frame (neutral white Y=235, U=128, V=128) and verify RGBA + GL import. */
    uint8_t nv21[4 * 2 + 4] = {
        235, 235, 235, 235, 235, 235, 235, 235, /* Y */
        128, 128, 128, 128,                     /* VU */
    };
    struct NativeWindowBuffer wb = {0};
    wb.buffer.cfg.width = 4;
    wb.buffer.cfg.height = 2;
    wb.buffer.cfg.stride = 4;
    wb.buffer.cfg.format = NATIVEBUFFER_PIXEL_FMT_YCRCB_420_SP;
    wb.buffer.bytes = nv21;
    wb.buffer.len = sizeof(nv21);
    g_fake_window.transform = 1; /* 90 deg rotation swaps axes */
    g_next_buffer = &wb;

    assert(OHAbility_CameraAcquireFrame(cam, &frame) == OH_ABILITY_ERROR_OK && frame);
    int32_t fw = 0, fh = 0;
    assert(OHAbility_CameraFrameSize(frame, &fw, &fh) == OH_ABILITY_ERROR_OK && fw == 2 && fh == 4);

    OHAbility_CameraRGBA rgba = {0};
    assert(OHAbility_CameraFrameCopyRGBA(frame, &rgba) == OH_ABILITY_ERROR_OK);
    assert(rgba.width == 4 && rgba.height == 2 && rgba.length == 32);
    assert(rgba.rgba[0] == 235 && rgba.rgba[1] == 235 && rgba.rgba[2] == 235 &&
           rgba.rgba[3] == 255);
    free(rgba.rgba);

    OHAbility_CameraGLFrame *gl = NULL;
    assert(OHAbility_CameraFrameImportGL(frame, &gl) == OH_ABILITY_ERROR_OK && gl);
    OHAbility_CameraGLFrameInfo info = {0};
    assert(OHAbility_CameraGLFrameGetInfo(gl, &info) == OH_ABILITY_ERROR_OK);
    assert(info.target == GL_TEXTURE_EXTERNAL_OES && info.texture >= 100 && info.width == 2 &&
           info.height == 4 && info.rotation == 1 && info.crop_x == 1.0f && info.crop_y == 1.0f);
    assert(g_images_live == 1 && g_textures_live == 1);

    /* Photo capture writes JPEG to disk. */
    char photo_path[] = "/tmp/oh_camera_test_XXXXXX";
    int fd = mkstemp(photo_path);
    assert(fd >= 0);
    close(fd);
    assert(OHAbility_CameraTakePhoto(cam, photo_path, 2000) == OH_ABILITY_ERROR_OK);
    FILE *fp = fopen(photo_path, "rb");
    assert(fp);
    uint8_t read_back[32] = {0};
    size_t got = fread(read_back, 1, sizeof(read_back), fp);
    fclose(fp);
    unlink(photo_path);
    assert(got == sizeof(g_fake_jpeg) && memcmp(read_back, g_fake_jpeg, got) == 0);

    /* Close camera while GL view + frame are still leased: hardware stops immediately,
     * OH_NativeImage stays alive until final frame release. */
    OHAbility_CameraClose(cam);
    assert(g_hardware_stopped == 1 && g_native_image_destroyed == 0);
    OHAbility_CameraFrameRelease(frame);
    assert(g_native_image_destroyed == 0); /* GL view still holds a ref */

    /* Wrong EGL context rejects Release without consuming handle. */
    EGLContext saved_ctx = g_egl_context;
    g_egl_context = (EGLContext)0x9999;
    assert(OHAbility_CameraGLFrameRelease(gl) == OH_ABILITY_ERROR_NOT_READY);
    g_egl_context = saved_ctx;

    assert(OHAbility_CameraGLFrameRelease(gl) == OH_ABILITY_ERROR_OK);
    assert(g_images_live == 0 && g_textures_live == 0 && g_native_image_destroyed == 1);

    printf("C camera: open, profile selection, NV21->RGBA, GL OES import, photo capture, "
           "close-under-lease passed\n");
    return 0;
}
