/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_WINDOW_COLOR_H
#define OH_ABILITY_WINDOW_COLOR_H

#include <native_window/external_window.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Encoded RGB written by a renderer. These are facade values, not the native
 * display-manager or native-buffer color-space enum values. */
typedef enum OHAbility_WindowColorSpace {
    OH_ABILITY_WINDOW_COLOR_SRGB = 0,
    OH_ABILITY_WINDOW_COLOR_DISPLAY_P3 = 1,
    OH_ABILITY_WINDOW_COLOR_BT2020_PQ = 2,
} OHAbility_WindowColorSpace;

/* Tag a caller-owned native window with its rendered color encoding and HDR
 * type. P3/SDR explicitly clear a previous HDR type (API 13+). This does not
 * choose an EGLConfig, change buffer precision, or prove display support.
 * Serialize with window drawing/disposal. Returns the native error unchanged;
 * after any error, do not present until a complete configuration succeeds.
 * No fabricated mastering-display or content-luminance metadata is written. */
int OHAbility_NativeWindowSetColorSpace(OHNativeWindow *window,
                                        OHAbility_WindowColorSpace color_space);

#ifdef __cplusplus
}
#endif
#endif
