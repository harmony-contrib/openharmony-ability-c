/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "video_internal.h"
#include "video_pixels.h"
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <multimedia/player_framework/avplayer.h>
#include <multimedia/player_framework/native_avbuffer.h>
#include <multimedia/player_framework/native_avformat.h>
#include <native_buffer/graphic_error_code.h>
#include <native_buffer/native_buffer.h>
#include <native_image/native_image.h>
#include <poll.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __OHOS__
#include <hilog/log.h>
#endif

struct OHAbility_Video {
    atomic_uint refs;
    pthread_mutex_t image_lock;
    OH_AVPlayer *player;
    OH_NativeImage *image;
    OHNativeWindow *window;
    OHAbility_VideoWake wake;
    uintptr_t user;
    uint8_t *data;
    OH_AVDataSourceExt source;
    int fd;
    atomic_int error;
    atomic_bool closing, buffering;
    /* Source description is copied while the player is alive. Retained frames
     * may need it after Close, when allocator color metadata is unavailable. */
    OHAbility_VideoSourceColor source_color;
};

static void read_source_color(OHAbility_Video *v) {
#ifdef __OHOS__
    if (__builtin_available(ohos 22.0.0, *)) {
#endif
        int32_t index = -1;
        v->source_color.error = OH_AVPlayer_GetCurrentTrack(v->player, 1, &index);
        if (v->source_color.error || index < 0)
            return;
        OH_AVFormat *format = OH_AVPlayer_GetTrackDescription(v->player, (uint32_t)index);
        if (!format) {
            v->source_color.error = OH_ABILITY_ERROR_NOT_READY;
            return;
        }
        int32_t primaries = 2, transfer = 2, matrix = 2, range = 0;
        OH_AVFormat_GetIntValue(format, OH_MD_KEY_COLOR_PRIMARIES, &primaries);
        OH_AVFormat_GetIntValue(format, OH_MD_KEY_TRANSFER_CHARACTERISTICS, &transfer);
        OH_AVFormat_GetIntValue(format, OH_MD_KEY_MATRIX_COEFFICIENTS, &matrix);
        OH_AVFormat_GetIntValue(format, OH_MD_KEY_RANGE_FLAG, &range);
        OH_AVFormat_Destroy(format);
        v->source_color.primaries = primaries;
        v->source_color.transfer = transfer;
        v->source_color.matrix = matrix;
        v->source_color.full_range = range != 0;
        v->source_color.valid = true;
#ifdef __OHOS__
    }
#endif
}

