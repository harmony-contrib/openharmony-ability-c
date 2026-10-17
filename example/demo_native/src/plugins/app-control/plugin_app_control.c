#include "demo_common.h"
#ifdef OH_ABILITY_PLUGIN_APP_CONTROL
#include <oh_ability_app_control.h>
#endif
int demo_register_app_control_plugin(void) {
#ifdef OH_ABILITY_PLUGIN_APP_CONTROL
    return OHAbility_AppControl_RegisterPlugin(NULL, NULL);
#else
    return OH_ABILITY_ERROR_OK;
#endif
}
