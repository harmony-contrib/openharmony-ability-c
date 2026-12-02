/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_DEVICE_H
#define OH_ABILITY_DEVICE_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Device battery status snapshot. Level is in [0.0, 1.0], or negative when unknown. */
typedef struct OHAbility_BatteryStatus {
    double level;
    bool charging;
    bool low_power;
} OHAbility_BatteryStatus;

/* Triggers a short tactile haptic pulse for kind ("selection", "light",
 * "medium", "heavy", "success", "warning", "error"). Requires
 * ohos.permission.VIBRATE on device. */
int OHAbility_PlayHaptic(const char *kind);

/* Queries current battery capacity and charging state via NDK BatteryInfo. */
int OHAbility_GetBatteryStatus(OHAbility_BatteryStatus *out);

/* Shows or hides the system navigation bar on window_id (API 15+ NDK). */
int OHAbility_SetNavigationBarEnabled(uint32_t window_id, bool enabled, bool animated);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_DEVICE_H */
