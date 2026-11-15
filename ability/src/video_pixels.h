#ifndef OH_ABILITY_VIDEO_PIXELS_H
#define OH_ABILITY_VIDEO_PIXELS_H
#include "oh_ability_video.h"
typedef struct {
    uint64_t offset;
    uint32_t row, step;
} OHAbility_VideoPlane;
enum { VIDEO_RGBA, VIDEO_BGRA, VIDEO_RGBX, VIDEO_NV12, VIDEO_NV21, VIDEO_I420, VIDEO_YV12 };
/* matrix: 0 BT601 limited, 1 BT709 limited; add 2 for full range.
 * transform follows the NDK's 0..11 rotation/flip enum. All plane ranges are
 * checked against length before any pixel is read. */
int oh_video_pixels(const uint8_t *data, size_t length, int width, int height, int format,
                    const OHAbility_VideoPlane planes[3], int matrix, int transform,
                    OHAbility_VideoFrame *out);
#endif
