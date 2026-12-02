/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_display_layout.h"
#include <assert.h>
#include <oh_ability_error.h>
#include <stdio.h>
#include <window_manager/oh_display_manager.h>

static int fail_mode, fail_position;
static uint64_t queried;
static int color_failure, color_queries, color_destroyed;
static uint32_t spaces[] = {3, 10, 0xf0000001}, formats[] = {1, 2};
static NativeDisplayManager_DisplayColorSpace color_list = {3, spaces};
static NativeDisplayManager_DisplayHdrFormat hdr_list = {2, formats};
static NativeDisplayManager_DisplayInfo display_info;
NativeDisplayManager_ErrorCode
OH_NativeDisplayManager_CreateDisplayById(uint32_t id, NativeDisplayManager_DisplayInfo **out) {
    assert(id == 7);
    color_queries++;
    *out = color_failure == 2 ? NULL : &display_info;
    return color_failure == 1 ? DISPLAY_MANAGER_ERROR_SYSTEM_ABNORMAL : DISPLAY_MANAGER_OK;
}
void OH_NativeDisplayManager_DestroyDisplay(NativeDisplayManager_DisplayInfo *value) {
    assert(value == &display_info);
    color_destroyed++;
}

static void test_color(void) {
    OHAbility_DisplayColorCapabilities c = {0};
    display_info = (NativeDisplayManager_DisplayInfo){
        .id = 7, .isAlive = true, .colorSpace = &color_list, .hdrFormat = &hdr_list};
    assert(OHAbility_DisplayColorCapabilities_Get(7, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_DisplayColorCapabilities_Get(UINT64_C(0x100000007), &c) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    assert(color_queries == 0);
    assert(!OHAbility_DisplayColorCapabilities_Get(7, &c));
    assert(color_destroyed == 1 && c.color_spaces_known && c.hdr_formats_known);
    assert(c.color_spaces_length == 3 && c.hdr_formats_length == 2);
    assert(c.color_spaces != spaces && c.hdr_formats != formats);
    assert(c.color_spaces[0] == 3 && c.color_spaces[2] == 0xf0000001 && c.hdr_formats[1] == 2);
    spaces[0] = 99;
    assert(c.color_spaces[0] == 3);
    spaces[0] = 3;
    OHAbility_DisplayColorCapabilities_Free(&c);
    OHAbility_DisplayColorCapabilities_Free(&c);
    OHAbility_DisplayColorCapabilities_Free(NULL);
    assert(!c.color_spaces && !c.hdr_formats && !c.color_spaces_known && !c.hdr_formats_known);
    for (color_failure = 1; color_failure <= 2; ++color_failure) {
        assert(OHAbility_DisplayColorCapabilities_Get(7, &c) != 0);
        assert(!c.color_spaces && !c.hdr_formats && !c.color_spaces_known && !c.hdr_formats_known);
    }
    color_failure = 0;
    display_info.id = 8;
    assert(OHAbility_DisplayColorCapabilities_Get(7, &c) == OH_ABILITY_ERROR_BRIDGE);
    display_info.id = 7;
    display_info.isAlive = false;
    assert(OHAbility_DisplayColorCapabilities_Get(7, &c) == OH_ABILITY_ERROR_NOT_READY);
    display_info.isAlive = true;
    hdr_list.hdrFormats = NULL;
    assert(OHAbility_DisplayColorCapabilities_Get(7, &c) == OH_ABILITY_ERROR_BRIDGE);
    assert(!c.color_spaces && !c.hdr_formats); // first owned list must also be freed
    hdr_list.hdrFormats = formats;
    color_list.colorSpaceLength = UINT32_MAX;
    assert(OHAbility_DisplayColorCapabilities_Get(7, &c) == OH_ABILITY_ERROR_BRIDGE);
    color_list.colorSpaceLength = 0;
    hdr_list.hdrFormatLength = 0;
    assert(!OHAbility_DisplayColorCapabilities_Get(7, &c));
    assert(c.color_spaces_known && c.hdr_formats_known && !c.color_spaces_length &&
           !c.hdr_formats_length);
    OHAbility_DisplayColorCapabilities_Free(&c);
    display_info.colorSpace = NULL;
    display_info.hdrFormat = NULL;
    assert(!OHAbility_DisplayColorCapabilities_Get(7, &c));
    assert(!c.color_spaces_known && !c.hdr_formats_known);
    OHAbility_DisplayColorCapabilities_Free(&c);
    assert(color_queries == color_destroyed + 1); // sole successful-but-null native result
    puts("display color: owned copies, unknown/empty, malformed results and disconnect passed");
}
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
    test_color();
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