static int source_frame_color(OHAbility_VideoNativeFrame *f, OH_NativeBuffer *buffer, int *matrix,
                              int *transfer) {
    if (!f->source_color.valid)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    OH_NativeBuffer_Config config = {0};
    OH_NativeBuffer_GetConfig(buffer, &config);
    bool rgb = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBX_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_BGRA_8888 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102;
    bool ten = config.format == NATIVEBUFFER_PIXEL_FMT_RGBA_1010102 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_YCBCR_P010 ||
               config.format == NATIVEBUFFER_PIXEL_FMT_YCRCB_P010;
    int primaries = f->source_color.primaries, coefficients = f->source_color.matrix;
    *transfer = 0;
    switch (f->source_color.transfer) {
    case 1: /* BT.709 */
    case 2: /* Unspecified: conventional SDR, as for OH_COLORSPACE_NONE. */
    case 6: /* BT.601 */
        if (primaries != 1 && primaries != 2 && primaries != 5 && primaries != 6)
            return OH_ABILITY_ERROR_UNSUPPORTED;
        break;
    case 13: /* sRGB */
        *transfer = primaries == 9 || primaries == 12 ? 3 : 0;
        break;
    case 8: /* linear */
        *transfer = 4;
        break;
    case 16: /* PQ */
    case 18: /* HLG */
        if (!ten || (primaries != 9 && primaries != 12))
            return OH_ABILITY_ERROR_UNSUPPORTED;
        *transfer = f->source_color.transfer == 16 ? 1 : 2;
        break;
    default:
        return OH_ABILITY_ERROR_UNSUPPORTED;
    }
    if (primaries != 1 && primaries != 2 && primaries != 5 && primaries != 6 && primaries != 9 &&
        primaries != 12)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    if (rgb) {
        *matrix = primaries == 12 ? 7 : primaries == 9 ? 5 : 3;
        return 0;
    }
    if (primaries == 12)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    switch (coefficients) {
    case 1:
        *matrix = 1;
        break;
    case 5:
    case 6:
        *matrix = 0;
        break;
    case 9:
        *matrix = 4;
        break;
    case 2:
        *matrix = primaries == 9                     ? 4
                  : primaries == 1                   ? 1
                  : primaries == 5 || primaries == 6 ? 0
                  : f->height >= 720                 ? 1
                                                     : 0;
        break;
    default:
        return OH_ABILITY_ERROR_UNSUPPORTED;
    }
    if ((primaries == 9) != (*matrix == 4))
        return OH_ABILITY_ERROR_UNSUPPORTED;
    if (f->source_color.full_range)
        *matrix += *matrix == 4 ? 1 : 2;
    return 0;
}
static void notify(OHAbility_Video *v) {
    if (!atomic_load(&v->closing) && v->wake)
        v->wake(v->user);
}
static void info(OH_AVPlayer *player, AVPlayerOnInfoType kind, OH_AVFormat *body, void *user) {
    (void)player;
    OHAbility_Video *v = user;
    if (kind == AV_INFO_TYPE_BUFFERING_UPDATE) {
        int32_t type;
        if (OH_AVFormat_GetIntValue(body, OH_PLAYER_BUFFERING_TYPE, &type)) {
            if (type == AVPLAYER_BUFFERING_START)
                atomic_store(&v->buffering, true);
            else if (type == AVPLAYER_BUFFERING_END)
                atomic_store(&v->buffering, false);
        }
    }
    notify(v);
}
static void failed(OH_AVPlayer *player, int32_t error, const char *message, void *user) {
    (void)player;
    (void)message;
    OHAbility_Video *v = user;
    atomic_store(&v->error, error ? error : OH_ABILITY_ERROR_BRIDGE);
    notify(v);
}
static void frame_available(void *user) { notify(user); }
static int32_t read_data(OH_AVBuffer *buffer, int32_t length, int64_t position, void *user) {
    OHAbility_Video *v = user;
    if (!buffer || length < 0 || position < 0 || position > v->source.size)
        return -1;
    if (position == v->source.size)
        return -1; /* AVDataSource EOF */
    int32_t capacity = OH_AVBuffer_GetCapacity(buffer);
    uint8_t *target = OH_AVBuffer_GetAddr(buffer);
    if (!target || capacity < 0)
        return -1;
    int64_t count = v->source.size - position;
    if (count > length)
        count = length;
    if (count > capacity)
        count = capacity;
    memcpy(target, v->data + position, (size_t)count);
    return (int32_t)count;
}
static void video_release(OHAbility_Video *v) {
    if (atomic_fetch_sub(&v->refs, 1) != 1)
        return;
    if (v->window)
        OH_NativeWindow_DestroyNativeWindow(v->window);
    if (v->image)
        OH_NativeImage_Destroy(&v->image);
    if (v->fd >= 0)
        close(v->fd);
    free(v->data);
    pthread_mutex_destroy(&v->image_lock);
    free(v);
}
void OHAbility_VideoClose(OHAbility_Video *v) {
    if (!v)
        return;
    atomic_store(&v->closing, true);
    if (v->player)
        OH_AVPlayer_ReleaseSync(v->player);
    if (v->image)
        OH_NativeImage_UnsetOnFrameAvailableListener(v->image);
    video_release(v);
}
void OHAbility_VideoNativeFrameRetain(OHAbility_VideoNativeFrame *f) {
    if (f)
        atomic_fetch_add(&f->refs, 1);
}
void OHAbility_VideoNativeFrameRelease(OHAbility_VideoNativeFrame *f) {
    if (!f || atomic_fetch_sub(&f->refs, 1) != 1)
        return;
    OHAbility_Video *v = f->owner;
    pthread_mutex_lock(&v->image_lock);
    int rc = OH_NativeImage_ReleaseNativeWindowBuffer(v->image, f->window_buffer, -1);
    pthread_mutex_unlock(&v->image_lock);
    if (rc)
        OH_NativeWindow_NativeObjectUnreference(f->window_buffer);
    pthread_mutex_destroy(&f->access_lock);
    free(f);
    video_release(v);
}
int OHAbility_VideoNativeFrameSize(OHAbility_VideoNativeFrame *f, int32_t *w, int32_t *h) {
    if (!f || !w || !h)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *w = f->transform == 1 || f->transform == 3 || f->transform == 6 || f->transform == 7 ||
                 f->transform == 10 || f->transform == 11
             ? f->height
             : f->width;
    *h = *w == f->width ? f->height : f->width;
    return 0;
}
int OHAbility_VideoOpen(const OHAbility_VideoSource *source, OHAbility_VideoWake wake,
                        uintptr_t user, OHAbility_Video **out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    if (!source || (source->length && (!source->data || source->length > 512u * 1024u * 1024u)))
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (!source->length && !(source->path && *source->path) && !(source->url && *source->url))
        return OH_ABILITY_ERROR_INVALID_ARG;
    OHAbility_Video *v = calloc(1, sizeof(*v));
    if (!v)
        return OH_ABILITY_ERROR_NO_MEMORY;
    atomic_init(&v->refs, 1);
    pthread_mutex_init(&v->image_lock, NULL);
    v->fd = -1;
    v->wake = wake;
    v->user = user;
    atomic_init(&v->closing, false);
    atomic_init(&v->buffering, false);
    atomic_init(&v->error, 0);
    int result = OH_ABILITY_ERROR_NOT_READY;
    v->player = OH_AVPlayer_Create();
    v->image = OH_ConsumerSurface_Create();
    if (!v->player || !v->image)
        goto fail;
    result = OH_ConsumerSurface_SetDefaultUsage(v->image, NATIVEBUFFER_USAGE_HW_TEXTURE |
                                                              NATIVEBUFFER_USAGE_CPU_READ |
                                                              NATIVEBUFFER_USAGE_CPU_READ_OFTEN);
    if (result)
        goto fail;
    v->window = OH_NativeImage_AcquireNativeWindow(v->image);
    if (!v->window) {
        result = OH_ABILITY_ERROR_NOT_READY;
        goto fail;
    }
    result = OH_NativeImage_SetOnFrameAvailableListener(
        v->image, (OH_OnFrameAvailableListener){v, frame_available});
    if (result)
        goto fail;
    result = OH_AVPlayer_SetOnInfoCallback(v->player, info, v);
    if (result)
        goto fail;
    result = OH_AVPlayer_SetOnErrorCallback(v->player, failed, v);
    if (result)
        goto fail;
    if (source->length) {
        v->data = malloc(source->length);
        if (!v->data) {
            result = OH_ABILITY_ERROR_NO_MEMORY;
            goto fail;
        }
        memcpy(v->data, source->data, source->length);
        v->source = (OH_AVDataSourceExt){(int64_t)source->length, read_data};
#ifdef __OHOS__
        if (__builtin_available(ohos 21.0.0, *)) {
#endif
            result = OH_AVPlayer_SetDataSource(v->player, &v->source, v);
#ifdef __OHOS__
        } else {
            result = OH_ABILITY_ERROR_UNSUPPORTED;
        }
#endif
    } else if (source->path && *source->path) {
        v->fd = open(source->path, O_RDONLY | O_CLOEXEC);
        struct stat stat;
        if (v->fd < 0 || fstat(v->fd, &stat) || !S_ISREG(stat.st_mode) || stat.st_size <= 0) {
            result = OH_ABILITY_ERROR_NOT_FOUND;
            goto fail;
        }
        result = OH_AVPlayer_SetFDSource(v->player, v->fd, 0, stat.st_size);
    } else
        result = OH_AVPlayer_SetURLSource(v->player, source->url);
    if (result)
        goto fail;
    result = OH_AVPlayer_SetVideoSurface(v->player, v->window);
    if (result)
        goto fail;
    result = OH_AVPlayer_Prepare(v->player);
    if (result)
        goto fail;
    read_source_color(v);
    *out = v;
    return 0;
fail:
    OHAbility_VideoClose(v);
    return result;
}
int OHAbility_VideoGetStatus(OHAbility_Video *v, OHAbility_VideoStatus *out) {
    if (!v || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    AVPlayerState state;
    int result = OH_AVPlayer_GetState(v->player, &state);
    if (result)
        return result;
    out->error = atomic_load(&v->error);
    out->state = state == AV_ERROR || out->error              ? 4
                 : state == AV_COMPLETED                      ? 3
                 : state >= AV_PREPARED && state <= AV_PAUSED ? (atomic_load(&v->buffering) ? 2 : 1)
                                                              : 0;
    if (state >= AV_PREPARED && state <= AV_COMPLETED) {
        OH_AVPlayer_GetVideoWidth(v->player, &out->width);
        OH_AVPlayer_GetVideoHeight(v->player, &out->height);
        OH_AVPlayer_GetDuration(v->player, &out->duration_ms);
        OH_AVPlayer_GetCurrentTime(v->player, &out->position_ms);
    }
    return 0;
}
int OHAbility_VideoPlay(OHAbility_Video *v, bool playing) {
    if (!v)
        return OH_ABILITY_ERROR_INVALID_ARG;
    AVPlayerState state;
    int result = OH_AVPlayer_GetState(v->player, &state);
    if (result)
        return result;
    if (playing && state != AV_PLAYING)
        return OH_AVPlayer_Play(v->player);
    if (!playing && state == AV_PLAYING)
        return OH_AVPlayer_Pause(v->player);
    return 0;
}
int OHAbility_VideoSeek(OHAbility_Video *v, int32_t ms) {
    return !v || ms < 0 ? OH_ABILITY_ERROR_INVALID_ARG
                        : OH_AVPlayer_Seek(v->player, ms, AV_SEEK_CLOSEST);
}
int OHAbility_VideoSetLoop(OHAbility_Video *v, bool loop) {
    return v ? OH_AVPlayer_SetLooping(v->player, loop) : OH_ABILITY_ERROR_INVALID_ARG;
}
int OHAbility_VideoSetRate(OHAbility_Video *v, double rate) {
    return !v || !isfinite(rate) || rate < .125 || rate > 4
               ? OH_ABILITY_ERROR_INVALID_ARG
               : OH_AVPlayer_SetPlaybackRate(v->player, (float)rate);
}
int OHAbility_VideoSetVolume(OHAbility_Video *v, double volume) {
    return !v || !isfinite(volume) || volume < 0 || volume > 1
               ? OH_ABILITY_ERROR_INVALID_ARG
               : OH_AVPlayer_SetVolume(v->player, (float)volume, (float)volume);
}

int OHAbility_VideoAcquireFrame(OHAbility_Video *v, OHAbility_VideoNativeFrame **out) {
    if (!v || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    OHAbility_VideoNativeFrame *f = calloc(1, sizeof(*f));
    if (!f)
        return OH_ABILITY_ERROR_NO_MEMORY;
    int fence = -1;
    pthread_mutex_lock(&v->image_lock);
    int rc = OH_NativeImage_AcquireNativeWindowBuffer(v->image, &f->window_buffer, &fence);
    pthread_mutex_unlock(&v->image_lock);
    if (rc) {
        free(f);
        return rc == 40601000 ? 1 : rc;
    }
    atomic_init(&f->refs, 1);
    pthread_mutex_init(&f->access_lock, NULL);
    f->owner = v;
    atomic_fetch_add(&v->refs, 1);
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
    if (!rc)
        rc = OH_AVPlayer_GetVideoWidth(v->player, &f->width);
    if (!rc)
        rc = OH_AVPlayer_GetVideoHeight(v->player, &f->height);
    if (!rc && !v->source_color.valid)
        read_source_color(v);
    f->source_color = v->source_color;
    if (!rc)
        rc = OH_NativeWindow_NativeWindowHandleOpt(v->window, GET_TRANSFORM, &f->transform);
    if (!rc && (f->width <= 0 || f->height <= 0 || f->width > 4096 || f->height > 4096 ||
                f->transform < 0 || f->transform > 11))
        rc = OH_ABILITY_ERROR_UNSUPPORTED;
    if (rc) {
        OHAbility_VideoNativeFrameRelease(f);
        return rc;
    }
    *out = f;
    return 0;
}
int OHAbility_VideoReadFrame(OHAbility_Video *v, OHAbility_VideoFrame *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    OHAbility_VideoNativeFrame *f;
    int rc = OHAbility_VideoAcquireFrame(v, &f);
    if (rc)
        return rc;
    rc = OHAbility_VideoNativeFrameCopyRGBA(f, out);
    OHAbility_VideoNativeFrameRelease(f);
    return rc;
}
static int copy_frame(OHAbility_VideoNativeFrame *f, OHAbility_VideoFrame *out) {
    if (!f || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    OHNativeWindowBuffer *window_buffer = f->window_buffer;
    int result;
    const char *stage = "native-buffer";
    OH_NativeBuffer *buffer = NULL;
    result = OH_NativeBuffer_FromNativeWindowBuffer(window_buffer, &buffer);
    if (result)
        goto release;
    BufferHandle *handle = OH_NativeWindow_GetBufferHandleFromNative(window_buffer);
    OH_NativeBuffer_Config config;
    OH_NativeBuffer_GetConfig(buffer, &config);
    if (!handle || handle->size <= 0) {
        result = OH_ABILITY_ERROR_UNSUPPORTED;
        goto release;
    }
    stage = "pixel-format";
    int format;
    switch (config.format) {
    case NATIVEBUFFER_PIXEL_FMT_RGBA_8888:
        format = VIDEO_RGBA;
        break;
    case NATIVEBUFFER_PIXEL_FMT_BGRA_8888:
        format = VIDEO_BGRA;
        break;
    case NATIVEBUFFER_PIXEL_FMT_RGBX_8888:
        format = VIDEO_RGBX;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCBCR_420_SP:
        format = VIDEO_NV12;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCRCB_420_SP:
        format = VIDEO_NV21;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCBCR_420_P:
        format = VIDEO_I420;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCRCB_420_P:
        format = VIDEO_YV12;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCBCR_P010:
        format = VIDEO_P010;
        break;
    case NATIVEBUFFER_PIXEL_FMT_YCRCB_P010:
        format = VIDEO_P010_VU;
        break;
    case NATIVEBUFFER_PIXEL_FMT_RGBA_1010102:
        format = VIDEO_RGBA1010102;
        break;
    default:
        result = OH_ABILITY_ERROR_UNSUPPORTED;
        goto release;
    }
    int matrix, transfer;
    stage = "color-metadata";
    result = oh_video_native_color(f, &matrix, &transfer);
    if (result)
        goto release;
    void *mapped = NULL;
    OH_NativeBuffer_Planes planes = {0};
    stage = "map-planes";
    result = OH_NativeBuffer_MapPlanes(buffer, &mapped, &planes);
    bool rgb = format <= VIDEO_RGBX || format == VIDEO_RGBA1010102;
    if (rgb && (result || planes.planeCount == 0)) {
        stage = "map-rgb";
        /* Some allocators map packed RGB successfully but supply no plane
         * descriptors. Its layout is defined by the pixel format and byte
         * stride; multi-planar YUV still requires the allocator's descriptors. */
        if (result || !mapped)
            result = OH_NativeBuffer_Map(buffer, &mapped);
        planes.planeCount = 1;
        planes.planes[0] = (OH_NativeBuffer_Plane){0, (uint32_t)config.stride, 4};
    }
    if (result)
        goto release;
    OHAbility_VideoPlane source[3] = {0};
    int expected = rgb ? 1 : format == VIDEO_I420 || format == VIDEO_YV12 ? 3 : 2;
    int32_t transform = f->transform;
    stage = "convert-planes";
    result = 0;
    if (!result && planes.planeCount >= (uint32_t)expected && planes.planeCount <= 4) {
        bool ten = format == VIDEO_P010 || format == VIDEO_P010_VU;
        bool planar = format == VIDEO_I420 || format == VIDEO_YV12;
        uint32_t y_step = rgb ? 4u : ten ? 2u : 1u;
        uint32_t uv_step = ten ? 4u : planar ? 1u : 2u;
        int32_t width = f->width, height = f->height;
        /* Real HarmonyOS hardware allocators can populate OH_NativeBuffer_Plane
         * with rowStride = pixel step and columnStride = row pitch (swapped vs.
         * the NDK header comments). Normalize that exact layout before passing
         * planes to oh_video_pixels_color, which still enforces strict bounds. */
        bool swapped = width > 1 && config.stride > 0 &&
                       planes.planes[0].columnStride >= (uint32_t)config.stride &&
                       planes.planes[0].rowStride == y_step &&
                       planes.planes[0].columnStride > planes.planes[0].rowStride;
        for (int i = 1; i < expected && swapped; ++i) {
            if (planes.planes[i].rowStride != uv_step ||
                planes.planes[i].columnStride < planes.planes[i].rowStride)
                swapped = false;
        }
        for (int i = 0; i < expected; ++i) {
            uint32_t row = swapped ? planes.planes[i].columnStride : planes.planes[i].rowStride;
            uint32_t step = swapped ? planes.planes[i].rowStride : planes.planes[i].columnStride;
            source[i] = (OHAbility_VideoPlane){planes.planes[i].offset, row, step};
        }
        /* Exclude decoder padding. Plane offsets/strides still describe the
         * full allocation, and are checked against its actual byte size. */
        if (width <= 0 || height <= 0 || width > config.width || height > config.height)
            result = OH_ABILITY_ERROR_UNSUPPORTED;
        else
            result = oh_video_pixels_color(mapped, (size_t)handle->size, width, height, format,
                                           source, matrix, transfer, transform, out);
    } else if (!result)
        result = OH_ABILITY_ERROR_UNSUPPORTED;
#ifdef __OHOS__
    if (result) {
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, 0xD002700, "ohAbility",
            "video planes format=%{public}d allocation=%{public}dx%{public}d stride=%{public}d "
            "bytes=%{public}d count=%{public}u expected=%{public}d color=%{public}d/%{public}d "
            "transform=%{public}d",
            config.format, config.width, config.height, config.stride, handle->size,
            planes.planeCount, expected, matrix, transfer, transform);
        for (uint32_t i = 0; i < planes.planeCount && i < 4; i++)
            OH_LOG_Print(
                LOG_APP, LOG_ERROR, 0xD002700, "ohAbility",
                "video plane=%{public}u offset=%{public}llu row=%{public}u step=%{public}u", i,
                (unsigned long long)planes.planes[i].offset, planes.planes[i].rowStride,
                planes.planes[i].columnStride);
    }
#endif
    OH_NativeBuffer_Unmap(buffer);
release:
    if (result) {
#ifdef __OHOS__
        OH_LOG_Print(LOG_APP, LOG_ERROR, 0xD002700, "ohAbility",
                     "video copy stage=%{public}s code=%{public}d size=%{public}dx%{public}d",
                     stage, result, f->width, f->height);
#else
        (void)stage;
#endif
        free(out->rgba);
        memset(out, 0, sizeof(*out));
    }
    return result;
}

int oh_video_native_color(OHAbility_VideoNativeFrame *f, int *matrix, int *transfer) {
    OH_NativeBuffer *buffer = NULL;
    int rc = OH_NativeBuffer_FromNativeWindowBuffer(f->window_buffer, &buffer);
    if (rc)
        return rc;
    OH_NativeBuffer_ColorSpace color = OH_COLORSPACE_NONE;
    rc = OH_NativeBuffer_GetColorSpace(buffer, &color);
    if (rc == NATIVE_ERROR_UNKNOWN || rc == NATIVE_ERROR_BUFFER_STATE_INVALID ||
        rc == NATIVE_ERROR_UNSUPPORTED) {
        int fallback = source_frame_color(f, buffer, matrix, transfer);
#ifdef __OHOS__
        if (fallback) {
            OH_NativeBuffer_Config config = {0};
            OH_NativeBuffer_GetConfig(buffer, &config);
            OH_LOG_Print(
                LOG_APP, LOG_ERROR, 0xD002700, "ohAbility",
                "video color fallback=%{public}d sourceValid=%{public}d sourceError=%{public}d "
                "primary=%{public}d transfer=%{public}d matrix=%{public}d full=%{public}d "
                "format=%{public}d",
                fallback, f->source_color.valid, f->source_color.error, f->source_color.primaries,
                f->source_color.transfer, f->source_color.matrix, f->source_color.full_range,
                config.format);
        }
#endif
        return fallback;
    }
    if (rc)
        return rc;
    if (color == OH_COLORSPACE_NONE && f->source_color.valid)
        return source_frame_color(f, buffer, matrix, transfer);
    *matrix = f->height >= 720 ? 1 : 0;
    *transfer = 0;
    switch (color) {
    case OH_COLORSPACE_BT709_FULL:
        *matrix = 3;
        break;
    case OH_COLORSPACE_BT709_LIMIT:
        *matrix = 1;
        break;
    case OH_COLORSPACE_BT601_EBU_FULL:
    case OH_COLORSPACE_BT601_SMPTE_C_FULL:
        *matrix = 2;
        break;
    case OH_COLORSPACE_BT601_EBU_LIMIT:
    case OH_COLORSPACE_BT601_SMPTE_C_LIMIT:
        *matrix = 0;
        break;
    case OH_COLORSPACE_BT2020_HLG_FULL:
    case OH_COLORSPACE_DISPLAY_BT2020_HLG:
        *matrix = 5;
        *transfer = 2;
        break;
    case OH_COLORSPACE_BT2020_HLG_LIMIT:
        *matrix = 4;
        *transfer = 2;
        break;
    case OH_COLORSPACE_BT2020_PQ_FULL:
    case OH_COLORSPACE_DISPLAY_BT2020_PQ:
        *matrix = 5;
        *transfer = 1;
        break;
    case OH_COLORSPACE_BT2020_PQ_LIMIT:
        *matrix = 4;
        *transfer = 1;
        break;
    case OH_COLORSPACE_DISPLAY_BT2020_SRGB:
        *matrix = 5;
        *transfer = 3;
        break;
    case OH_COLORSPACE_P3_FULL:
    case OH_COLORSPACE_DISPLAY_P3_SRGB:
        *matrix = 7;
        *transfer = 3;
        break;
    case OH_COLORSPACE_P3_LIMIT:
        *matrix = 6;
        *transfer = 3;
        break;
    case OH_COLORSPACE_P3_PQ_FULL:
    case OH_COLORSPACE_DISPLAY_P3_PQ:
        *matrix = 7;
        *transfer = 1;
        break;
    case OH_COLORSPACE_P3_PQ_LIMIT:
        *matrix = 6;
        *transfer = 1;
        break;
    case OH_COLORSPACE_P3_HLG_FULL:
    case OH_COLORSPACE_DISPLAY_P3_HLG:
        *matrix = 7;
        *transfer = 2;
        break;
    case OH_COLORSPACE_P3_HLG_LIMIT:
        *matrix = 6;
        *transfer = 2;
        break;
    case OH_COLORSPACE_LINEAR_SRGB:
    case OH_COLORSPACE_LINEAR_BT709:
        *matrix = 3;
        *transfer = 4;
        break;
    case OH_COLORSPACE_LINEAR_P3:
        *matrix = 7;
        *transfer = 4;
        break;
    case OH_COLORSPACE_LINEAR_BT2020:
        *matrix = 5;
        *transfer = 4;
        break;
    case OH_COLORSPACE_SRGB_FULL:
    case OH_COLORSPACE_DISPLAY_SRGB:
        *matrix = 3;
        break;
    case OH_COLORSPACE_SRGB_LIMIT:
        *matrix = 1;
        break;
    case OH_COLORSPACE_NONE:
        break;
    default:
        return OH_ABILITY_ERROR_UNSUPPORTED;
    }
    return 0;
}

int OHAbility_VideoNativeFrameCopyRGBA(OHAbility_VideoNativeFrame *f, OHAbility_VideoFrame *out) {
    if (!f || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&f->access_lock);
    int rc = copy_frame(f, out);
    pthread_mutex_unlock(&f->access_lock);
    return rc;
}
