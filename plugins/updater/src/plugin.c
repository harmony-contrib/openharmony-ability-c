/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_updater.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_UpdaterCheckRequest;
static const OC_Type oc_UpdaterCheckResponse;
static const OC_Type oc_UpdaterDownloadAndInstallRequest;
static const OC_Type oc_UpdaterDownloadAndInstallResponse;
static const OC_Type oc_UpdaterCheckRequest = {OC_OBJECT, sizeof(OHAbility_UpdaterCheckRequest),
                                               NULL, 0, NULL};
OHAbility_UpdaterCheckRequest *
OHAbility_UpdaterCheckRequest_Clone(const OHAbility_UpdaterCheckRequest *value) {
    return oc_clone(&oc_UpdaterCheckRequest, value);
}
void OHAbility_UpdaterCheckRequest_Clear(OHAbility_UpdaterCheckRequest *value) {
    oc_clear(&oc_UpdaterCheckRequest, value);
}
void OHAbility_UpdaterCheckRequest_Destroy(OHAbility_UpdaterCheckRequest *value) {
    oc_destroy(&oc_UpdaterCheckRequest, value);
}
static const OC_Field fields_UpdaterCheckResponse[] = {
    {"updateAvailable", offsetof(OHAbility_UpdaterCheckResponse, update_available), OC_REQUIRED,
     &oc_bool},
    {"currentVersion", offsetof(OHAbility_UpdaterCheckResponse, current_version), OC_REQUIRED,
     &oc_string},
    {"version", offsetof(OHAbility_UpdaterCheckResponse, version),
     offsetof(OHAbility_UpdaterCheckResponse, has_version), &oc_string},
    {"body", offsetof(OHAbility_UpdaterCheckResponse, body),
     offsetof(OHAbility_UpdaterCheckResponse, has_body), &oc_string},
    {"date", offsetof(OHAbility_UpdaterCheckResponse, date),
     offsetof(OHAbility_UpdaterCheckResponse, has_date), &oc_string},
};
static const OC_Type oc_UpdaterCheckResponse = {OC_OBJECT, sizeof(OHAbility_UpdaterCheckResponse),
                                                fields_UpdaterCheckResponse, 5, NULL};
OHAbility_UpdaterCheckResponse *
OHAbility_UpdaterCheckResponse_Clone(const OHAbility_UpdaterCheckResponse *value) {
    return oc_clone(&oc_UpdaterCheckResponse, value);
}
void OHAbility_UpdaterCheckResponse_Clear(OHAbility_UpdaterCheckResponse *value) {
    oc_clear(&oc_UpdaterCheckResponse, value);
}
void OHAbility_UpdaterCheckResponse_Destroy(OHAbility_UpdaterCheckResponse *value) {
    oc_destroy(&oc_UpdaterCheckResponse, value);
}
static const OC_Type oc_UpdaterDownloadAndInstallRequest = {
    OC_OBJECT, sizeof(OHAbility_UpdaterDownloadAndInstallRequest), NULL, 0, NULL};
OHAbility_UpdaterDownloadAndInstallRequest *OHAbility_UpdaterDownloadAndInstallRequest_Clone(
    const OHAbility_UpdaterDownloadAndInstallRequest *value) {
    return oc_clone(&oc_UpdaterDownloadAndInstallRequest, value);
}
void OHAbility_UpdaterDownloadAndInstallRequest_Clear(
    OHAbility_UpdaterDownloadAndInstallRequest *value) {
    oc_clear(&oc_UpdaterDownloadAndInstallRequest, value);
}
void OHAbility_UpdaterDownloadAndInstallRequest_Destroy(
    OHAbility_UpdaterDownloadAndInstallRequest *value) {
    oc_destroy(&oc_UpdaterDownloadAndInstallRequest, value);
}
static const OC_Field fields_UpdaterDownloadAndInstallResponse[] = {
    {"accepted", offsetof(OHAbility_UpdaterDownloadAndInstallResponse, accepted), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_UpdaterDownloadAndInstallResponse = {
    OC_OBJECT, sizeof(OHAbility_UpdaterDownloadAndInstallResponse),
    fields_UpdaterDownloadAndInstallResponse, 1, NULL};
OHAbility_UpdaterDownloadAndInstallResponse *OHAbility_UpdaterDownloadAndInstallResponse_Clone(
    const OHAbility_UpdaterDownloadAndInstallResponse *value) {
    return oc_clone(&oc_UpdaterDownloadAndInstallResponse, value);
}
void OHAbility_UpdaterDownloadAndInstallResponse_Clear(
    OHAbility_UpdaterDownloadAndInstallResponse *value) {
    oc_clear(&oc_UpdaterDownloadAndInstallResponse, value);
}
void OHAbility_UpdaterDownloadAndInstallResponse_Destroy(
    OHAbility_UpdaterDownloadAndInstallResponse *value) {
    oc_destroy(&oc_UpdaterDownloadAndInstallResponse, value);
}
typedef struct {
    OHAbility_UpdaterCheckResponse_Completion fn;
    void *data;
} Completion_UpdaterCheckResponse;
static void completed_UpdaterCheckResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_UpdaterCheckResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_UpdaterDownloadAndInstallResponse_Completion fn;
    void *data;
} Completion_UpdaterDownloadAndInstallResponse;
static void completed_UpdaterDownloadAndInstallResponse(int status, const void *value,
                                                        const char *error, void *data) {
    Completion_UpdaterDownloadAndInstallResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Check = {
    "ohos.updater", "check", "ohos.updater.CheckRequest", "ohos.updater.CheckResponse"};
int OHAbility_Updater_Check(const OHAbility_UpdaterCheckRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_UpdaterCheckResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UpdaterCheckResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Check, &oc_UpdaterCheckRequest, &oc_UpdaterCheckResponse, request,
                          options, completed_UpdaterCheckResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Updater_CheckPromise(napi_env env,
                                          const OHAbility_UpdaterCheckRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Check, &oc_UpdaterCheckRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_DownloadAndInstall = {
    "ohos.updater", "downloadAndInstall", "ohos.updater.DownloadAndInstallRequest",
    "ohos.updater.DownloadAndInstallResponse"};
int OHAbility_Updater_DownloadAndInstall(
    const OHAbility_UpdaterDownloadAndInstallRequest *request, const OHAbility_CallOptions *options,
    OHAbility_UpdaterDownloadAndInstallResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UpdaterDownloadAndInstallResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_DownloadAndInstall, &oc_UpdaterDownloadAndInstallRequest,
                          &oc_UpdaterDownloadAndInstallResponse, request, options,
                          completed_UpdaterDownloadAndInstallResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Updater_DownloadAndInstallPromise(
    napi_env env, const OHAbility_UpdaterDownloadAndInstallRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DownloadAndInstall, &oc_UpdaterDownloadAndInstallRequest,
                      request, options, 0);
}
static OHAbility_Updater_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Updater_RegisterPlugin(const OHAbility_Updater_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.updater", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
