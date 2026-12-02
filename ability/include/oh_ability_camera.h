/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_CAMERA_H
#define OH_ABILITY_CAMERA_H

#include "oh_ability_error.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OHAbility_Camera OHAbility_Camera;
typedef struct OHAbility_CameraFrame OHAbility_CameraFrame;
typedef struct OHAbility_CameraGLFrame OHAbility_CameraGLFrame;
typedef void (*OHAbility_CameraWake)(uintptr_t user);

typedef struct OHAbility_CameraOptions {
    bool front;
    int32_t target_width;  /* optional hint; 0 picks default preview size */
    int32_t target_height; /* optional hint; 0 picks default preview size */
} OHAbility_CameraOptions;

typedef struct OHAbility_CameraRGBA {
    uint8_t *rgba; /* malloc-owned premultiplied RGBA8, tightly packed; caller frees */
    size_t length;
    int32_t width, height;
} OHAbility_CameraRGBA;

typedef struct OHAbility_CameraGLFrameInfo {
    uint32_t texture, target;        /* GL_TEXTURE_EXTERNAL_OES (0x8D65) */
    int32_t width, height;           /* Oriented visible size */
    int32_t rotation;                /* Clockwise quarter turns, 0..3 */
    int32_t flip;                    /* 0: none, 1: horizontal, 2: vertical */
    int32_t transfer;                /* 0: SDR RGB */
    int32_t gamut;                   /* 0: BT.709 */
    float crop_x, crop_y;            /* Visible/allocation ratio */
    float range_offset, range_scale; /* Normalize RGB: (sample - offset) * scale */
} OHAbility_CameraGLFrameInfo;

/* Opens an NDK Camera preview/photo session backed by OH_NativeImage.
 * Requires ohos.permission.CAMERA on device. Wake may run on an arbitrary
 * native thread and must only signal work (never call camera APIs from Wake). */
int OHAbility_CameraOpen(const OHAbility_CameraOptions *options, OHAbility_CameraWake wake,
                         uintptr_t user, OHAbility_Camera **out);

/* Stops the camera capture session and releases camera hardware. Retained
 * OHAbility_CameraFrame instances keep the OH_NativeImage consumer alive until
 * their final Release. */
void OHAbility_CameraClose(OHAbility_Camera *camera);

/* Returns the configured preview stream dimensions. */
int OHAbility_CameraSize(OHAbility_Camera *camera, int32_t *width, int32_t *height);

/* Captures a still JPEG photo to output_path. timeout_ms == 0 uses 5000 ms. */
int OHAbility_CameraTakePhoto(OHAbility_Camera *camera, const char *output_path,
                              uint32_t timeout_ms);

/* Acquires the newest available preview frame. Returns 0 on success, 1 when no
 * new frame is ready, or negative OHAbility_Error. Each acquired frame owns one
 * reference; release it with OHAbility_CameraFrameRelease. */
int OHAbility_CameraAcquireFrame(OHAbility_Camera *camera, OHAbility_CameraFrame **out);
void OHAbility_CameraFrameRetain(OHAbility_CameraFrame *frame);
void OHAbility_CameraFrameRelease(OHAbility_CameraFrame *frame);
int OHAbility_CameraFrameSize(OHAbility_CameraFrame *frame, int32_t *width, int32_t *height);
int OHAbility_CameraFrameCopyRGBA(OHAbility_CameraFrame *frame, OHAbility_CameraRGBA *out);

/* Zero-copy GLES3 external OES texture import from the camera frame buffer.
 * Requires a current EGL display/context; Release must run on the same context. */
int OHAbility_CameraFrameImportGL(OHAbility_CameraFrame *frame, OHAbility_CameraGLFrame **out);
int OHAbility_CameraGLFrameGetInfo(const OHAbility_CameraGLFrame *frame,
                                   OHAbility_CameraGLFrameInfo *out);
int OHAbility_CameraGLFrameRelease(OHAbility_CameraGLFrame *frame);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_CAMERA_H */
