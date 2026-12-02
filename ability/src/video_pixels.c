/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "video_pixels.h"
#include <math.h>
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
static float clamp(float x) { return fminf(fmaxf(x, 0), 1); }
static float linear(float x, int transfer) {
    x = clamp(x);
    if (transfer == 1) {
        float v = powf(x, 1.0f / 78.84375f);
        return 10000 *
               powf(fmaxf(v - .8359375f, 0) / (18.8515625f - 18.6875f * v), 1.0f / .1593017578125f);
    }
    if (transfer == 2)
        return x <= .5f ? x * x / 3 : (expf((x - .55991073f) / .17883277f) + .28466892f) / 12;
    if (transfer == 4)
        return x;
    return x <= .04045f ? x / 12.92f : powf((x + .055f) / 1.055f, 2.4f);
}
static float srgb(float x) {
    x = clamp(x);
    return x <= .0031308f ? 12.92f * x : 1.055f * powf(x, 1 / 2.4f) - .055f;
}
void oh_video_color_rgb(float *r, float *g, float *b, int matrix, int transfer) {
    if (!transfer)
        return;
    float rr = linear(*r, transfer), gg = linear(*g, transfer), bb = linear(*b, transfer);
    if (transfer == 2) {
        float y = matrix >= 6 ? .22897456f * rr + .69173852f * gg + .07928691f * bb
                              : .2627f * rr + .678f * gg + .0593f * bb;
        float gain = 1000 * powf(fmaxf(y, 0), .2f);
        rr *= gain;
        gg *= gain;
        bb *= gain;
    }
    if (matrix >= 6) {
        *r = 1.22494018f * rr - .22494018f * gg;
        *g = -.04205695f * rr + 1.04205695f * gg;
        *b = -.01963755f * rr - .07863605f * gg + 1.09827360f * bb;
    } else if (matrix >= 4) {
        *r = 1.660491f * rr - .587641f * gg - .072850f * bb;
        *g = -.124550f * rr + 1.132900f * gg - .008349f * bb;
        *b = -.018151f * rr - .100579f * gg + 1.118730f * bb;
    } else {
        *r = rr;
        *g = gg;
        *b = bb;
    }
    if (transfer == 1 || transfer == 2) {
        // SDR policy: luminance-preserving extended Reinhard, 203 nit input
        // reference and a 1000 nit shoulder. Not HDR-output preservation.
        float y = fmaxf(.2126f * *r + .7152f * *g + .0722f * *b, 0);
        float l = y / 203, white = 1000.0f / 203;
        float gain = (1 + l / (white * white)) / ((1 + l) * 203);
        *r *= gain;
        *g *= gain;
        *b *= gain;
    }
    *r = srgb(*r);
    *g = srgb(*g);
    *b = srgb(*b);
}
static uint32_t little(const uint8_t *p, int n) {
    uint32_t v = 0;
    for (int i = 0; i < n; ++i)
        v |= (uint32_t)p[i] << (8 * i);
    return v;
}
int oh_video_pixels(const uint8_t *data, size_t length, int w, int h, int format,
                    const OHAbility_VideoPlane p[3], int matrix, int transform,
                    OHAbility_VideoFrame *out) {
    return oh_video_pixels_color(data, length, w, h, format, p, matrix, 0, transform, out);
}
int oh_video_pixels_color(const uint8_t *data, size_t length, int w, int h, int format,
                          const OHAbility_VideoPlane p[3], int matrix, int transfer, int transform,
                          OHAbility_VideoFrame *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    bool rgb = format <= VIDEO_RGBX || format == VIDEO_RGBA1010102;
    bool ten = format == VIDEO_P010 || format == VIDEO_P010_VU;
    bool planar = format == VIDEO_I420 || format == VIDEO_YV12;
    bool full = matrix == 2 || matrix == 3 || matrix == 5 || matrix == 7;
    if (!data || !p || w < 1 || h < 1 || w > 4096 || h > 4096 || format < VIDEO_RGBA ||
        format > VIDEO_RGBA1010102 || matrix < 0 || matrix > 7 || transfer < 0 || transfer > 4 ||
        (matrix >= 6 && !rgb) || transform < 0 || transform > 11 ||
        !fits(p[0], w, h,
              rgb   ? 4
              : ten ? 2
                    : 1,
              length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    int cw = (w + 1) / 2, ch = (h + 1) / 2;
    if (!rgb && !fits(p[1], cw, ch, ten ? 4 : planar ? 1 : 2, length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (planar && !fits(p[2], cw, ch, 1, length))
        return OH_ABILITY_ERROR_INVALID_ARG;
    int rotation = transform < 4 ? transform : transform < 6 ? 0 : 1 + (transform - 6) / 2;
    bool flip_h = transform >= 4 && !(transform & 1), flip_v = transform >= 5 && (transform & 1);
    int ow = rotation & 1 ? h : w, oh = rotation & 1 ? w : h;
    uint8_t *rgba = malloc((size_t)w * h * 4);
    if (!rgba)
        return OH_ABILITY_ERROR_NO_MEMORY;
    float kr = matrix >= 4 ? .2627f : matrix & 1 ? .2126f : .299f;
    float kb = matrix >= 4 ? .0593f : matrix & 1 ? .0722f : .114f;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const uint8_t *v = data + p[0].offset + (size_t)y * p[0].row + (size_t)x * p[0].step;
            float rf, gf, bf, alpha = 1;
            if (rgb) {
                if (format == VIDEO_RGBA1010102) {
                    uint32_t bits = little(v, 4);
                    rf = (bits & 1023) / 1023.0f;
                    gf = ((bits >> 10) & 1023) / 1023.0f;
                    bf = ((bits >> 20) & 1023) / 1023.0f;
                    alpha = (bits >> 30) / 3.0f;
                } else {
                    rf = v[format == VIDEO_BGRA ? 2 : 0] / 255.0f;
                    gf = v[1] / 255.0f;
                    bf = v[format == VIDEO_BGRA ? 0 : 2] / 255.0f;
                    if (format != VIDEO_RGBX)
                        alpha = v[3] / 255.0f;
                }
                // Preserve the existing 8-bit RGB contract; HDR limited-range
                // RGB uses the coded range before inverse transfer.
                if (transfer && !full) {
                    float black = format == VIDEO_RGBA1010102 ? 64.0f / 1023 : 16.0f / 255;
                    float scale = format == VIDEO_RGBA1010102 ? 1023.0f / 876 : 255.0f / 219;
                    rf = (rf - black) * scale;
                    gf = (gf - black) * scale;
                    bf = (bf - black) * scale;
                }
            } else {
                const uint8_t *uv =
                    data + p[1].offset + (size_t)(y / 2) * p[1].row + (size_t)(x / 2) * p[1].step;
                float u, vv, luma;
                if (ten) {
                    luma = (little(v, 2) >> 6);
                    u = (little(uv + (format == VIDEO_P010_VU ? 2 : 0), 2) >> 6);
                    vv = (little(uv + (format == VIDEO_P010 ? 2 : 0), 2) >> 6);
                    u = (u - 512) / (full ? 1023.0f : 896);
                    vv = (vv - 512) / (full ? 1023.0f : 896);
                    luma = full ? luma / 1023 : (luma - 64) / 876;
                } else {
                    luma = v[0];
                    if (!planar) {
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
                    u = (u - 128) / (full ? 255.0f : 224);
                    vv = (vv - 128) / (full ? 255.0f : 224);
                    luma = full ? luma / 255 : (luma - 16) / 219;
                }
                rf = luma + 2 * (1 - kr) * vv;
                bf = luma + 2 * (1 - kb) * u;
                gf = (luma - kr * rf - kb * bf) / (1 - kr - kb);
            }
            oh_video_color_rgb(&rf, &gf, &bf, matrix, transfer);
            uint8_t r = byte_value(clamp(rf) * alpha * 255),
                    g = byte_value(clamp(gf) * alpha * 255),
                    b = byte_value(clamp(bf) * alpha * 255), a = byte_value(alpha * 255);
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
