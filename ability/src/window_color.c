/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_error.h"
#include "oh_ability_window_color.h"

int OHAbility_NativeWindowSetColorSpace(OHNativeWindow *window,
                                        OHAbility_WindowColorSpace color_space) {
    if (!window || color_space < OH_ABILITY_WINDOW_COLOR_SRGB ||
        color_space > OH_ABILITY_WINDOW_COLOR_BT2020_PQ)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OH_NativeBuffer_ColorSpace native_space = OH_COLORSPACE_SRGB_FULL;
    OH_NativeBuffer_MetadataType metadata = OH_VIDEO_NONE;
    if (color_space == OH_ABILITY_WINDOW_COLOR_DISPLAY_P3)
        native_space = OH_COLORSPACE_P3_FULL;
    else if (color_space == OH_ABILITY_WINDOW_COLOR_BT2020_PQ) {
        native_space = OH_COLORSPACE_BT2020_PQ_FULL;
        metadata = OH_VIDEO_HDR_HDR10;
    }
    int result = OH_NativeWindow_SetColorSpace(window, native_space);
    if (result)
        return result;
    return OH_NativeWindow_SetMetadataValue(window, OH_HDR_METADATA_TYPE, sizeof(metadata),
                                            (uint8_t *)&metadata);
}
