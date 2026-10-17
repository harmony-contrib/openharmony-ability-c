/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_deep_link.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_DeepLinkGetUriRequest;
static const OC_Type oc_DeepLinkGetUriResponse;
static const OC_Type oc_DeepLinkGetUriRequest = {OC_OBJECT, sizeof(OHAbility_DeepLinkGetUriRequest),
                                                 NULL, 0, NULL};
OHAbility_DeepLinkGetUriRequest *
OHAbility_DeepLinkGetUriRequest_Clone(const OHAbility_DeepLinkGetUriRequest *value) {
    return oc_clone(&oc_DeepLinkGetUriRequest, value);
}
void OHAbility_DeepLinkGetUriRequest_Clear(OHAbility_DeepLinkGetUriRequest *value) {
    oc_clear(&oc_DeepLinkGetUriRequest, value);
}
void OHAbility_DeepLinkGetUriRequest_Destroy(OHAbility_DeepLinkGetUriRequest *value) {
    oc_destroy(&oc_DeepLinkGetUriRequest, value);
}
static const OC_Field fields_DeepLinkGetUriResponse[] = {
    {"uri", offsetof(OHAbility_DeepLinkGetUriResponse, uri),
     offsetof(OHAbility_DeepLinkGetUriResponse, has_uri), &oc_string},
};
static const OC_Type oc_DeepLinkGetUriResponse = {
    OC_OBJECT, sizeof(OHAbility_DeepLinkGetUriResponse), fields_DeepLinkGetUriResponse, 1, NULL};
OHAbility_DeepLinkGetUriResponse *
OHAbility_DeepLinkGetUriResponse_Clone(const OHAbility_DeepLinkGetUriResponse *value) {
    return oc_clone(&oc_DeepLinkGetUriResponse, value);
}
void OHAbility_DeepLinkGetUriResponse_Clear(OHAbility_DeepLinkGetUriResponse *value) {
    oc_clear(&oc_DeepLinkGetUriResponse, value);
}
void OHAbility_DeepLinkGetUriResponse_Destroy(OHAbility_DeepLinkGetUriResponse *value) {
    oc_destroy(&oc_DeepLinkGetUriResponse, value);
}
typedef struct {
    OHAbility_DeepLinkGetUriResponse_Completion fn;
    void *data;
} Completion_DeepLinkGetUriResponse;
static void completed_DeepLinkGetUriResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_DeepLinkGetUriResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_GetInitialUri = {"ohos.deep-link", "get-initial-uri",
                                                            "ohos.deep-link.GetUriRequest",
                                                            "ohos.deep-link.GetUriResponse"};
int OHAbility_DeepLink_GetInitialUri(const OHAbility_DeepLinkGetUriRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_DeepLinkGetUriResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_DeepLinkGetUriResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetInitialUri, &oc_DeepLinkGetUriRequest, &oc_DeepLinkGetUriResponse,
                 request, options, completed_DeepLinkGetUriResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_DeepLink_GetInitialUriPromise(napi_env env,
                                                   const OHAbility_DeepLinkGetUriRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetInitialUri, &oc_DeepLinkGetUriRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_GetLatestUri = {"ohos.deep-link", "get-latest-uri",
                                                           "ohos.deep-link.GetUriRequest",
                                                           "ohos.deep-link.GetUriResponse"};
int OHAbility_DeepLink_GetLatestUri(const OHAbility_DeepLinkGetUriRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_DeepLinkGetUriResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_DeepLinkGetUriResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_GetLatestUri, &oc_DeepLinkGetUriRequest, &oc_DeepLinkGetUriResponse,
                 request, options, completed_DeepLinkGetUriResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_DeepLink_GetLatestUriPromise(napi_env env,
                                                  const OHAbility_DeepLinkGetUriRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_GetLatestUri, &oc_DeepLinkGetUriRequest, request, options, 0);
}
static OHAbility_DeepLink_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_DeepLink_RegisterPlugin(const OHAbility_DeepLink_Handlers *callbacks,
                                      void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.deep-link", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
