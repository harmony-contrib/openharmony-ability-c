/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_RESOURCE_NATIVE_H
#define OH_ABILITY_RESOURCE_NATIVE_H
#include <oh_ability.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct NativeResourceManager NativeResourceManager;
typedef struct OHAbility_ResourceManager OHAbility_ResourceManager;
/* Converts the inbound platform object inside its live N-API callback; only the
 * native manager is retained. No resource-manager N-API value escapes. */
int OHAbility_Resource_RegisterPlugin(void);
/* Acquire protects a native manager across session teardown. Release every handle.
 * Visit serializes SDK operations; finish/close raw files within the visit callback.
 * Do not recursively Visit the same handle. No callbacks run under the registry lock. */
OHAbility_ResourceManager *OHAbility_Resource_Acquire(void);
void OHAbility_Resource_Release(OHAbility_ResourceManager *manager);
int OHAbility_Resource_Visit(OHAbility_ResourceManager *manager,
                             void (*visit)(NativeResourceManager *native_manager, void *userdata),
                             void *userdata);
#ifdef __cplusplus
}
#endif
#endif
