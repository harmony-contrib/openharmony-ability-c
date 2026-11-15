#include "oh_ability_video.h"
#include "video_pixels.h"
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <multimedia/player_framework/avplayer.h>
#include <multimedia/player_framework/native_avbuffer.h>
#include <multimedia/player_framework/native_avformat.h>
#include <native_buffer/native_buffer.h>
#include <native_image/native_image.h>
#include <poll.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

struct OHAbility_Video {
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
};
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
void OHAbility_VideoClose(OHAbility_Video *v) {
    if (!v)
        return;
    atomic_store(&v->closing, true);
    if (v->player)
        OH_AVPlayer_ReleaseSync(v->player);
    if (v->image)
        OH_NativeImage_UnsetOnFrameAvailableListener(v->image);
    if (v->window)
        OH_NativeWindow_DestroyNativeWindow(v->window);
    if (v->image)
        OH_NativeImage_Destroy(&v->image);
    if (v->fd >= 0)
        close(v->fd);
    free(v->data);
    free(v);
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
    result = OH_ConsumerSurface_SetDefaultUsage(v->image, NATIVEBUFFER_USAGE_CPU_READ |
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

int OHAbility_VideoReadFrame(OHAbility_Video *v, OHAbility_VideoFrame *out) {
    if (!v || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    OHNativeWindowBuffer *window_buffer = NULL;
    int fence = -1;
    int result = OH_NativeImage_AcquireNativeWindowBuffer(v->image, &window_buffer, &fence);
    if (result == 40601000)
        return 1;
    if (result)
        return result;
    if (fence >= 0) {
        struct pollfd p = {fence, POLLIN, 0};
        int ready;
        do {
            ready = poll(&p, 1, 1000);
        } while (ready < 0 && errno == EINTR);
        close(fence);
        if (ready <= 0 || !(p.revents & POLLIN)) {
            result = OH_ABILITY_ERROR_TIMEOUT;
            goto release;
        }
    }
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
    default:
        result = OH_ABILITY_ERROR_UNSUPPORTED;
        goto release; /* HDR/10-bit not silently converted as SDR. */
    }
    OH_NativeBuffer_ColorSpace color = OH_COLORSPACE_NONE;
    (void)OH_NativeBuffer_GetColorSpace(buffer, &color);
    int matrix = config.height >= 720 ? 1 : 0;
    switch (color) {
    case OH_COLORSPACE_BT709_FULL:
        matrix = 3;
        break;
    case OH_COLORSPACE_BT709_LIMIT:
        matrix = 1;
        break;
    case OH_COLORSPACE_BT601_EBU_FULL:
    case OH_COLORSPACE_BT601_SMPTE_C_FULL:
        matrix = 2;
        break;
    case OH_COLORSPACE_BT601_EBU_LIMIT:
    case OH_COLORSPACE_BT601_SMPTE_C_LIMIT:
        matrix = 0;
        break;
    case OH_COLORSPACE_NONE:
    case OH_COLORSPACE_SRGB_FULL:
    case OH_COLORSPACE_SRGB_LIMIT:
        break;
    default:
        result = OH_ABILITY_ERROR_UNSUPPORTED;
        goto release;
    }
    void *mapped = NULL;
    OH_NativeBuffer_Planes planes = {0};
    result = OH_NativeBuffer_MapPlanes(buffer, &mapped, &planes);
    if (result && format <= VIDEO_RGBX) {
        result = OH_NativeBuffer_Map(buffer, &mapped);
        planes.planeCount = 1;
        planes.planes[0] = (OH_NativeBuffer_Plane){0, (uint32_t)config.stride, 4};
    }
    if (result)
        goto release;
    OHAbility_VideoPlane source[3] = {0};
    int expected = format <= VIDEO_RGBX ? 1 : format <= VIDEO_NV21 ? 2 : 3;
    int32_t transform = 0;
    result = OH_NativeWindow_NativeWindowHandleOpt(v->window, GET_TRANSFORM, &transform);
    if (!result && planes.planeCount >= (uint32_t)expected && planes.planeCount <= 4) {
        for (int i = 0; i < expected; ++i)
            source[i] = (OHAbility_VideoPlane){planes.planes[i].offset, planes.planes[i].rowStride,
                                               planes.planes[i].columnStride};
        int32_t width = 0, height = 0;
        OH_AVPlayer_GetVideoWidth(v->player, &width);
        OH_AVPlayer_GetVideoHeight(v->player, &height);
        /* Exclude decoder padding. Plane offsets/strides still describe the
         * full allocation, and are checked against its actual byte size. */
        if (width <= 0 || height <= 0 || width > config.width || height > config.height)
            result = OH_ABILITY_ERROR_UNSUPPORTED;
        else
            result = oh_video_pixels(mapped, (size_t)handle->size, width, height, format, source,
                                     matrix, transform, out);
    } else if (!result)
        result = OH_ABILITY_ERROR_UNSUPPORTED;
    OH_NativeBuffer_Unmap(buffer);
release : {
    int released = OH_NativeImage_ReleaseNativeWindowBuffer(v->image, window_buffer, -1);
    if (released) {
        OH_NativeWindow_NativeObjectUnreference(window_buffer);
        if (!result)
            result = released;
    }
    if (result) {
        free(out->rgba);
        memset(out, 0, sizeof(*out));
    }
    return result;
}
}
