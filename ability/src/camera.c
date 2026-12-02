/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "oh_ability_camera.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <GLES2/gl2ext.h>

#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <multimedia/image_framework/image/image_native.h>
#include <native_buffer/native_buffer.h>
#include <native_image/native_image.h>
#include <native_window/external_window.h>
#include <ohcamera/camera_manager.h>
#include <poll.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

struct OHAbility_Camera {
    atomic_uint refs;
    pthread_mutex_t image_lock;
    pthread_mutex_t photo_lock;
    pthread_cond_t photo_cond;

    Camera_Manager *manager;
    Camera_Input *input;
    Camera_PreviewOutput *preview_output;
    Camera_PhotoOutput *photo_output;
    Camera_CaptureSession *session;

    OH_NativeImage *image;
    OHNativeWindow *window;
    OHAbility_CameraWake wake;
    uintptr_t user;

    int32_t width;
    int32_t height;
    bool front;
    atomic_bool closing;

    /* Pending still photo capture state (protected by photo_lock). */
    bool photo_pending;
    bool photo_done;
    int photo_status;
    char *photo_path;
};

struct OHAbility_CameraFrame {
    atomic_uint refs;
    pthread_mutex_t access_lock;
    OHAbility_Camera *owner;
    OHNativeWindowBuffer *window_buffer;
    int32_t width;
    int32_t height;
    int32_t transform;
};

struct OHAbility_CameraGLFrame {
    OHAbility_CameraFrame *source;
    EGLDisplay display;
    EGLContext context;
    EGLImageKHR image;
    PFNEGLDESTROYIMAGEKHRPROC destroy;
    OHAbility_CameraGLFrameInfo info;
};

/* Registry mapping Camera_PhotoOutput* -> OHAbility_Camera* because OHCamera's
 * PhotoAvailable callback does not pass a userdata pointer. */
#define OH_CAMERA_MAX_ACTIVE 16
static pthread_mutex_t g_photo_registry_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    Camera_PhotoOutput *output;
    OHAbility_Camera *camera;
} g_photo_registry[OH_CAMERA_MAX_ACTIVE];

static void register_photo_owner(Camera_PhotoOutput *output, OHAbility_Camera *cam) {
    if (!output || !cam)
        return;
    pthread_mutex_lock(&g_photo_registry_lock);
    for (size_t i = 0; i < OH_CAMERA_MAX_ACTIVE; ++i) {
        if (!g_photo_registry[i].output) {
            g_photo_registry[i].output = output;
            g_photo_registry[i].camera = cam;
            break;
        }
    }
    pthread_mutex_unlock(&g_photo_registry_lock);
}

static void unregister_photo_owner(Camera_PhotoOutput *output) {
    if (!output)
        return;
    pthread_mutex_lock(&g_photo_registry_lock);
    for (size_t i = 0; i < OH_CAMERA_MAX_ACTIVE; ++i) {
        if (g_photo_registry[i].output == output) {
            g_photo_registry[i].output = NULL;
            g_photo_registry[i].camera = NULL;
            break;
        }
    }
    pthread_mutex_unlock(&g_photo_registry_lock);
}

static OHAbility_Camera *retain_photo_owner(Camera_PhotoOutput *output) {
    OHAbility_Camera *cam = NULL;
    pthread_mutex_lock(&g_photo_registry_lock);
    for (size_t i = 0; i < OH_CAMERA_MAX_ACTIVE; ++i) {
        if (g_photo_registry[i].output == output && g_photo_registry[i].camera) {
            cam = g_photo_registry[i].camera;
            atomic_fetch_add(&cam->refs, 1);
            break;
        }
    }
    pthread_mutex_unlock(&g_photo_registry_lock);
    return cam;
}

static void camera_release_ref(OHAbility_Camera *c) {
    if (!c || atomic_fetch_sub(&c->refs, 1) != 1)
        return;
    if (c->window)
        OH_NativeWindow_DestroyNativeWindow(c->window);
    if (c->image)
        OH_NativeImage_Destroy(&c->image);
    free(c->photo_path);
    pthread_cond_destroy(&c->photo_cond);
    pthread_mutex_destroy(&c->photo_lock);
    pthread_mutex_destroy(&c->image_lock);
    free(c);
}

