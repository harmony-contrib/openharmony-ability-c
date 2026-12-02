/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_display_layout.h"
#include <oh_ability_error.h>
#include <stdlib.h>
#include <string.h>
#include <window_manager/oh_display_manager.h>

int OHAbility_DisplayPosition_Get(uint64_t display_id, OHAbility_DisplayPosition *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    OHAbility_DisplayPosition position = {0};
    NativeDisplayManager_SourceMode mode;
    int rc = OH_NativeDisplayManager_GetDisplaySourceMode(display_id, &mode);
    if (rc)
        return rc;
    rc = OH_NativeDisplayManager_GetDisplayPosition(display_id, &position.x, &position.y);
    if (rc)
        return rc;
    position.source_mode = (uint32_t)mode;
    *out = position;
    return 0;
}

void OHAbility_DisplayColorCapabilities_Free(OHAbility_DisplayColorCapabilities *value) {
    if (!value)
        return;
    free(value->color_spaces);
    free(value->hdr_formats);
    memset(value, 0, sizeof(*value));
}

static int copy_codes(const uint32_t *source, uint32_t count, uint32_t **out, size_t *length) {
    /* Reject malformed platform data before allocation or dereference. */
    if (count > 4096 || (count && !source))
        return OH_ABILITY_ERROR_BRIDGE;
    if (count) {
        *out = malloc((size_t)count * sizeof(**out));
        if (!*out)
            return OH_ABILITY_ERROR_NO_MEMORY;
        memcpy(*out, source, (size_t)count * sizeof(**out));
    }
    *length = count;
    return 0;
}

int OHAbility_DisplayColorCapabilities_Get(uint64_t display_id,
                                           OHAbility_DisplayColorCapabilities *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    if (display_id > UINT32_MAX)
        return OH_ABILITY_ERROR_INVALID_ARG;
    NativeDisplayManager_DisplayInfo *info = NULL;
    int rc = OH_NativeDisplayManager_CreateDisplayById((uint32_t)display_id, &info);
    if (!rc && (!info || info->id != display_id))
        rc = OH_ABILITY_ERROR_BRIDGE;
    if (!rc && !info->isAlive)
        rc = OH_ABILITY_ERROR_NOT_READY;
    OHAbility_DisplayColorCapabilities result = {0};
    if (!rc && info->colorSpace) {
        result.color_spaces_known = true;
        rc = copy_codes(info->colorSpace->colorSpaces, info->colorSpace->colorSpaceLength,
                        &result.color_spaces, &result.color_spaces_length);
    }
    if (!rc && info->hdrFormat) {
        result.hdr_formats_known = true;
        rc = copy_codes(info->hdrFormat->hdrFormats, info->hdrFormat->hdrFormatLength,
                        &result.hdr_formats, &result.hdr_formats_length);
    }
    if (info)
        OH_NativeDisplayManager_DestroyDisplay(info);
    if (rc)
        OHAbility_DisplayColorCapabilities_Free(&result);
    else
        *out = result;
    return rc;
}
