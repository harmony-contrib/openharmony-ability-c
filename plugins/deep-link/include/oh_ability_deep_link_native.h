/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_DEEP_LINK_NATIVE_H
#define OH_ABILITY_DEEP_LINK_NATIVE_H
#include <oh_ability.h>
#ifdef __cplusplus
extern "C" {
#endif
/* No main-thread round trip. Take drains state; free() the returned copy. */
char *OHAbility_DeepLink_TakeInitialUri(void);
char *OHAbility_DeepLink_TakeWantParameters(void);
#ifdef __cplusplus
}
#endif
#endif