static void on_frame_available(void *context) {
    OHAbility_Camera *c = (OHAbility_Camera *)context;
    if (!c || atomic_load(&c->closing))
        return;
    if (c->wake)
        c->wake(c->user);
}

static int write_file_all(const char *path, const void *data, size_t size) {
    if (!path || !*path || !data || size == 0)
        return OH_ABILITY_ERROR_INVALID_ARG;
    FILE *fp = fopen(path, "wb");
    if (!fp)
        return OH_ABILITY_ERROR_BRIDGE;
    size_t written = fwrite(data, 1, size, fp);
    int flush_rc = fflush(fp);
    int close_rc = fclose(fp);
    if (written != size || flush_rc != 0 || close_rc != 0)
        return OH_ABILITY_ERROR_BRIDGE;
    return OH_ABILITY_ERROR_OK;
}

static void on_photo_available(Camera_PhotoOutput *output, OH_PhotoNative *photo) {
    OHAbility_Camera *cam = retain_photo_owner(output);
    int status = OH_ABILITY_ERROR_BRIDGE;
    char *path_copy = NULL;

    if (cam) {
        pthread_mutex_lock(&cam->photo_lock);
        if (cam->photo_pending && cam->photo_path && *cam->photo_path) {
            size_t n = strlen(cam->photo_path) + 1;
            path_copy = malloc(n);
            if (path_copy)
                memcpy(path_copy, cam->photo_path, n);
        }
        pthread_mutex_unlock(&cam->photo_lock);
    }

    if (cam && path_copy && photo) {
#ifdef __OHOS__
        if (__builtin_available(ohos 12.0.0, *)) {
#endif
            OH_ImageNative *img = NULL;
            if (OH_PhotoNative_GetMainImage(photo, &img) == CAMERA_OK && img) {
                size_t type_count = 0;
                if (OH_ImageNative_GetComponentTypes(img, NULL, &type_count) == IMAGE_SUCCESS &&
                    type_count > 0) {
                    uint32_t *types = calloc(type_count, sizeof(*types));
                    if (types && OH_ImageNative_GetComponentTypes(img, &types, &type_count) ==
                                     IMAGE_SUCCESS) {
                        uint32_t comp = types[0];
                        OH_NativeBuffer *buf = NULL;
                        size_t buf_size = 0;
                        if (OH_ImageNative_GetByteBuffer(img, comp, &buf) == IMAGE_SUCCESS && buf &&
                            OH_ImageNative_GetBufferSize(img, comp, &buf_size) == IMAGE_SUCCESS &&
                            buf_size > 0) {
                            void *mapped = NULL;
                            if (OH_NativeBuffer_Map(buf, &mapped) == 0 && mapped) {
                                status = write_file_all(path_copy, mapped, buf_size);
                                (void)OH_NativeBuffer_Unmap(buf);
                            }
                            (void)OH_NativeBuffer_Unreference(buf);
                        }
                    }
                    free(types);
                }
                (void)OH_ImageNative_Release(img);
            }
#ifdef __OHOS__
        }
#endif
    }

    if (photo) {
#ifdef __OHOS__
        if (__builtin_available(ohos 12.0.0, *)) {
#endif
            (void)OH_PhotoNative_Release(photo);
#ifdef __OHOS__
        }
#endif
    }
    free(path_copy);

    if (cam) {
        pthread_mutex_lock(&cam->photo_lock);
        if (cam->photo_pending) {
            cam->photo_status = status;
            cam->photo_done = true;
            pthread_cond_broadcast(&cam->photo_cond);
        }
        pthread_mutex_unlock(&cam->photo_lock);
        camera_release_ref(cam);
    }
}

