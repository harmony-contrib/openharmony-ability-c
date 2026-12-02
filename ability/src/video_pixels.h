/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_VIDEO_PIXELS_H
#define OH_ABILITY_VIDEO_PIXELS_H
#include "oh_ability_video.h"
typedef struct {
    uint64_t offset;
    uint32_t row, step;
} OHAbility_VideoPlane;
enum {
    VIDEO_RGBA,
    VIDEO_BGRA,
    VIDEO_RGBX,
    VIDEO_NV12,
    VIDEO_NV21,
    VIDEO_I420,
    VIDEO_YV12,
    VIDEO_P010,
    VIDEO_P010_VU,
    VIDEO_RGBA1010102
};
/* matrix: 0 BT601 limited, 1 BT709 limited; add 2 for full range.
 * transform follows the NDK's 0..11 rotation/flip enum. All plane ranges are
 * checked against length before any pixel is read. */
int oh_video_pixels(const uint8_t *data, size_t length, int width, int height, int format,
                    const OHAbility_VideoPlane planes[3], int matrix, int transform,
                    OHAbility_VideoFrame *out);
/* matrix 4/5: BT2020 limited/full, 6/7: P3 limited/full (RGB only).
 * transfer 1: PQ, 2: HLG, 3: sRGB wide gamut, 4: linear wide gamut.
 * PQ/HLG are tone mapped to SDR; no HDR display metadata is implied. */
int oh_video_pixels_color(const uint8_t *data, size_t length, int width, int height, int format,
                          const OHAbility_VideoPlane planes[3], int matrix, int transfer,
                          int transform, OHAbility_VideoFrame *out);
void oh_video_color_rgb(float *r, float *g, float *b, int matrix, int transfer);
#endif
