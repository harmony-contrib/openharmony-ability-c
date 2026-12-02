/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * Global framework state and small shared helpers.
 */
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>

static char *oh_take_string(char **slot) {
    oh_state_lock();
    char *value = *slot;
    *slot = NULL;
    oh_state_unlock();
    return value ? value : oh_strdup("");
}
char *OHAbility_TakeInitialWantUri(void) { return oh_take_string(&g_oh_state.initial_want_uri); }
char *OHAbility_TakeWantParameters(void) { return oh_take_string(&g_oh_state.want_parameters); }
char *OHAbility_TakeContinuationData(void) { return oh_take_string(&g_oh_state.continuation_data); }
bool OHAbility_IsContinuationRestore(void) {
    oh_state_lock();
    bool value = g_oh_state.is_continuation;
    oh_state_unlock();
    return value;
}
int OHAbility_SetContinueSnapshot(const char *data) {
    if (!data)
        return OH_ABILITY_ERROR_INVALID_ARG;
    char *copy = oh_strdup(data);
    if (!copy)
        return OH_ABILITY_ERROR_BRIDGE;
    oh_state_lock();
    free(g_oh_state.continue_snapshot);
    g_oh_state.continue_snapshot = copy;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}
char *OHAbility_CopyContinueSnapshot(void) {
    oh_state_lock();
    char *copy = oh_strdup(g_oh_state.continue_snapshot);
    oh_state_unlock();
    return copy;
}

OHAbility_State g_oh_state = {
    .lock = PTHREAD_MUTEX_INITIALIZER,
    .event_cond = PTHREAD_COND_INITIALIZER,
};

void oh_state_lock(void) { pthread_mutex_lock(&g_oh_state.lock); }

void oh_state_unlock(void) { pthread_mutex_unlock(&g_oh_state.lock); }

char *oh_strdup(const char *src) {
    if (src == NULL) {
        src = "";
    }
    size_t len = strlen(src);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, src, len + 1);
    return copy;
}

int oh_validate_identifier(const char *label, const char *value) {
    if (label == NULL || value == NULL || value[0] == '\0') {
        return 0;
    }
    for (const char *p = value; *p != '\0'; ++p) {
        unsigned char c = (unsigned char)*p;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '.' || c == '_' || c == '-')) {
            return 0;
        }
    }
    return 1;
}

char *oh_napi_get_string(napi_env env, napi_value value) {
    size_t len = 0;
    if (napi_get_value_string_utf8(env, value, NULL, 0, &len) != napi_ok) {
        return oh_strdup("");
    }
    char *buffer = (char *)malloc(len + 1);
    if (buffer == NULL) {
        return oh_strdup("");
    }
    if (napi_get_value_string_utf8(env, value, buffer, len + 1, &len) != napi_ok) {
        free(buffer);
        return oh_strdup("");
    }
    return buffer;
}

ArkUI_NodeHandle OHAbility_GetMountedNode(void) {
    oh_state_lock();
    ArkUI_NodeHandle node = g_oh_state.mounted_node;
    oh_state_unlock();
    return node;
}

bool oh_find_mount_by_node(ArkUI_NodeHandle node, uint32_t *out_window_id) {
    if (!node || !out_window_id)
        return false;
    bool found = false;
    oh_state_lock();
    if (node == g_oh_state.mounted_node) {
        *out_window_id = 0;
        found = true;
    } else {
        for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
            OHAbility_WindowMount *mount = &g_oh_state.sub_mounts[i];
            if (mount->in_use && mount->node == node) {
                *out_window_id = mount->window_id;
                found = true;
                break;
            }
        }
    }
    oh_state_unlock();
    return found;
}

OHAbility_WindowMount *oh_window_mount_locked(uint32_t window_id, bool reserve) {
    if (window_id == 0)
        return NULL;
    OHAbility_WindowMount *available = NULL;
    for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
        OHAbility_WindowMount *mount = &g_oh_state.sub_mounts[i];
        if (mount->in_use && mount->window_id == window_id)
            return mount;
        if (!mount->in_use && available == NULL)
            available = mount;
    }
    if (!reserve || available == NULL)
        return NULL;
    *available = (OHAbility_WindowMount){.in_use = true, .window_id = window_id};
    return available;
}

ArkUI_NodeHandle OHAbility_GetMountedNodeFor(uint32_t window_id) {
    if (window_id == 0)
        return OHAbility_GetMountedNode();
    oh_state_lock();
    OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
    ArkUI_NodeHandle node = mount ? mount->node : NULL;
    oh_state_unlock();
    return node;
}
