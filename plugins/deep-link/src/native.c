/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_deep_link_native.h"
char *OHAbility_DeepLink_TakeInitialUri(void) { return OHAbility_TakeInitialWantUri(); }
char *OHAbility_DeepLink_TakeWantParameters(void) { return OHAbility_TakeWantParameters(); }
