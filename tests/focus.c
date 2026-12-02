/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_state.h"

#if __has_include(<arkui/native_interface_focus.h>)
#include <arkui/native_interface_focus.h>
#else
#include <arkui/native_type.h>
#ifndef ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE
#define ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE 150001
#endif
#endif
#include <assert.h>
#include <string.h>

static ArkUI_NodeHandle expected_node;
static int focus_calls;
static ArkUI_ErrorCode focus_result;

/* Only the platform operation is replaced. Guarding, mount lookup and the
 * public facade execute against the real session state and Node N-API host. */
__attribute__((visibility("default"))) ArkUI_ErrorCode
OH_ArkUI_FocusRequest(ArkUI_NodeHandle node) {
    assert(node == expected_node);
    assert(node == OHAbility_GetMountedNodeFor(node == (ArkUI_NodeHandle)(uintptr_t)2 ? 88 : 0));
    ++focus_calls;
    return focus_result;
}

static void *focus_worker(void *data) {
    *(int *)data = OHAbility_FocusSurface(0);
    return NULL;
}

void oh_test_surface_focus(void) {
    assert(OHAbility_GetMountedNode() == NULL);
    assert(OHAbility_FocusSurface(0) == OH_ABILITY_ERROR_NOT_READY);
    assert(OHAbility_FocusSurface(88) == OH_ABILITY_ERROR_NOT_FOUND);

    oh_state_lock();
    OHAbility_WindowMount *mount = oh_window_mount_locked(88, true);
    assert(mount && !mount->node);
    g_oh_state.mounted_node = (ArkUI_NodeHandle)(uintptr_t)1;
    mount->node = (ArkUI_NodeHandle)(uintptr_t)2;
    oh_state_unlock();

    int worker_status = 0;
    pthread_t worker;
    assert(pthread_create(&worker, NULL, focus_worker, &worker_status) == 0);
    assert(pthread_join(worker, NULL) == 0);
    assert(worker_status == OH_ABILITY_ERROR_MAIN_THREAD);
    assert(focus_calls == 0);

    expected_node = (ArkUI_NodeHandle)(uintptr_t)1;
    assert(OHAbility_FocusSurface(0) == 0);
    expected_node = (ArkUI_NodeHandle)(uintptr_t)2;
    assert(OHAbility_FocusSurface(88) == 0);
    focus_result = ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE;
    assert(OHAbility_FocusSurface(88) == ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE);
    assert(focus_calls == 3);

    oh_state_lock();
    g_oh_state.env_closing = 1;
    oh_state_unlock();
    assert(OHAbility_FocusSurface(0) == OH_ABILITY_ERROR_NOT_READY);
    oh_state_lock();
    g_oh_state.env_closing = 0;
    g_oh_state.mounted_node = NULL;
    memset(mount, 0, sizeof(*mount));
    oh_state_unlock();
    assert(OHAbility_FocusSurface(0) == OH_ABILITY_ERROR_NOT_READY);
    assert(OHAbility_FocusSurface(88) == OH_ABILITY_ERROR_NOT_FOUND);
    assert(focus_calls == 3);
}
