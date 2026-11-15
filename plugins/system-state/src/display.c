#include "oh_ability_display_layout.h"
#include <oh_ability_error.h>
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
