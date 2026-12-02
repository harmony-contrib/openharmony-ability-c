/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_CONTINUATION_H
#define OH_ABILITY_CONTINUATION_H
#include <oh_ability.h>
#ifdef __cplusplus
extern "C" {
#endif
/* No bridge registration or ArkTS factory. All functions are thread-safe.
 * Returned strings are malloc-owned; free() them. Snapshot survives Ability recreation. */
bool OHAbility_Continuation_IsRestore(void);
char *OHAbility_Continuation_TakeData(void);
int OHAbility_Continuation_SetData(const char *data);
char *OHAbility_Continuation_CopySnapshot(void);
#ifdef __cplusplus
}
#endif
#endif
