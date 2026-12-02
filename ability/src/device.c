/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_device.h"
#include "oh_state.h"

#include <string.h>

#ifdef __OHOS__
#include <BasicServicesKit/ohbattery_info.h>
#include <sensors/vibrator.h>
#include <window_manager/oh_window.h>
#endif

#ifdef OH_ABILITY_NATIVE_TESTS
static pthread_mutex_t g_device_test_lock = PTHREAD_MUTEX_INITIALIZER;
static int32_t g_test_haptic_duration;
static int32_t g_test_haptic_usage;
static char g_test_haptic_kind[32];
static OHAbility_BatteryStatus g_test_battery = {
    .level = -1.0, .charging = false, .low_power = false};
static bool g_test_nav_enabled = true;
static bool g_test_nav_animated = false;
static uint32_t g_test_nav_window = 0;

void oh_device_test_set_battery(double level, bool charging, bool low_power) {
    pthread_mutex_lock(&g_device_test_lock);
    g_test_battery.level = level;
    g_test_battery.charging = charging;
    g_test_battery.low_power = low_power;
    pthread_mutex_unlock(&g_device_test_lock);
}

void oh_device_test_last_haptic(char *kind_out, size_t cap, int32_t *duration_out,
                                int32_t *usage_out) {
    pthread_mutex_lock(&g_device_test_lock);
    if (kind_out && cap > 0) {
        size_t len = strlen(g_test_haptic_kind);
        if (len >= cap)
            len = cap - 1;
        memcpy(kind_out, g_test_haptic_kind, len);
        kind_out[len] = '\0';
    }
    if (duration_out)
        *duration_out = g_test_haptic_duration;
    if (usage_out)
        *usage_out = g_test_haptic_usage;
    pthread_mutex_unlock(&g_device_test_lock);
}

void oh_device_test_last_nav_bar(uint32_t *window_id_out, bool *enabled_out, bool *animated_out) {
    pthread_mutex_lock(&g_device_test_lock);
    if (window_id_out)
        *window_id_out = g_test_nav_window;
    if (enabled_out)
        *enabled_out = g_test_nav_enabled;
    if (animated_out)
        *animated_out = g_test_nav_animated;
    pthread_mutex_unlock(&g_device_test_lock);
}
#endif

static void haptic_params(const char *kind, int32_t *duration_ms, int32_t *usage) {
    /* 5 = VIBRATOR_USAGE_TOUCH, 7 = VIBRATOR_USAGE_PHYSICAL_FEEDBACK */
    *duration_ms = 15;
    *usage = 5;
    if (strcmp(kind, "selection") == 0) {
        *duration_ms = 10;
        *usage = 5;
    } else if (strcmp(kind, "light") == 0) {
        *duration_ms = 15;
        *usage = 5;
    } else if (strcmp(kind, "medium") == 0) {
        *duration_ms = 25;
        *usage = 5;
    } else if (strcmp(kind, "heavy") == 0) {
        *duration_ms = 40;
        *usage = 7;
    } else if (strcmp(kind, "success") == 0) {
        *duration_ms = 20;
        *usage = 7;
    } else if (strcmp(kind, "warning") == 0) {
        *duration_ms = 35;
        *usage = 7;
    } else if (strcmp(kind, "error") == 0) {
        *duration_ms = 50;
        *usage = 7;
    }
}

int OHAbility_PlayHaptic(const char *kind) {
    if (!kind)
        return OH_ABILITY_ERROR_INVALID_ARG;
    int32_t duration_ms = 15;
    int32_t usage = 5;
    haptic_params(kind, &duration_ms, &usage);
#ifdef __OHOS__
    if (__builtin_available(ohos 11.0.0, *)) {
        Vibrator_Attribute attr = {0};
        attr.vibratorId = -1;
        attr.usage = (Vibrator_Usage)usage;
        int32_t rc = OH_Vibrator_PlayVibration(duration_ms, attr);
        return rc == 0 ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_BRIDGE;
    }
    return OH_ABILITY_ERROR_NOT_READY;
#elif defined(OH_ABILITY_NATIVE_TESTS)
    pthread_mutex_lock(&g_device_test_lock);
    size_t len = strlen(kind);
    if (len >= sizeof(g_test_haptic_kind))
        len = sizeof(g_test_haptic_kind) - 1;
    memcpy(g_test_haptic_kind, kind, len);
    g_test_haptic_kind[len] = '\0';
    g_test_haptic_duration = duration_ms;
    g_test_haptic_usage = usage;
    pthread_mutex_unlock(&g_device_test_lock);
    return OH_ABILITY_ERROR_OK;
#else
    (void)duration_ms;
    (void)usage;
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}

int OHAbility_GetBatteryStatus(OHAbility_BatteryStatus *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    out->level = -1.0;
    out->charging = false;
    out->low_power = false;
#ifdef __OHOS__
    if (__builtin_available(ohos 13.0.0, *)) {
        int32_t cap = OH_BatteryInfo_GetCapacity();
        if (cap >= 0 && cap <= 100)
            out->level = (double)cap / 100.0;
        BatteryInfo_BatteryPluggedType plugged = OH_BatteryInfo_GetPluggedType();
        out->charging = (plugged == PLUGGED_TYPE_AC || plugged == PLUGGED_TYPE_USB ||
                         plugged == PLUGGED_TYPE_WIRELESS);
        out->low_power = (cap >= 0 && cap <= 20 && !out->charging);
        return OH_ABILITY_ERROR_OK;
    }
    return OH_ABILITY_ERROR_NOT_READY;
#elif defined(OH_ABILITY_NATIVE_TESTS)
    pthread_mutex_lock(&g_device_test_lock);
    *out = g_test_battery;
    pthread_mutex_unlock(&g_device_test_lock);
    return OH_ABILITY_ERROR_OK;
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}

int OHAbility_SetNavigationBarEnabled(uint32_t window_id, bool enabled, bool animated) {
#ifdef __OHOS__
    if (__builtin_available(ohos 15.0.0, *)) {
        int32_t native_id = 0;
        if (window_id > 0) {
            oh_state_lock();
            OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
            if (mount != NULL)
                native_id = (int32_t)mount->native_window_id;
            oh_state_unlock();
            if (native_id == 0)
                return OH_ABILITY_ERROR_NOT_READY;
        }
        int32_t rc = OH_WindowManager_SetWindowNavigationBarEnabled(native_id, enabled, animated);
        return rc == 0 ? OH_ABILITY_ERROR_OK : OH_ABILITY_ERROR_BRIDGE;
    }
    return OH_ABILITY_ERROR_NOT_READY;
#elif defined(OH_ABILITY_NATIVE_TESTS)
    pthread_mutex_lock(&g_device_test_lock);
    g_test_nav_window = window_id;
    g_test_nav_enabled = enabled;
    g_test_nav_animated = animated;
    pthread_mutex_unlock(&g_device_test_lock);
    return OH_ABILITY_ERROR_OK;
#else
    (void)window_id;
    (void)enabled;
    (void)animated;
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}
