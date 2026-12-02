/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "video_pixels.h"
#include <assert.h>
#include <math.h>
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
    // P010: high 10 bits of each little-endian word, with interleaved UV.
    uint16_t p010[] = {64 << 6, 940 << 6, 64 << 6, 940 << 6, 512 << 6, 512 << 6};
    p[0] = (OHAbility_VideoPlane){0, 4, 2};
    p[1] = (OHAbility_VideoPlane){8, 4, 4};
    assert(oh_video_pixels((uint8_t *)p010, sizeof(p010), 2, 2, VIDEO_P010, p, 1, 0, &f) == 0);
    assert(f.rgba[0] == 0 && f.rgba[4] == 255 && f.rgba[5] == 255 && f.rgba[6] == 255);
    free(f.rgba);
    assert(oh_video_pixels((uint8_t *)p010, sizeof(p010) - 1, 2, 2, VIDEO_P010, p, 1, 0, &f) != 0);
    p010[0] = 324 << 6;
    p010[4] = 360 << 6;
    p010[5] = 960 << 6;
    assert(oh_video_pixels((uint8_t *)p010, sizeof(p010), 2, 2, VIDEO_P010, p, 0, 0, &f) == 0);
    assert(f.rgba[0] > 250 && f.rgba[1] < 3 && f.rgba[2] < 3);
    free(f.rgba);
    uint16_t u = p010[4];
    p010[4] = p010[5];
    p010[5] = u;
    assert(oh_video_pixels((uint8_t *)p010, sizeof(p010), 2, 2, VIDEO_P010_VU, p, 0, 0, &f) == 0);
    assert(f.rgba[0] > 250 && f.rgba[1] < 3 && f.rgba[2] < 3);
    free(f.rgba);
    uint32_t rgb10[] = {1023u | (3u << 30), 1023u << 20 | (1u << 30)};
    p[0] = (OHAbility_VideoPlane){0, 8, 4};
    assert(oh_video_pixels((uint8_t *)rgb10, sizeof(rgb10), 2, 1, VIDEO_RGBA1010102, p, 3, 0, &f) ==
           0);
    assert(f.rgba[0] == 255 && f.rgba[6] == 85 && f.rgba[7] == 85);
    free(f.rgba);
    // PQ 0/100/1000/10000 nit reference codes, neutral gamut and monotonic shoulder.
    float values[] = {0, .5080784f, .7518271f, 1}, previous = -1;
    for (unsigned i = 0; i < 4; ++i) {
        float r = values[i], g = r, b = r;
        oh_video_color_rgb(&r, &g, &b, 5, 1);
        assert(r >= 0 && r <= 1 && r >= previous && fabsf(r - g) < .001f && fabsf(r - b) < .001f);
        if (i == 0)
            assert(r < .001f);
        if (i == 1)
            assert(r > .60f && r < .64f);
        if (i >= 2)
            assert(r > .99f);
        previous = r;
    }
    float r = .75f, g = r, b = r;
    oh_video_color_rgb(&r, &g, &b, 5, 2);
    assert(r > .73f && r < .77f && fabsf(r - g) < .001f && fabsf(r - b) < .001f);
    puts("video pixels: stride, range, overflow, alpha, rotation, flip and YUV passed");
    return 0;
}
