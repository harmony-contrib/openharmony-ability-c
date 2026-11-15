#include "video_pixels.h"
#include <stdlib.h>
#include <string.h>

static bool fits(OHAbility_VideoPlane p, int w, int h, unsigned bytes, size_t length) {
    if (p.step < bytes || w < 1 || h < 1 || p.offset > length)
        return false;
    uint64_t row = (uint64_t)(w - 1) * p.step + bytes;
    if (row > p.row)
        return false;
    return (uint64_t)(h - 1) * p.row + row <= length - p.offset;
}
static uint8_t byte_value(float v) { return v <= 0 ? 0 : v >= 255 ? 255 : (uint8_t)(v + 0.5f); }
int oh_video_pixels(const uint8_t *data, size_t length, int w, int h, int format,
                    const OHAbility_VideoPlane p[3], int matrix, int transform,
                    OHAbility_VideoFrame *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    if (!data || !p || w < 1 || h < 1 || w > 4096 || h > 4096 || format < VIDEO_RGBA ||
        format > VIDEO_YV12 || matrix < 0 || matrix > 3 || transform < 0 || transform > 11 ||
        !fits(p[0], w, h, format <= VIDEO_RGBX ? 4 : 1, length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    int cw = (w + 1) / 2, ch = (h + 1) / 2;
    if (format >= VIDEO_NV12 && !fits(p[1], cw, ch, format <= VIDEO_NV21 ? 2 : 1, length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (format >= VIDEO_I420 && !fits(p[2], cw, ch, 1, length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    int rotation = transform < 4 ? transform : transform < 6 ? 0 : 1 + (transform - 6) / 2;
    bool flip_h = transform >= 4 && !(transform & 1), flip_v = transform >= 5 && (transform & 1);
    int ow = rotation & 1 ? h : w, oh = rotation & 1 ? w : h;
    uint8_t *rgba = malloc((size_t)w * h * 4);
    if (!rgba)
        return OH_ABILITY_ERROR_NO_MEMORY;
    float kr = matrix & 1 ? .2126f : .299f, kb = matrix & 1 ? .0722f : .114f;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const uint8_t *v = data + p[0].offset + (size_t)y * p[0].row + (size_t)x * p[0].step;
            uint8_t r, g, b, a = 255;
            if (format <= VIDEO_RGBX) {
                r = v[format == VIDEO_BGRA ? 2 : 0];
                g = v[1];
                b = v[format == VIDEO_BGRA ? 0 : 2];
                if (format != VIDEO_RGBX)
                    a = v[3];
                r = (uint8_t)((r * a + 127) / 255);
                g = (uint8_t)((g * a + 127) / 255);
                b = (uint8_t)((b * a + 127) / 255);
            } else {
                const uint8_t *uv =
                    data + p[1].offset + (size_t)(y / 2) * p[1].row + (size_t)(x / 2) * p[1].step;
                float u, vv;
                if (format <= VIDEO_NV21) {
                    u = uv[format == VIDEO_NV21];
                    vv = uv[format == VIDEO_NV12];
                } else {
                    u = uv[0];
                    vv = data[p[2].offset + (size_t)(y / 2) * p[2].row +
                              (size_t)(x / 2) * p[2].step];
                    if (format == VIDEO_YV12) {
                        float t = u;
                        u = vv;
                        vv = t;
                    }
                }
                float luma = v[0];
                u -= 128;
                vv -= 128;
                if (matrix < 2) {
                    luma = (luma - 16) * (255.0f / 219);
                    u *= 255.0f / 224;
                    vv *= 255.0f / 224;
                }
                float rf = luma + 2 * (1 - kr) * vv, bf = luma + 2 * (1 - kb) * u;
                r = byte_value(rf);
                b = byte_value(bf);
                g = byte_value((luma - kr * rf - kb * bf) / (1 - kr - kb));
            }
            int xx = flip_h ? w - 1 - x : x, yy = flip_v ? h - 1 - y : y, ox, oy;
            switch (rotation) {
            case 1:
                ox = h - 1 - yy;
                oy = xx;
                break;
            case 2:
                ox = w - 1 - xx;
                oy = h - 1 - yy;
                break;
            case 3:
                ox = yy;
                oy = w - 1 - xx;
                break;
            default:
                ox = xx;
                oy = yy;
            }
            size_t at = ((size_t)oy * ow + ox) * 4;
            rgba[at] = r;
            rgba[at + 1] = g;
            rgba[at + 2] = b;
            rgba[at + 3] = a;
        }
    out->rgba = rgba;
    out->width = ow;
    out->height = oh;
    out->length = (size_t)ow * oh * 4;
    return 0;
}
