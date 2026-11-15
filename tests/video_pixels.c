#include "video_pixels.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const uint8_t rgba[] = {255, 0, 0, 255, 0, 0, 255, 128};
    OHAbility_VideoPlane p[3] = {{0, 8, 4}, {0}, {0}};
    OHAbility_VideoFrame f;
    assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, 0, &f) == 0);
    assert(f.width == 2 && f.height == 1 && f.length == 8 && f.rgba[0] == 255 && f.rgba[6] == 128 &&
           f.rgba[7] == 128);
    free(f.rgba);
    for (int transform = 0; transform < 12; ++transform) {
        assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, transform, &f) == 0);
        assert(f.width * f.height == 2 && f.length == 8);
        assert((f.rgba[0] == 255) != (f.rgba[4] == 255));
        free(f.rgba);
    }
    assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, 1, &f) == 0);
    assert(f.width == 1 && f.height == 2 && f.rgba[0] == 255 && f.rgba[6] == 128);
    free(f.rgba);
    assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, 4, &f) == 0);
    assert(f.rgba[2] == 128 && f.rgba[4] == 255);
    free(f.rgba);
    assert(oh_video_pixels(rgba, 7, 2, 1, VIDEO_RGBA, p, 0, 0, &f) != 0 && !f.rgba);
    p[0].offset = UINT64_MAX;
    assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, 0, &f) != 0);
    p[0] = (OHAbility_VideoPlane){0, 8, UINT32_MAX};
    assert(oh_video_pixels(rgba, sizeof(rgba), 2, 1, VIDEO_RGBA, p, 0, 0, &f) != 0);
    uint8_t yuv[] = {16, 235, 16, 235, 128, 128};
    p[0] = (OHAbility_VideoPlane){0, 2, 1};
    p[1] = (OHAbility_VideoPlane){4, 2, 2};
    assert(oh_video_pixels(yuv, sizeof(yuv), 2, 2, VIDEO_NV12, p, 0, 0, &f) == 0);
    assert(f.rgba[0] == 0 && f.rgba[4] == 255 && f.rgba[7] == 255);
    free(f.rgba);
    assert(oh_video_pixels(yuv, 5, 2, 2, VIDEO_NV12, p, 0, 0, &f) != 0);
    yuv[0] = 81;
    yuv[4] = 90;
    yuv[5] = 240;
    assert(oh_video_pixels(yuv, sizeof(yuv), 2, 2, VIDEO_NV12, p, 0, 0, &f) == 0);
    assert(f.rgba[0] > 250 && f.rgba[1] < 3 && f.rgba[2] < 3);
    free(f.rgba);
    p[1] = (OHAbility_VideoPlane){4, 1, 1};
    p[2] = (OHAbility_VideoPlane){5, 1, 1};
    assert(oh_video_pixels(yuv, sizeof(yuv), 2, 2, VIDEO_I420, p, 0, 0, &f) == 0);
    assert(f.rgba[0] > 250 && f.rgba[1] < 3);
    free(f.rgba);
    assert(oh_video_pixels(yuv, sizeof(yuv), 4097, 4096, VIDEO_I420, p, 0, 0, &f) != 0);
    puts("video pixels: stride, range, overflow, alpha, rotation, flip and YUV passed");
    return 0;
}
