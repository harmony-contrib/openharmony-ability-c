#include "oh_ability_display_layout.h"
#include <assert.h>
#include <oh_ability_error.h>
#include <stdio.h>
#include <window_manager/oh_display_manager.h>

static int fail_mode, fail_position;
static uint64_t queried;
NativeDisplayManager_ErrorCode
OH_NativeDisplayManager_GetDisplaySourceMode(uint64_t id, NativeDisplayManager_SourceMode *mode) {
    queried = id;
    *mode = DISPLAY_SOURCE_MODE_EXTEND;
    return fail_mode ? DISPLAY_MANAGER_ERROR_SYSTEM_ABNORMAL : DISPLAY_MANAGER_OK;
}
NativeDisplayManager_ErrorCode OH_NativeDisplayManager_GetDisplayPosition(uint64_t id, int32_t *x,
                                                                          int32_t *y) {
    assert(id == queried);
    *x = -3840;
    *y = 240;
    return fail_position ? DISPLAY_MANAGER_ERROR_SYSTEM_ABNORMAL : DISPLAY_MANAGER_OK;
}
int main(void) {
    OHAbility_DisplayPosition p;
    assert(OHAbility_DisplayPosition_Get(0, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(!OHAbility_DisplayPosition_Get(UINT64_C(0x100000001), &p));
    assert(queried == UINT64_C(0x100000001));
    assert(p.x == -3840 && p.y == 240 && p.source_mode == DISPLAY_SOURCE_MODE_EXTEND);
    fail_position = 1;
    assert(OHAbility_DisplayPosition_Get(4, &p) == DISPLAY_MANAGER_ERROR_SYSTEM_ABNORMAL);
    assert(!p.x && !p.y && !p.source_mode);
    fail_position = 0;
    fail_mode = 1;
    p.x = p.y = 99;
    assert(OHAbility_DisplayPosition_Get(4, &p) == DISPLAY_MANAGER_ERROR_SYSTEM_ABNORMAL);
    assert(!p.x && !p.y && !p.source_mode);
    puts("display position: signed origins, 64-bit IDs and failure clearing passed");
}
