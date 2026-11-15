#ifndef OH_ABILITY_VIDEO_H
#define OH_ABILITY_VIDEO_H
#include "oh_ability_error.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct OHAbility_Video OHAbility_Video;
typedef void (*OHAbility_VideoWake)(uintptr_t user);
typedef struct {
    const char *url;
    const char *path;
    const uint8_t *data;
    size_t length;
} OHAbility_VideoSource;
typedef struct {
    int32_t state; /* 0 loading, 1 ready, 2 buffering, 3 ended, 4 failed */
    int32_t error, width, height, duration_ms, position_ms;
} OHAbility_VideoStatus;
typedef struct {
    uint8_t *rgba; /* malloc-owned, premultiplied, tightly packed; free after use */
    size_t length;
    int32_t width, height;
} OHAbility_VideoFrame;
/* API 20+ (in-memory Data requires API 21, otherwise Open returns OH_ABILITY_ERROR_UNSUPPORTED).
 * All methods must be serialized by the caller on a worker; none
 * require ArkTS, N-API or a GL context. Wake may run on a native thread and must
 * only signal work: never call these APIs or wait for the worker from Wake.
 * Open copies Data (max 512 MiB), or retains an opened file descriptor until
 * Close. Source buffers/strings may be released after Open returns. URL streams
 * require ohos.permission.INTERNET. No player exists until explicitly opened.
 * Close synchronously releases the player before its source and consumer.
 * Return 0 on success, 1 for no frame, negative OHAbility_Error values or positive
 * platform error codes otherwise. Calls after Close are invalid. */
int OHAbility_VideoOpen(const OHAbility_VideoSource *source, OHAbility_VideoWake wake,
                        uintptr_t user, OHAbility_Video **out);
int OHAbility_VideoGetStatus(OHAbility_Video *video, OHAbility_VideoStatus *out);
int OHAbility_VideoReadFrame(OHAbility_Video *video, OHAbility_VideoFrame *out);
/* Native frames retain their consumer and remain valid after VideoClose. Each
 * Acquire returns one owned reference; Retain/Release are thread-safe. CopyRGBA
 * and UploadGL serialize access to each frame internally. UploadGL needs a current GLES
 * 3 context and writes an existing RGBA8 texture of the reported size, preserving
 * GL state. It imports the decoder buffer without CPU mapping, then performs a
 * GPU conversion; it is not end-to-end zero-copy and outputs SDR. */
typedef struct OHAbility_VideoNativeFrame OHAbility_VideoNativeFrame;
int OHAbility_VideoAcquireFrame(OHAbility_Video *video, OHAbility_VideoNativeFrame **out);
void OHAbility_VideoNativeFrameRetain(OHAbility_VideoNativeFrame *frame);
void OHAbility_VideoNativeFrameRelease(OHAbility_VideoNativeFrame *frame);
int OHAbility_VideoNativeFrameSize(OHAbility_VideoNativeFrame *frame, int32_t *width,
                                   int32_t *height);
int OHAbility_VideoNativeFrameCopyRGBA(OHAbility_VideoNativeFrame *frame,
                                       OHAbility_VideoFrame *out);
int OHAbility_VideoNativeFrameUploadGL(OHAbility_VideoNativeFrame *frame, uint32_t texture);
int OHAbility_VideoPlay(OHAbility_Video *video, bool playing);
int OHAbility_VideoSeek(OHAbility_Video *video, int32_t milliseconds);
int OHAbility_VideoSetLoop(OHAbility_Video *video, bool loop);
int OHAbility_VideoSetRate(OHAbility_Video *video, double rate);
int OHAbility_VideoSetVolume(OHAbility_Video *video, double volume);
void OHAbility_VideoClose(OHAbility_Video *video);
#ifdef __cplusplus
}
#endif
#endif
