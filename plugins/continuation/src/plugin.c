/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_continuation.h"
bool OHAbility_Continuation_IsRestore(void) { return OHAbility_IsContinuationRestore(); }
char *OHAbility_Continuation_TakeData(void) { return OHAbility_TakeContinuationData(); }
int OHAbility_Continuation_SetData(const char *data) { return OHAbility_SetContinueSnapshot(data); }
char *OHAbility_Continuation_CopySnapshot(void) { return OHAbility_CopyContinueSnapshot(); }
