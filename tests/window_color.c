/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_error.h"
#include "oh_ability_window_color.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static int color_calls, metadata_calls, color_error, metadata_error;
static OH_NativeBuffer_ColorSpace space;
static OH_NativeBuffer_MetadataType kind;
static OHNativeWindow *const window = (OHNativeWindow *)(uintptr_t)42;
int32_t OH_NativeWindow_SetColorSpace(OHNativeWindow *value, OH_NativeBuffer_ColorSpace color) {
    assert(value == window);
    color_calls++;
    if (!color_error)
        space = color;
    return color_error;
}
int32_t OH_NativeWindow_SetMetadataValue(OHNativeWindow *value, OH_NativeBuffer_MetadataKey key,
                                         int32_t size, uint8_t *bytes) {
    assert(value == window && key == OH_HDR_METADATA_TYPE && size == sizeof(kind) && bytes);
    metadata_calls++;
    if (!metadata_error)
        memcpy(&kind, bytes, sizeof(kind));
    return metadata_error;
}
int main(void) {
    assert(OHAbility_NativeWindowSetColorSpace(NULL, 0) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_NativeWindowSetColorSpace(window, -1) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_NativeWindowSetColorSpace(window, 3) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(!color_calls && !metadata_calls);
    assert(!OHAbility_NativeWindowSetColorSpace(window, OH_ABILITY_WINDOW_COLOR_BT2020_PQ));
    assert(space == OH_COLORSPACE_BT2020_PQ_FULL && kind == OH_VIDEO_HDR_HDR10);
    assert(!OHAbility_NativeWindowSetColorSpace(window, OH_ABILITY_WINDOW_COLOR_DISPLAY_P3));
    assert(space == OH_COLORSPACE_P3_FULL && kind == OH_VIDEO_NONE);
    assert(!OHAbility_NativeWindowSetColorSpace(window, OH_ABILITY_WINDOW_COLOR_BT2020_PQ));
    assert(!OHAbility_NativeWindowSetColorSpace(window, OH_ABILITY_WINDOW_COLOR_SRGB));
    assert(space == OH_COLORSPACE_SRGB_FULL && kind == OH_VIDEO_NONE);
    color_error = 41207000;
    int before = metadata_calls;
    assert(OHAbility_NativeWindowSetColorSpace(window, 2) == color_error);
    assert(metadata_calls == before && space == OH_COLORSPACE_SRGB_FULL);
    color_error = 0;
    metadata_error = 50102000;
    assert(OHAbility_NativeWindowSetColorSpace(window, 2) == metadata_error);
    metadata_error = 0;
    assert(!OHAbility_NativeWindowSetColorSpace(window, 0));
    assert(space == OH_COLORSPACE_SRGB_FULL && kind == OH_VIDEO_NONE);
    puts("window color: HDR/P3/SDR transitions, reset, invalid arguments and native failures "
         "passed");
}
