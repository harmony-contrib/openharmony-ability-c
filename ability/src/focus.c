#include "oh_state.h"

#if __has_include(<arkui/native_interface_focus.h>)
#include <arkui/native_interface_focus.h>
#else
#include <arkui/native_type.h>
#endif
#include <dlfcn.h>

int OHAbility_FocusSurface(uint32_t window_id) {
    oh_state_lock();
    bool main_thread =
        g_oh_state.cleanup_registered && pthread_equal(g_oh_state.bindings_thread, pthread_self());
    bool active = g_oh_state.bindings_valid && !g_oh_state.env_closing;
    oh_state_unlock();
    if (!main_thread)
        return OH_ABILITY_ERROR_MAIN_THREAD;
    if (!active)
        return OH_ABILITY_ERROR_NOT_READY;

    /* Resolve the mount at execution time on the UI thread, never on a worker
     * before queueing. ArkUI may synchronously call focus/blur handlers. */
    ArkUI_NodeHandle node = OHAbility_GetMountedNodeFor(window_id);
    if (!node)
        return window_id ? OH_ABILITY_ERROR_NOT_FOUND : OH_ABILITY_ERROR_NOT_READY;

    typedef ArkUI_ErrorCode (*FocusRequest)(ArkUI_NodeHandle);
    FocusRequest request = (FocusRequest)dlsym(RTLD_DEFAULT, "OH_ArkUI_FocusRequest");
    if (!request) {
        void *ace = dlopen("libace_ndk.z.so", RTLD_LAZY | RTLD_LOCAL);
        if (ace)
            request = (FocusRequest)dlsym(ace, "OH_ArkUI_FocusRequest");
    }
    if (!request)
        return OH_ABILITY_ERROR_UNSUPPORTED;
    return (int)request(node);
}
