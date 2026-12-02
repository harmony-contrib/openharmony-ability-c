/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_resource_native.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
/* SDK raw_file.h includes unguarded C++ references. These are its C ABI declarations. */
NativeResourceManager *OH_ResourceManager_InitNativeResourceManager(napi_env, napi_value);
void OH_ResourceManager_ReleaseNativeResourceManager(NativeResourceManager *);
struct OHAbility_ResourceManager {
    NativeResourceManager *native;
    size_t refs;
    pthread_mutex_t access;
};
static pthread_mutex_t registry_lock = PTHREAD_MUTEX_INITIALIZER;
static OHAbility_ResourceManager *current;
OHAbility_ResourceManager *OHAbility_Resource_Acquire(void) {
    pthread_mutex_lock(&registry_lock);
    OHAbility_ResourceManager *manager = current;
    if (manager)
        ++manager->refs;
    pthread_mutex_unlock(&registry_lock);
    return manager;
}
void OHAbility_Resource_Release(OHAbility_ResourceManager *manager) {
    if (!manager)
        return;
    pthread_mutex_lock(&registry_lock);
    bool last = --manager->refs == 0;
    pthread_mutex_unlock(&registry_lock);
    if (last) {
        OH_ResourceManager_ReleaseNativeResourceManager(manager->native);
        pthread_mutex_destroy(&manager->access);
        free(manager);
    }
}
int OHAbility_Resource_Visit(OHAbility_ResourceManager *manager,
                             void (*visit)(NativeResourceManager *, void *), void *userdata) {
    if (!manager || !visit)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&manager->access);
    visit(manager->native, userdata);
    pthread_mutex_unlock(&manager->access);
    return 0;
}
static int resource_event(napi_env env, const char *event, const char *request_type,
                          napi_value value, const char *response_type, napi_value *out,
                          void *data) {
    (void)data;
    if (strcmp(event, "resource-manager-ready"))
        return OH_ABILITY_ERROR_NOT_FOUND;
    if (strcmp(request_type, "ohos.resource.ResourceManagerRef") ||
        strcmp(response_type, "ohos.resource.ResourceManagerReadyResponse"))
        return OH_ABILITY_ERROR_INVALID_ARG;
    OHAbility_ResourceManager *manager = calloc(1, sizeof(*manager));
    if (!manager)
        return OH_ABILITY_ERROR_BRIDGE;
    manager->native = OH_ResourceManager_InitNativeResourceManager(env, value);
    if (!manager->native) {
        free(manager);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    manager->refs = 1;
    if (pthread_mutex_init(&manager->access, NULL)) {
        OH_ResourceManager_ReleaseNativeResourceManager(manager->native);
        free(manager);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    napi_value response, accepted;
    if (napi_create_object(env, &response) != napi_ok ||
        napi_get_boolean(env, true, &accepted) != napi_ok ||
        napi_set_named_property(env, response, "accepted", accepted) != napi_ok) {
        OHAbility_Resource_Release(manager);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    pthread_mutex_lock(&registry_lock);
    OHAbility_ResourceManager *old = current;
    current = manager;
    pthread_mutex_unlock(&registry_lock);
    OHAbility_Resource_Release(old);
    *out = response;
    return 0;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (!strcmp(event->kind, "ability-destroy") || !strcmp(event->kind, "session-dispose")) {
        pthread_mutex_lock(&registry_lock);
        OHAbility_ResourceManager *old = current;
        current = NULL;
        pthread_mutex_unlock(&registry_lock);
        OHAbility_Resource_Release(old);
    }
}
int OHAbility_Resource_RegisterPlugin(void) {
    const OHAbility_Plugin plugin = {.execution = OH_ABILITY_PLUGIN_ASYNC,
                                     .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
                                     .on_sync_event = resource_event,
                                     .on_lifecycle = lifecycle};
    return OHAbility_RegisterPlugin("ohos.resource", &plugin, NULL);
}
