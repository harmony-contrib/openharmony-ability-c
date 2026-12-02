/* SPDX-License-Identifier: MIT OR Apache-2.0 */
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
 * Acquire returns one owned reference; Retain/Release are thread-safe. Pixel
 * access and GL import serialize metadata access internally. UploadGL needs a current GLES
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

typedef enum OHAbility_VideoGLColorOutput {
    OH_ABILITY_VIDEO_GL_SDR = 0,
    OH_ABILITY_VIDEO_GL_EXTENDED_SRGB = 1
} OHAbility_VideoGLColorOutput;
typedef struct OHAbility_VideoGLUploadOptions {
    OHAbility_VideoGLColorOutput output;
    float reference_white_nits; /* SDR white represented by RGB 1; 1..10000. */
    float hlg_peak_nits;        /* HLG reference display peak; 400..10000. */
} OHAbility_VideoGLUploadOptions;
/* Extended output requires a renderable RGBA16F (or RGBA32F) destination of the
 * frame size. It preserves negative/out-of-range sRGB-encoded components and HDR
 * luminance, with premultiplied alpha. There is no tone mapping or gamut clipping.
 * The caller must negotiate and convert to its display's output color space;
 * this operation alone does not enable HDR presentation. SDR uses the existing
 * tone mapper. UploadGL is equivalent to SDR with white 203 and HLG peak 1000.
 * All options are required. Failure never silently falls back to SDR. */
int OHAbility_VideoNativeFrameUploadGLWithOptions(OHAbility_VideoNativeFrame *frame,
                                                  uint32_t texture,
                                                  const OHAbility_VideoGLUploadOptions *options);

typedef struct OHAbility_VideoColorInfo {
    int32_t transfer; /* Same transfer/gamut enums as VideoGLFrameInfo below. */
    int32_t gamut;
} OHAbility_VideoColorInfo;
/* Reads color metadata without a GL context or a pixel map. The frame remains
 * owned by the caller. Output is cleared on failure; unknown is not HDR. */
int OHAbility_VideoNativeFrameGetColorInfo(OHAbility_VideoNativeFrame *frame,
                                           OHAbility_VideoColorInfo *out);

/* A direct GLES3 view of one decoder buffer. Import does not map pixels, draw,
 * or allocate an intermediate color buffer. The returned texture is an
 * external OES sampler (target 0x8D65), not GL_TEXTURE_2D. Its sampled RGB is
 * straight alpha; apply the metadata below before compositing.
 *
 * Import and Release require the same current EGL display/context. Hold that
 * context's lifetime until Release, normally for one rendering transaction.
 * Release waits for its queued GPU reads, destroys the GL/EGL view, then returns
 * the decoder lease. The caller may release the original native frame or close
 * the player immediately after successful import. Import preserves GL state;
 * Release deletes the view texture, so restore caller-modified bindings first.
 * Invalid arguments and failed imports set *out to NULL. */
typedef struct OHAbility_VideoGLFrame OHAbility_VideoGLFrame;
typedef struct OHAbility_VideoGLFrameInfo {
    uint32_t texture, target;
    int32_t width, height;           /* Oriented visible size, not allocation size. */
    int32_t rotation;                /* Clockwise quarter turns, 0..3. */
    int32_t flip;                    /* 0: none, 1: horizontal, 2: vertical; before rotation. */
    int32_t transfer;                /* 0: already SDR RGB, 1: PQ, 2: HLG, 3: sRGB, 4: linear. */
    int32_t gamut;                   /* 0: BT.709, 1: BT.2020, 2: Display P3. */
    float crop_x, crop_y;            /* Visible/allocation size, after inverse orientation. */
    float range_offset, range_scale; /* Normalize RGB: (sample - offset) * scale. */
} OHAbility_VideoGLFrameInfo;
int OHAbility_VideoNativeFrameImportGL(OHAbility_VideoNativeFrame *frame,
                                       OHAbility_VideoGLFrame **out);
int OHAbility_VideoGLFrameGetInfo(const OHAbility_VideoGLFrame *frame,
                                  OHAbility_VideoGLFrameInfo *out);
/* On NOT_READY the context is wrong and the handle stays owned by the caller;
 * restore the creating context and retry. Other results consume the handle. */
int OHAbility_VideoGLFrameRelease(OHAbility_VideoGLFrame *frame);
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
