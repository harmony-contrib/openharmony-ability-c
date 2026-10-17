/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_account.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AccountLoginRequest;
static const OC_Type oc_AccountLoginResponse;
static const OC_Type oc_AccountLogoutRequest;
static const OC_Type oc_AccountLogoutResponse;
static const OC_Type oc_AccountLoginRequest = {OC_OBJECT, sizeof(OHAbility_AccountLoginRequest),
                                               NULL, 0, NULL};
OHAbility_AccountLoginRequest *
OHAbility_AccountLoginRequest_Clone(const OHAbility_AccountLoginRequest *value) {
    return oc_clone(&oc_AccountLoginRequest, value);
}
void OHAbility_AccountLoginRequest_Clear(OHAbility_AccountLoginRequest *value) {
    oc_clear(&oc_AccountLoginRequest, value);
}
void OHAbility_AccountLoginRequest_Destroy(OHAbility_AccountLoginRequest *value) {
    oc_destroy(&oc_AccountLoginRequest, value);
}
static const OC_Field fields_AccountLoginResponse[] = {
    {"uid", offsetof(OHAbility_AccountLoginResponse, uid), OC_REQUIRED, &oc_string},
    {"openId", offsetof(OHAbility_AccountLoginResponse, open_id), OC_REQUIRED, &oc_string},
    {"unionId", offsetof(OHAbility_AccountLoginResponse, union_id), OC_REQUIRED, &oc_string},
    {"displayName", offsetof(OHAbility_AccountLoginResponse, display_name), OC_REQUIRED,
     &oc_string},
    {"avatarUri", offsetof(OHAbility_AccountLoginResponse, avatar_uri), OC_REQUIRED, &oc_string},
    {"authorizationCode", offsetof(OHAbility_AccountLoginResponse, authorization_code), OC_REQUIRED,
     &oc_string},
    {"accessToken", offsetof(OHAbility_AccountLoginResponse, access_token),
     offsetof(OHAbility_AccountLoginResponse, has_access_token), &oc_string},
};
static const OC_Type oc_AccountLoginResponse = {OC_OBJECT, sizeof(OHAbility_AccountLoginResponse),
                                                fields_AccountLoginResponse, 7, NULL};
OHAbility_AccountLoginResponse *
OHAbility_AccountLoginResponse_Clone(const OHAbility_AccountLoginResponse *value) {
    return oc_clone(&oc_AccountLoginResponse, value);
}
void OHAbility_AccountLoginResponse_Clear(OHAbility_AccountLoginResponse *value) {
    oc_clear(&oc_AccountLoginResponse, value);
}
void OHAbility_AccountLoginResponse_Destroy(OHAbility_AccountLoginResponse *value) {
    oc_destroy(&oc_AccountLoginResponse, value);
}
static const OC_Type oc_AccountLogoutRequest = {OC_OBJECT, sizeof(OHAbility_AccountLogoutRequest),
                                                NULL, 0, NULL};
OHAbility_AccountLogoutRequest *
OHAbility_AccountLogoutRequest_Clone(const OHAbility_AccountLogoutRequest *value) {
    return oc_clone(&oc_AccountLogoutRequest, value);
}
void OHAbility_AccountLogoutRequest_Clear(OHAbility_AccountLogoutRequest *value) {
    oc_clear(&oc_AccountLogoutRequest, value);
}
void OHAbility_AccountLogoutRequest_Destroy(OHAbility_AccountLogoutRequest *value) {
    oc_destroy(&oc_AccountLogoutRequest, value);
}
static const OC_Field fields_AccountLogoutResponse[] = {
    {"accepted", offsetof(OHAbility_AccountLogoutResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_AccountLogoutResponse = {OC_OBJECT, sizeof(OHAbility_AccountLogoutResponse),
                                                 fields_AccountLogoutResponse, 1, NULL};
OHAbility_AccountLogoutResponse *
OHAbility_AccountLogoutResponse_Clone(const OHAbility_AccountLogoutResponse *value) {
    return oc_clone(&oc_AccountLogoutResponse, value);
}
void OHAbility_AccountLogoutResponse_Clear(OHAbility_AccountLogoutResponse *value) {
    oc_clear(&oc_AccountLogoutResponse, value);
}
void OHAbility_AccountLogoutResponse_Destroy(OHAbility_AccountLogoutResponse *value) {
    oc_destroy(&oc_AccountLogoutResponse, value);
}
typedef struct {
    OHAbility_AccountLoginResponse_Completion fn;
    void *data;
} Completion_AccountLoginResponse;
static void completed_AccountLoginResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_AccountLoginResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_AccountLogoutResponse_Completion fn;
    void *data;
} Completion_AccountLogoutResponse;
static void completed_AccountLogoutResponse(int status, const void *value, const char *error,
                                            void *data) {
    Completion_AccountLogoutResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Login = {
    "ohos.account", "login", "ohos.account.LoginRequest", "ohos.account.LoginResponse"};
int OHAbility_Account_Login(const OHAbility_AccountLoginRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_AccountLoginResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccountLoginResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Login, &oc_AccountLoginRequest, &oc_AccountLoginResponse, request,
                          options, completed_AccountLoginResponse, ctx, 300000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Account_LoginPromise(napi_env env,
                                          const OHAbility_AccountLoginRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Login, &oc_AccountLoginRequest, request, options, 300000);
}
static const OHAbility_BridgeMethod method_Logout = {
    "ohos.account", "logout", "ohos.account.LogoutRequest", "ohos.account.LogoutResponse"};
int OHAbility_Account_Logout(const OHAbility_AccountLogoutRequest *request,
                             const OHAbility_CallOptions *options,
                             OHAbility_AccountLogoutResponse_Completion completion,
                             void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccountLogoutResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Logout, &oc_AccountLogoutRequest, &oc_AccountLogoutResponse,
                          request, options, completed_AccountLogoutResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Account_LogoutPromise(napi_env env,
                                           const OHAbility_AccountLogoutRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Logout, &oc_AccountLogoutRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SilentLogin = {
    "ohos.account", "silentLogin", "ohos.account.LoginRequest", "ohos.account.LoginResponse"};
int OHAbility_Account_SilentLogin(const OHAbility_AccountLoginRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_AccountLoginResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_AccountLoginResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SilentLogin, &oc_AccountLoginRequest, &oc_AccountLoginResponse,
                          request, options, completed_AccountLoginResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Account_SilentLoginPromise(napi_env env,
                                                const OHAbility_AccountLoginRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SilentLogin, &oc_AccountLoginRequest, request, options, 0);
}
static OHAbility_Account_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Account_RegisterPlugin(const OHAbility_Account_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.account", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