static const Camera_Profile *choose_preview_profile(const Camera_OutputCapability *cap,
                                                    int32_t target_w, int32_t target_h) {
    if (!cap || !cap->previewProfiles || cap->previewProfilesSize == 0)
        return NULL;
    if (target_w <= 0)
        target_w = 1280;
    if (target_h <= 0)
        target_h = 720;
    const Camera_Profile *best = NULL;
    int64_t best_score = INT64_MAX;
    for (uint32_t i = 0; i < cap->previewProfilesSize; ++i) {
        const Camera_Profile *p = cap->previewProfiles[i];
        if (!p || p->size.width == 0 || p->size.height == 0)
            continue;
        int64_t dw = (int64_t)p->size.width - target_w;
        int64_t dh = (int64_t)p->size.height - target_h;
        int64_t score = dw * dw + dh * dh;
        /* Prefer YUV_420_SP or RGBA_8888 preview profiles. */
        if (p->format != CAMERA_FORMAT_YUV_420_SP && p->format != CAMERA_FORMAT_RGBA_8888)
            score += (int64_t)1 << 40;
        if (score < best_score) {
            best_score = score;
            best = p;
        }
    }
    return best;
}

static const Camera_Profile *choose_photo_profile(const Camera_OutputCapability *cap) {
    if (!cap || !cap->photoProfiles || cap->photoProfilesSize == 0)
        return NULL;
    const Camera_Profile *best = NULL;
    uint64_t best_pixels = 0;
    for (uint32_t i = 0; i < cap->photoProfilesSize; ++i) {
        const Camera_Profile *p = cap->photoProfiles[i];
        if (!p || p->format != CAMERA_FORMAT_JPEG)
            continue;
        uint64_t pixels = (uint64_t)p->size.width * (uint64_t)p->size.height;
        if (!best || pixels > best_pixels) {
            best = p;
            best_pixels = pixels;
        }
    }
    return best;
}

static void stop_hardware(OHAbility_Camera *c) {
    if (!c)
        return;
    if (c->session) {
        (void)OH_CaptureSession_Stop(c->session);
        (void)OH_CaptureSession_Release(c->session);
        c->session = NULL;
    }
    if (c->preview_output) {
        (void)OH_PreviewOutput_Release(c->preview_output);
        c->preview_output = NULL;
    }
    if (c->photo_output) {
#ifdef __OHOS__
        if (__builtin_available(ohos 12.0.0, *)) {
#endif
            (void)OH_PhotoOutput_UnregisterPhotoAvailableCallback(c->photo_output,
                                                                  on_photo_available);
#ifdef __OHOS__
        }
#endif
        unregister_photo_owner(c->photo_output);
        (void)OH_PhotoOutput_Release(c->photo_output);
        c->photo_output = NULL;
    }
    if (c->input) {
        (void)OH_CameraInput_Close(c->input);
        (void)OH_CameraInput_Release(c->input);
        c->input = NULL;
    }
    if (c->manager) {
        (void)OH_Camera_DeleteCameraManager(c->manager);
        c->manager = NULL;
    }
}

