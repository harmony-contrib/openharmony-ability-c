/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_url.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_UrlOpenFileRequest;
static const OC_Type oc_UrlOpenRequest;
static const OC_Type oc_UrlOpenResponse;
static const OC_Type oc_UrlRevealRequest;
static const OC_Type oc_UrlSchemeRequest;
static const OC_Type oc_UrlSchemeResponse;
static const OC_Field fields_UrlOpenFileRequest[] = {
    {"uri", offsetof(OHAbility_UrlOpenFileRequest, uri), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_UrlOpenFileRequest = {OC_OBJECT, sizeof(OHAbility_UrlOpenFileRequest),
                                              fields_UrlOpenFileRequest, 1, NULL};
OHAbility_UrlOpenFileRequest *
OHAbility_UrlOpenFileRequest_Clone(const OHAbility_UrlOpenFileRequest *value) {
    return oc_clone(&oc_UrlOpenFileRequest, value);
}
void OHAbility_UrlOpenFileRequest_Clear(OHAbility_UrlOpenFileRequest *value) {
    oc_clear(&oc_UrlOpenFileRequest, value);
}
void OHAbility_UrlOpenFileRequest_Destroy(OHAbility_UrlOpenFileRequest *value) {
    oc_destroy(&oc_UrlOpenFileRequest, value);
}
static const OC_Field fields_UrlOpenRequest[] = {
    {"url", offsetof(OHAbility_UrlOpenRequest, url), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_UrlOpenRequest = {OC_OBJECT, sizeof(OHAbility_UrlOpenRequest),
                                          fields_UrlOpenRequest, 1, NULL};
OHAbility_UrlOpenRequest *OHAbility_UrlOpenRequest_Clone(const OHAbility_UrlOpenRequest *value) {
    return oc_clone(&oc_UrlOpenRequest, value);
}
void OHAbility_UrlOpenRequest_Clear(OHAbility_UrlOpenRequest *value) {
    oc_clear(&oc_UrlOpenRequest, value);
}
void OHAbility_UrlOpenRequest_Destroy(OHAbility_UrlOpenRequest *value) {
    oc_destroy(&oc_UrlOpenRequest, value);
}
static const OC_Field fields_UrlOpenResponse[] = {
    {"accepted", offsetof(OHAbility_UrlOpenResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_UrlOpenResponse = {OC_OBJECT, sizeof(OHAbility_UrlOpenResponse),
                                           fields_UrlOpenResponse, 1, NULL};
OHAbility_UrlOpenResponse *OHAbility_UrlOpenResponse_Clone(const OHAbility_UrlOpenResponse *value) {
    return oc_clone(&oc_UrlOpenResponse, value);
}
void OHAbility_UrlOpenResponse_Clear(OHAbility_UrlOpenResponse *value) {
    oc_clear(&oc_UrlOpenResponse, value);
}
void OHAbility_UrlOpenResponse_Destroy(OHAbility_UrlOpenResponse *value) {
    oc_destroy(&oc_UrlOpenResponse, value);
}
static const OC_Field fields_UrlRevealRequest[] = {
    {"path", offsetof(OHAbility_UrlRevealRequest, path), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_UrlRevealRequest = {OC_OBJECT, sizeof(OHAbility_UrlRevealRequest),
                                            fields_UrlRevealRequest, 1, NULL};
OHAbility_UrlRevealRequest *
OHAbility_UrlRevealRequest_Clone(const OHAbility_UrlRevealRequest *value) {
    return oc_clone(&oc_UrlRevealRequest, value);
}
void OHAbility_UrlRevealRequest_Clear(OHAbility_UrlRevealRequest *value) {
    oc_clear(&oc_UrlRevealRequest, value);
}
void OHAbility_UrlRevealRequest_Destroy(OHAbility_UrlRevealRequest *value) {
    oc_destroy(&oc_UrlRevealRequest, value);
}
static const OC_Field fields_UrlSchemeRequest[] = {
    {"scheme", offsetof(OHAbility_UrlSchemeRequest, scheme), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_UrlSchemeRequest = {OC_OBJECT, sizeof(OHAbility_UrlSchemeRequest),
                                            fields_UrlSchemeRequest, 1, NULL};
OHAbility_UrlSchemeRequest *
OHAbility_UrlSchemeRequest_Clone(const OHAbility_UrlSchemeRequest *value) {
    return oc_clone(&oc_UrlSchemeRequest, value);
}
void OHAbility_UrlSchemeRequest_Clear(OHAbility_UrlSchemeRequest *value) {
    oc_clear(&oc_UrlSchemeRequest, value);
}
void OHAbility_UrlSchemeRequest_Destroy(OHAbility_UrlSchemeRequest *value) {
    oc_destroy(&oc_UrlSchemeRequest, value);
}
static const OC_Field fields_UrlSchemeResponse[] = {
    {"declared", offsetof(OHAbility_UrlSchemeResponse, declared), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_UrlSchemeResponse = {OC_OBJECT, sizeof(OHAbility_UrlSchemeResponse),
                                             fields_UrlSchemeResponse, 1, NULL};
OHAbility_UrlSchemeResponse *
OHAbility_UrlSchemeResponse_Clone(const OHAbility_UrlSchemeResponse *value) {
    return oc_clone(&oc_UrlSchemeResponse, value);
}
void OHAbility_UrlSchemeResponse_Clear(OHAbility_UrlSchemeResponse *value) {
    oc_clear(&oc_UrlSchemeResponse, value);
}
void OHAbility_UrlSchemeResponse_Destroy(OHAbility_UrlSchemeResponse *value) {
    oc_destroy(&oc_UrlSchemeResponse, value);
}
typedef struct {
    OHAbility_UrlOpenResponse_Completion fn;
    void *data;
} Completion_UrlOpenResponse;
static void completed_UrlOpenResponse(int status, const void *value, const char *error,
                                      void *data) {
    Completion_UrlOpenResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_UrlSchemeResponse_Completion fn;
    void *data;
} Completion_UrlSchemeResponse;
static void completed_UrlSchemeResponse(int status, const void *value, const char *error,
                                        void *data) {
    Completion_UrlSchemeResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_CheckScheme = {
    "ohos.url", "check-scheme", "ohos.url.SchemeRequest", "ohos.url.SchemeResponse"};
int OHAbility_Url_CheckScheme(const OHAbility_UrlSchemeRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_UrlSchemeResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UrlSchemeResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_CheckScheme, &oc_UrlSchemeRequest, &oc_UrlSchemeResponse, request,
                          options, completed_UrlSchemeResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Url_CheckSchemePromise(napi_env env, const OHAbility_UrlSchemeRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CheckScheme, &oc_UrlSchemeRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_OpenFile = {
    "ohos.url", "open-file", "ohos.url.OpenFileRequest", "ohos.url.OpenResponse"};
int OHAbility_Url_OpenFile(const OHAbility_UrlOpenFileRequest *request,
                           const OHAbility_CallOptions *options,
                           OHAbility_UrlOpenResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UrlOpenResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_OpenFile, &oc_UrlOpenFileRequest, &oc_UrlOpenResponse, request,
                          options, completed_UrlOpenResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Url_OpenFilePromise(napi_env env, const OHAbility_UrlOpenFileRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_OpenFile, &oc_UrlOpenFileRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_OpenUrl = {
    "ohos.url", "open-url", "ohos.url.OpenRequest", "ohos.url.OpenResponse"};
int OHAbility_Url_OpenUrl(const OHAbility_UrlOpenRequest *request,
                          const OHAbility_CallOptions *options,
                          OHAbility_UrlOpenResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UrlOpenResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_OpenUrl, &oc_UrlOpenRequest, &oc_UrlOpenResponse, request,
                          options, completed_UrlOpenResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Url_OpenUrlPromise(napi_env env, const OHAbility_UrlOpenRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_OpenUrl, &oc_UrlOpenRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_RevealInDir = {
    "ohos.url", "reveal-in-dir", "ohos.url.RevealRequest", "ohos.url.OpenResponse"};
int OHAbility_Url_RevealInDir(const OHAbility_UrlRevealRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_UrlOpenResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_UrlOpenResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_RevealInDir, &oc_UrlRevealRequest, &oc_UrlOpenResponse, request,
                          options, completed_UrlOpenResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Url_RevealInDirPromise(napi_env env, const OHAbility_UrlRevealRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_RevealInDir, &oc_UrlRevealRequest, request, options, 0);
}
static OHAbility_Url_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Url_RegisterPlugin(const OHAbility_Url_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.url", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
