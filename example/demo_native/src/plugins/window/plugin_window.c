/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* The historical demo uses the same optional public facade as other C hosts. */
#include "demo_common.h"
#ifdef OH_ABILITY_PLUGIN_WINDOW
#include <oh_ability_window.h>
#endif
int demo_register_window_plugin(void) {
#ifdef OH_ABILITY_PLUGIN_WINDOW
    return OHAbility_Window_RegisterPlugin(NULL, NULL);
#else
    return OH_ABILITY_ERROR_OK;
#endif
}