static int camera_open_impl(const OHAbility_CameraOptions *options, OHAbility_CameraWake wake,
                            uintptr_t user, OHAbility_Camera **out) {
    OHAbility_CameraOptions opts = {0};
    if (options)
        opts = *options;

    OHAbility_Camera *c = calloc(1, sizeof(*c));
    if (!c)
        return OH_ABILITY_ERROR_NO_MEMORY;
    atomic_init(&c->refs, 1);
    atomic_init(&c->closing, false);
    pthread_mutex_init(&c->image_lock, NULL);
    pthread_mutex_init(&c->photo_lock, NULL);
    pthread_cond_init(&c->photo_cond, NULL);
    c->wake = wake;
    c->user = user;
    c->front = opts.front;

    c->image = OH_ConsumerSurface_Create();
    if (!c->image) {
        camera_release_ref(c);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    c->window = OH_NativeImage_AcquireNativeWindow(c->image);
    if (!c->window) {
        camera_release_ref(c);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    uint64_t surface_id = 0;
    if (OH_NativeImage_GetSurfaceId(c->image, &surface_id) != 0 || surface_id == 0) {
        camera_release_ref(c);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    OH_OnFrameAvailableListener listener = {.context = c, .onFrameAvailable = on_frame_available};
    if (OH_NativeImage_SetOnFrameAvailableListener(c->image, listener) != 0) {
        camera_release_ref(c);
        return OH_ABILITY_ERROR_BRIDGE;
    }

    char surface_id_str[32];
    snprintf(surface_id_str, sizeof(surface_id_str), "%" PRIu64, surface_id);

    Camera_Device *devices = NULL;
    uint32_t device_count = 0;
    Camera_OutputCapability *cap = NULL;
    int err = OH_ABILITY_ERROR_BRIDGE;

    if (OH_Camera_GetCameraManager(&c->manager) != CAMERA_OK || !c->manager)
        goto fail;
    if (OH_CameraManager_GetSupportedCameras(c->manager, &devices, &device_count) != CAMERA_OK ||
        !devices || device_count == 0) {
        err = OH_ABILITY_ERROR_UNSUPPORTED;
        goto fail;
    }

    Camera_Position want_pos = opts.front ? CAMERA_POSITION_FRONT : CAMERA_POSITION_BACK;
    const Camera_Device *selected = &devices[0];
    for (uint32_t i = 0; i < device_count; ++i) {
        if (devices[i].cameraPosition == want_pos) {
            selected = &devices[i];
            break;
        }
    }

    if (OH_CameraManager_GetSupportedCameraOutputCapability(c->manager, selected, &cap) !=
            CAMERA_OK ||
        !cap)
        goto fail;

    const Camera_Profile *preview_profile =
        choose_preview_profile(cap, opts.target_width, opts.target_height);
    if (!preview_profile) {
        err = OH_ABILITY_ERROR_UNSUPPORTED;
        goto fail;
    }
    c->width = (int32_t)preview_profile->size.width;
    c->height = (int32_t)preview_profile->size.height;

    if (OH_CameraManager_CreateCameraInput(c->manager, selected, &c->input) != CAMERA_OK ||
        !c->input)
        goto fail;
    if (OH_CameraInput_Open(c->input) != CAMERA_OK)
        goto fail;
    if (OH_CameraManager_CreatePreviewOutput(c->manager, preview_profile, surface_id_str,
                                             &c->preview_output) != CAMERA_OK ||
        !c->preview_output)
        goto fail;

    const Camera_Profile *photo_profile = choose_photo_profile(cap);
    if (photo_profile) {
        if (OH_CameraManager_CreatePhotoOutputWithoutSurface(c->manager, photo_profile,
                                                             &c->photo_output) == CAMERA_OK &&
            c->photo_output) {
            register_photo_owner(c->photo_output, c);
            if (OH_PhotoOutput_RegisterPhotoAvailableCallback(c->photo_output,
                                                              on_photo_available) != CAMERA_OK) {
                unregister_photo_owner(c->photo_output);
                (void)OH_PhotoOutput_Release(c->photo_output);
                c->photo_output = NULL;
            }
        }
    }

    if (OH_CameraManager_CreateCaptureSession(c->manager, &c->session) != CAMERA_OK || !c->session)
        goto fail;
    if (OH_CaptureSession_BeginConfig(c->session) != CAMERA_OK)
        goto fail;
    if (OH_CaptureSession_AddInput(c->session, c->input) != CAMERA_OK)
        goto fail;
    if (OH_CaptureSession_AddPreviewOutput(c->session, c->preview_output) != CAMERA_OK)
        goto fail;
    if (c->photo_output &&
        OH_CaptureSession_AddPhotoOutput(c->session, c->photo_output) != CAMERA_OK)
        goto fail;
    if (OH_CaptureSession_CommitConfig(c->session) != CAMERA_OK)
        goto fail;
    if (OH_CaptureSession_Start(c->session) != CAMERA_OK)
        goto fail;

    (void)OH_CameraManager_DeleteSupportedCameraOutputCapability(c->manager, cap);
    (void)OH_CameraManager_DeleteSupportedCameras(c->manager, devices, device_count);
    *out = c;
    return OH_ABILITY_ERROR_OK;

fail:
    if (cap && c->manager)
        (void)OH_CameraManager_DeleteSupportedCameraOutputCapability(c->manager, cap);
    if (devices && c->manager)
        (void)OH_CameraManager_DeleteSupportedCameras(c->manager, devices, device_count);
    atomic_store(&c->closing, true);
    stop_hardware(c);
    camera_release_ref(c);
    return err;
}

int OHAbility_CameraOpen(const OHAbility_CameraOptions *options, OHAbility_CameraWake wake,
                         uintptr_t user, OHAbility_Camera **out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
#ifdef __OHOS__
    if (__builtin_available(ohos 12.0.0, *)) {
        return camera_open_impl(options, wake, user, out);
    }
    return OH_ABILITY_ERROR_UNSUPPORTED;
#else
    return camera_open_impl(options, wake, user, out);
#endif
}

void OHAbility_CameraClose(OHAbility_Camera *c) {
    if (!c)
        return;
    atomic_store(&c->closing, true);
    pthread_mutex_lock(&c->photo_lock);
    if (c->photo_pending) {
        c->photo_status = OH_ABILITY_ERROR_CANCELLED;
        c->photo_done = true;
        pthread_cond_broadcast(&c->photo_cond);
    }
    pthread_mutex_unlock(&c->photo_lock);
    stop_hardware(c);
    camera_release_ref(c);
}

int OHAbility_CameraSize(OHAbility_Camera *c, int32_t *width, int32_t *height) {
    if (!c || !width || !height)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *width = c->width;
    *height = c->height;
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_CameraTakePhoto(OHAbility_Camera *c, const char *output_path, uint32_t timeout_ms) {
    if (!c || !output_path || !*output_path)
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (atomic_load(&c->closing))
        return OH_ABILITY_ERROR_CANCELLED;
    if (!c->photo_output)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    if (timeout_ms == 0)
        timeout_ms = 5000;

    size_t path_len = strlen(output_path) + 1;
    char *copy = malloc(path_len);
    if (!copy)
        return OH_ABILITY_ERROR_NO_MEMORY;
    memcpy(copy, output_path, path_len);

    pthread_mutex_lock(&c->photo_lock);
    if (c->photo_pending) {
        pthread_mutex_unlock(&c->photo_lock);
        free(copy);
        return OH_ABILITY_ERROR_NOT_READY;
    }
    free(c->photo_path);
    c->photo_path = copy;
    c->photo_pending = true;
    c->photo_done = false;
    c->photo_status = OH_ABILITY_ERROR_BRIDGE;
    pthread_mutex_unlock(&c->photo_lock);

    Camera_ErrorCode cap_rc = OH_PhotoOutput_Capture(c->photo_output);
    if (cap_rc != CAMERA_OK) {
        pthread_mutex_lock(&c->photo_lock);
        c->photo_pending = false;
        pthread_mutex_unlock(&c->photo_lock);
        return OH_ABILITY_ERROR_BRIDGE;
    }

    struct timespec deadline;
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += (time_t)(timeout_ms / 1000u);
    deadline.tv_nsec += (long)(timeout_ms % 1000u) * 1000000L;
    if (deadline.tv_nsec >= 1000000000L) {
        deadline.tv_sec += 1;
        deadline.tv_nsec -= 1000000000L;
    }

    int result = OH_ABILITY_ERROR_TIMEOUT;
    pthread_mutex_lock(&c->photo_lock);
    while (!c->photo_done && !atomic_load(&c->closing)) {
        int wrc = pthread_cond_timedwait(&c->photo_cond, &c->photo_lock, &deadline);
        if (wrc == ETIMEDOUT)
            break;
    }
    if (c->photo_done)
        result = c->photo_status;
    else if (atomic_load(&c->closing))
        result = OH_ABILITY_ERROR_CANCELLED;
    c->photo_pending = false;
    pthread_mutex_unlock(&c->photo_lock);
    return result;
}

int OHAbility_CameraAcquireFrame(OHAbility_Camera *c, OHAbility_CameraFrame **out) {
    if (!c || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    if (atomic_load(&c->closing))
        return OH_ABILITY_ERROR_NOT_READY;

    OHAbility_CameraFrame *f = calloc(1, sizeof(*f));
    if (!f)
        return OH_ABILITY_ERROR_NO_MEMORY;

    int fence = -1;
    pthread_mutex_lock(&c->image_lock);
    int rc = OH_NativeImage_AcquireNativeWindowBuffer(c->image, &f->window_buffer, &fence);
    pthread_mutex_unlock(&c->image_lock);
    if (rc) {
        free(f);
        return rc == 40601000 ? 1 : rc;
    }

    atomic_init(&f->refs, 1);
    pthread_mutex_init(&f->access_lock, NULL);
    f->owner = c;
    atomic_fetch_add(&c->refs, 1);

    if (fence >= 0) {
        struct pollfd p = {fence, POLLIN, 0};
        int ready;
        do {
            ready = poll(&p, 1, 1000);
        } while (ready < 0 && errno == EINTR);
        close(fence);
        if (ready <= 0 || !(p.revents & POLLIN))
            rc = OH_ABILITY_ERROR_TIMEOUT;
    }

    if (!rc) {
        OH_NativeBuffer *buf = NULL;
        if (OH_NativeBuffer_FromNativeWindowBuffer(f->window_buffer, &buf) == 0 && buf) {
            OH_NativeBuffer_Config cfg = {0};
            OH_NativeBuffer_GetConfig(buf, &cfg);
            f->width = cfg.width > 0 ? cfg.width : c->width;
            f->height = cfg.height > 0 ? cfg.height : c->height;
        } else {
            f->width = c->width;
            f->height = c->height;
        }
        int32_t transform = 0;
        if (OH_NativeWindow_NativeWindowHandleOpt(c->window, GET_TRANSFORM, &transform) == 0 &&
            transform >= 0 && transform <= 11)
            f->transform = transform;
    }

    if (!rc && (f->width <= 0 || f->height <= 0 || f->width > 8192 || f->height > 8192))
        rc = OH_ABILITY_ERROR_UNSUPPORTED;

    if (rc) {
        OHAbility_CameraFrameRelease(f);
        return rc;
    }
    *out = f;
    return OH_ABILITY_ERROR_OK;
}

void OHAbility_CameraFrameRetain(OHAbility_CameraFrame *f) {
    if (f)
        atomic_fetch_add(&f->refs, 1);
}

void OHAbility_CameraFrameRelease(OHAbility_CameraFrame *f) {
    if (!f || atomic_fetch_sub(&f->refs, 1) != 1)
        return;
    pthread_mutex_lock(&f->owner->image_lock);
    (void)OH_NativeImage_ReleaseNativeWindowBuffer(f->owner->image, f->window_buffer, -1);
    pthread_mutex_unlock(&f->owner->image_lock);
    pthread_mutex_destroy(&f->access_lock);
    camera_release_ref(f->owner);
    free(f);
}

static bool transform_swaps_axes(int32_t transform) {
    return transform == 1 || transform == 3 || transform == 6 || transform == 7;
}

int OHAbility_CameraFrameSize(OHAbility_CameraFrame *f, int32_t *width, int32_t *height) {
    if (!f || !width || !height)
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (transform_swaps_axes(f->transform)) {
        *width = f->height;
        *height = f->width;
    } else {
        *width = f->width;
        *height = f->height;
    }
    return OH_ABILITY_ERROR_OK;
}

static uint8_t clamp_u8(int v) { return (uint8_t)(v < 0 ? 0 : (v > 255 ? 255 : v)); }

static int copy_rgba_locked(OHAbility_CameraFrame *f, OHAbility_CameraRGBA *out) {
    memset(out, 0, sizeof(*out));
    OH_NativeBuffer *buffer = NULL;
    int rc = OH_NativeBuffer_FromNativeWindowBuffer(f->window_buffer, &buffer);
    if (rc || !buffer)
        return rc ? rc : OH_ABILITY_ERROR_UNSUPPORTED;
    OH_NativeBuffer_Config cfg = {0};
    OH_NativeBuffer_GetConfig(buffer, &cfg);

    int32_t w = f->width;
    int32_t h = f->height;
    if (w <= 0 || h <= 0 || cfg.width < w || cfg.height < h)
        return OH_ABILITY_ERROR_UNSUPPORTED;

    void *mapped = NULL;
    OH_NativeBuffer_Planes planes = {0};
    bool is_rgb = cfg.format == NATIVEBUFFER_PIXEL_FMT_RGBA_8888 ||
                  cfg.format == NATIVEBUFFER_PIXEL_FMT_RGBX_8888 ||
                  cfg.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888;
    bool is_nv21 = cfg.format == NATIVEBUFFER_PIXEL_FMT_YCRCB_420_SP;
    bool is_nv12 = cfg.format == NATIVEBUFFER_PIXEL_FMT_YCBCR_420_SP;
    if (!is_rgb && !is_nv21 && !is_nv12)
        return OH_ABILITY_ERROR_UNSUPPORTED;

    rc = OH_NativeBuffer_MapPlanes(buffer, &mapped, &planes);
    if (rc || !mapped || (is_rgb && planes.planeCount == 0) || (!is_rgb && planes.planeCount < 2)) {
        if (mapped) {
            (void)OH_NativeBuffer_Unmap(buffer);
            mapped = NULL;
        }
        rc = OH_NativeBuffer_Map(buffer, &mapped);
        if (rc || !mapped)
            return rc ? rc : OH_ABILITY_ERROR_BRIDGE;
        if (is_rgb) {
            planes.planeCount = 1;
            planes.planes[0] =
                (OH_NativeBuffer_Plane){0, (uint32_t)(cfg.stride > 0 ? cfg.stride : w * 4), 4};
        } else {
            uint32_t y_stride = (uint32_t)(cfg.stride > 0 ? cfg.stride : cfg.width);
            planes.planeCount = 2;
            planes.planes[0] = (OH_NativeBuffer_Plane){0, y_stride, 1};
            planes.planes[1] =
                (OH_NativeBuffer_Plane){(uint64_t)y_stride * (uint64_t)cfg.height, y_stride, 2};
        }
    }

    size_t out_len = (size_t)w * (size_t)h * 4u;
    uint8_t *rgba = malloc(out_len);
    if (!rgba) {
        (void)OH_NativeBuffer_Unmap(buffer);
        return OH_ABILITY_ERROR_NO_MEMORY;
    }

    const uint8_t *base = (const uint8_t *)mapped;
    if (is_rgb) {
        const uint8_t *src = base + planes.planes[0].offset;
        uint32_t row_stride = planes.planes[0].rowStride;
        for (int32_t y = 0; y < h; ++y) {
            const uint8_t *row = src + (size_t)y * row_stride;
            uint8_t *dst = rgba + (size_t)y * (size_t)w * 4u;
            for (int32_t x = 0; x < w; ++x) {
                uint8_t r = cfg.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888 ? row[x * 4 + 2]
                                                                           : row[x * 4 + 0];
                uint8_t g = row[x * 4 + 1];
                uint8_t b = cfg.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888 ? row[x * 4 + 0]
                                                                           : row[x * 4 + 2];
                uint8_t a = cfg.format == NATIVEBUFFER_PIXEL_FMT_RGBX_8888 ? 255 : row[x * 4 + 3];
                dst[x * 4 + 0] = (uint8_t)(((unsigned)r * a + 127u) / 255u);
                dst[x * 4 + 1] = (uint8_t)(((unsigned)g * a + 127u) / 255u);
                dst[x * 4 + 2] = (uint8_t)(((unsigned)b * a + 127u) / 255u);
                dst[x * 4 + 3] = a;
            }
        }
    } else {
        const uint8_t *y_plane = base + planes.planes[0].offset;
        const uint8_t *uv_plane = base + planes.planes[1].offset;
        uint32_t y_stride = planes.planes[0].rowStride;
        uint32_t uv_stride = planes.planes[1].rowStride;
        for (int32_t y = 0; y < h; ++y) {
            const uint8_t *y_row = y_plane + (size_t)y * y_stride;
            const uint8_t *uv_row = uv_plane + (size_t)(y / 2) * uv_stride;
            uint8_t *dst = rgba + (size_t)y * (size_t)w * 4u;
            for (int32_t x = 0; x < w; ++x) {
                int yv = (int)y_row[x];
                int c0 = (int)uv_row[(x & ~1) + 0];
                int c1 = (int)uv_row[(x & ~1) + 1];
                int u = (is_nv12 ? c0 : c1) - 128;
                int v = (is_nv12 ? c1 : c0) - 128;
                /* Full-range BT.601 YUV -> RGB (standard Android/OHOS camera preview). */
                int r = yv + ((359 * v) >> 8);
                int g = yv - ((88 * u + 183 * v) >> 8);
                int b = yv + ((454 * u) >> 8);
                dst[x * 4 + 0] = clamp_u8(r);
                dst[x * 4 + 1] = clamp_u8(g);
                dst[x * 4 + 2] = clamp_u8(b);
                dst[x * 4 + 3] = 255;
            }
        }
    }

    (void)OH_NativeBuffer_Unmap(buffer);
    out->rgba = rgba;
    out->length = out_len;
    out->width = w;
    out->height = h;
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_CameraFrameCopyRGBA(OHAbility_CameraFrame *f, OHAbility_CameraRGBA *out) {
    if (!f || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&f->access_lock);
    int rc = copy_rgba_locked(f, out);
    pthread_mutex_unlock(&f->access_lock);
    return rc;
}

static bool camera_external_supported(void) {
    GLint count = 0;
    glGetIntegerv(GL_NUM_EXTENSIONS, &count);
    for (GLint i = 0; i < count; ++i) {
        const char *name = (const char *)glGetStringi(GL_EXTENSIONS, (GLuint)i);
        if (name && !strcmp(name, "GL_OES_EGL_image_external_essl3"))
            return true;
    }
    return false;
}

static int import_camera_gl_locked(OHAbility_CameraFrame *source, OHAbility_CameraGLFrame **out) {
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
    if (!create || !destroy || !bind || !camera_external_supported())
        return OH_ABILITY_ERROR_UNSUPPORTED;

    OH_NativeBuffer *buffer = NULL;
    int rc = OH_NativeBuffer_FromNativeWindowBuffer(source->window_buffer, &buffer);
    if (rc || !buffer)
        return rc ? rc : OH_ABILITY_ERROR_UNSUPPORTED;
    OH_NativeBuffer_Config config = {0};
    OH_NativeBuffer_GetConfig(buffer, &config);
    if (source->width <= 0 || source->height <= 0 || config.width < source->width ||
        config.height < source->height)
        return OH_ABILITY_ERROR_UNSUPPORTED;

    OHAbility_CameraGLFrame *view = calloc(1, sizeof(*view));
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

    GLint previous = 0;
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

    OHAbility_CameraGLFrameInfo *info = &view->info;
    info->target = GL_TEXTURE_EXTERNAL_OES;
    OHAbility_CameraFrameSize(source, &info->width, &info->height);
    info->rotation = source->transform < 4   ? source->transform
                     : source->transform < 6 ? 0
                                             : 1 + (source->transform - 6) / 2;
    info->flip = source->transform < 4 ? 0 : (source->transform & 1) ? 2 : 1;
    info->transfer = 0;
    info->gamut = 0;
    info->crop_x = (float)source->width / (float)config.width;
    info->crop_y = (float)source->height / (float)config.height;
    info->range_offset = 0.0f;
    info->range_scale = 1.0f;

    OHAbility_CameraFrameRetain(source);
    view->source = source;
    *out = view;
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_CameraFrameImportGL(OHAbility_CameraFrame *source, OHAbility_CameraGLFrame **out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    if (!source)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&source->access_lock);
    int rc = import_camera_gl_locked(source, out);
    pthread_mutex_unlock(&source->access_lock);
    return rc;
}

int OHAbility_CameraGLFrameGetInfo(const OHAbility_CameraGLFrame *view,
                                   OHAbility_CameraGLFrameInfo *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    if (!view)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = view->info;
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_CameraGLFrameRelease(OHAbility_CameraGLFrame *view) {
    if (!view)
        return OH_ABILITY_ERROR_OK;
    if (eglGetCurrentDisplay() != view->display || eglGetCurrentContext() != view->context)
        return OH_ABILITY_ERROR_NOT_READY;
    glFinish();
    glDeleteTextures(1, &view->info.texture);
    bool destroyed = view->destroy(view->display, view->image);
    int rc = destroyed ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_BRIDGE;
    for (int i = 0; i < 16 && glGetError() != GL_NO_ERROR; ++i)
        rc = OH_ABILITY_ERROR_BRIDGE;
    OHAbility_CameraFrameRelease(view->source);
    free(view);
    return rc;
}
