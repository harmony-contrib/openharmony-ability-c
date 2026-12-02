/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_DISPLAY_LAYOUT_H
#define OH_ABILITY_DISPLAY_LAYOUT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct OHAbility_DisplayPosition {
    int32_t x, y;
    uint32_t source_mode;
} OHAbility_DisplayPosition;

/* API 20+. Coordinates are physical pixels relative to the primary display.
 * MAIN and EXTEND have actual positions; other source modes report (0, 0), as
 * specified by the platform. The caller owns the result, cleared on failure. */
int OHAbility_DisplayPosition_Get(uint64_t display_id, OHAbility_DisplayPosition *out);

typedef struct OHAbility_DisplayColorCapabilities {
    bool color_spaces_known, hdr_formats_known;
    uint32_t *color_spaces, *hdr_formats;
    size_t color_spaces_length, hdr_formats_length;
} OHAbility_DisplayColorCapabilities;
/* API 14+. Copies capabilities of this exact, alive display. Values use
 * the native display manager's DM_ColorSpace / DM_HDRFormat mapping. Color
 * codes are NOT ArkTS colorSpaceManager.ColorSpace or OH_NativeBuffer_ColorSpace
 * (for example, native BT2020_PQ = 3, DISPLAY_P3 = 9, SRGB = 10).
 * Unknown future values are preserved.
 * A missing native list is unknown; a present empty list is known empty.
 * The result is owned by the caller. Free it before reusing out. On failure out
 * is zeroed. IDs outside the native API's uint32 range are rejected. These are
 * display capabilities, not a promise that a particular EGL surface supports
 * HDR: its configuration and native-buffer metadata still need negotiation. */
int OHAbility_DisplayColorCapabilities_Get(uint64_t display_id,
                                           OHAbility_DisplayColorCapabilities *out);
void OHAbility_DisplayColorCapabilities_Free(OHAbility_DisplayColorCapabilities *value);

#ifdef __cplusplus
}
#endif
#endif
