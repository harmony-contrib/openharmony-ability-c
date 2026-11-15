/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_notification.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_DismissNotificationRequest;
static const OC_Type oc_NotificationAcknowledgement;
static const OC_Type oc_NotificationAction;
static const OC_Type oc_NotificationEmptyRequest;
static const OC_Type oc_NotificationResponse;
static const OC_Type oc_NotificationResponseRequest;
static const OC_Type oc_SetBadgeRequest;
static const OC_Type oc_ShowNotificationAvatarRequest;
static const OC_Type oc_ShowNotificationOptionsRequest;
static const OC_Type oc_ShowNotificationRequest;
static const OC_Type oc_list_VecNotificationAction = {
    OC_LIST, sizeof(OHAbility_NotificationActionList), NULL, 0, &oc_NotificationAction};
static const OC_Field fields_DismissNotificationRequest[] = {
    {"tag", offsetof(OHAbility_DismissNotificationRequest, tag), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_DismissNotificationRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_DismissNotificationRequest),
                                                      fields_DismissNotificationRequest, 1, NULL};
OHAbility_DismissNotificationRequest *
OHAbility_DismissNotificationRequest_Clone(const OHAbility_DismissNotificationRequest *value) {
    return oc_clone(&oc_DismissNotificationRequest, value);
}
void OHAbility_DismissNotificationRequest_Clear(OHAbility_DismissNotificationRequest *value) {
    oc_clear(&oc_DismissNotificationRequest, value);
}
void OHAbility_DismissNotificationRequest_Destroy(OHAbility_DismissNotificationRequest *value) {
    oc_destroy(&oc_DismissNotificationRequest, value);
}
static const OC_Field fields_NotificationAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_NotificationAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_NotificationAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_NotificationAcknowledgement), fields_NotificationAcknowledgement, 1,
    NULL};
OHAbility_NotificationAcknowledgement *
OHAbility_NotificationAcknowledgement_Clone(const OHAbility_NotificationAcknowledgement *value) {
    return oc_clone(&oc_NotificationAcknowledgement, value);
}
void OHAbility_NotificationAcknowledgement_Clear(OHAbility_NotificationAcknowledgement *value) {
    oc_clear(&oc_NotificationAcknowledgement, value);
}
void OHAbility_NotificationAcknowledgement_Destroy(OHAbility_NotificationAcknowledgement *value) {
    oc_destroy(&oc_NotificationAcknowledgement, value);
}
static const OC_Field fields_NotificationAction[] = {
    {"id", offsetof(OHAbility_NotificationAction, id), OC_REQUIRED, &oc_string},
    {"label", offsetof(OHAbility_NotificationAction, label), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NotificationAction = {OC_OBJECT, sizeof(OHAbility_NotificationAction),
                                              fields_NotificationAction, 2, NULL};
OHAbility_NotificationAction *
OHAbility_NotificationAction_Clone(const OHAbility_NotificationAction *value) {
    return oc_clone(&oc_NotificationAction, value);
}
void OHAbility_NotificationAction_Clear(OHAbility_NotificationAction *value) {
    oc_clear(&oc_NotificationAction, value);
}
void OHAbility_NotificationAction_Destroy(OHAbility_NotificationAction *value) {
    oc_destroy(&oc_NotificationAction, value);
}
static const OC_Type oc_NotificationEmptyRequest = {
    OC_OBJECT, sizeof(OHAbility_NotificationEmptyRequest), NULL, 0, NULL};
OHAbility_NotificationEmptyRequest *
OHAbility_NotificationEmptyRequest_Clone(const OHAbility_NotificationEmptyRequest *value) {
    return oc_clone(&oc_NotificationEmptyRequest, value);
}
void OHAbility_NotificationEmptyRequest_Clear(OHAbility_NotificationEmptyRequest *value) {
    oc_clear(&oc_NotificationEmptyRequest, value);
}
void OHAbility_NotificationEmptyRequest_Destroy(OHAbility_NotificationEmptyRequest *value) {
    oc_destroy(&oc_NotificationEmptyRequest, value);
}
static const OC_Field fields_NotificationResponse[] = {
    {"matched", offsetof(OHAbility_NotificationResponse, matched), OC_REQUIRED, &oc_bool},
    {"tag", offsetof(OHAbility_NotificationResponse, tag), OC_REQUIRED, &oc_string},
    {"action", offsetof(OHAbility_NotificationResponse, action), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NotificationResponse = {OC_OBJECT, sizeof(OHAbility_NotificationResponse),
                                                fields_NotificationResponse, 3, NULL};
OHAbility_NotificationResponse *
OHAbility_NotificationResponse_Clone(const OHAbility_NotificationResponse *value) {
    return oc_clone(&oc_NotificationResponse, value);
}
void OHAbility_NotificationResponse_Clear(OHAbility_NotificationResponse *value) {
    oc_clear(&oc_NotificationResponse, value);
}
void OHAbility_NotificationResponse_Destroy(OHAbility_NotificationResponse *value) {
    oc_destroy(&oc_NotificationResponse, value);
}
static const OC_Field fields_NotificationResponseRequest[] = {
    {"uri", offsetof(OHAbility_NotificationResponseRequest, uri), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NotificationResponseRequest = {
    OC_OBJECT, sizeof(OHAbility_NotificationResponseRequest), fields_NotificationResponseRequest, 1,
    NULL};
OHAbility_NotificationResponseRequest *
OHAbility_NotificationResponseRequest_Clone(const OHAbility_NotificationResponseRequest *value) {
    return oc_clone(&oc_NotificationResponseRequest, value);
}
void OHAbility_NotificationResponseRequest_Clear(OHAbility_NotificationResponseRequest *value) {
    oc_clear(&oc_NotificationResponseRequest, value);
}
void OHAbility_NotificationResponseRequest_Destroy(OHAbility_NotificationResponseRequest *value) {
    oc_destroy(&oc_NotificationResponseRequest, value);
}
static const OC_Field fields_SetBadgeRequest[] = {
    {"count", offsetof(OHAbility_SetBadgeRequest, count), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_SetBadgeRequest = {OC_OBJECT, sizeof(OHAbility_SetBadgeRequest),
                                           fields_SetBadgeRequest, 1, NULL};
OHAbility_SetBadgeRequest *OHAbility_SetBadgeRequest_Clone(const OHAbility_SetBadgeRequest *value) {
    return oc_clone(&oc_SetBadgeRequest, value);
}
void OHAbility_SetBadgeRequest_Clear(OHAbility_SetBadgeRequest *value) {
    oc_clear(&oc_SetBadgeRequest, value);
}
void OHAbility_SetBadgeRequest_Destroy(OHAbility_SetBadgeRequest *value) {
    oc_destroy(&oc_SetBadgeRequest, value);
}
static const OC_Field fields_ShowNotificationAvatarRequest[] = {
    {"options", offsetof(OHAbility_ShowNotificationAvatarRequest, options), OC_REQUIRED,
     &oc_ShowNotificationOptionsRequest},
    {"avatar", offsetof(OHAbility_ShowNotificationAvatarRequest, avatar), OC_REQUIRED, &oc_bytes},
};
static const OC_Type oc_ShowNotificationAvatarRequest = {
    OC_OBJECT, sizeof(OHAbility_ShowNotificationAvatarRequest),
    fields_ShowNotificationAvatarRequest, 2, NULL};
OHAbility_ShowNotificationAvatarRequest *OHAbility_ShowNotificationAvatarRequest_Clone(
    const OHAbility_ShowNotificationAvatarRequest *value) {
    return oc_clone(&oc_ShowNotificationAvatarRequest, value);
}
void OHAbility_ShowNotificationAvatarRequest_Clear(OHAbility_ShowNotificationAvatarRequest *value) {
    oc_clear(&oc_ShowNotificationAvatarRequest, value);
}
void OHAbility_ShowNotificationAvatarRequest_Destroy(
    OHAbility_ShowNotificationAvatarRequest *value) {
    oc_destroy(&oc_ShowNotificationAvatarRequest, value);
}
static const OC_Field fields_ShowNotificationOptionsRequest[] = {
    {"tag", offsetof(OHAbility_ShowNotificationOptionsRequest, tag), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_ShowNotificationOptionsRequest, title), OC_REQUIRED, &oc_string},
    {"body", offsetof(OHAbility_ShowNotificationOptionsRequest, body), OC_REQUIRED, &oc_string},
    {"actions", offsetof(OHAbility_ShowNotificationOptionsRequest, actions), OC_REQUIRED,
     &oc_list_VecNotificationAction},
    {"silent", offsetof(OHAbility_ShowNotificationOptionsRequest, silent), OC_REQUIRED, &oc_bool},
    {"group", offsetof(OHAbility_ShowNotificationOptionsRequest, group), OC_REQUIRED, &oc_string},
    {"image", offsetof(OHAbility_ShowNotificationOptionsRequest, image), OC_REQUIRED, &oc_bytes},
    {"senderName", offsetof(OHAbility_ShowNotificationOptionsRequest, sender_name), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_ShowNotificationOptionsRequest = {
    OC_OBJECT, sizeof(OHAbility_ShowNotificationOptionsRequest),
    fields_ShowNotificationOptionsRequest, 8, NULL};
OHAbility_ShowNotificationOptionsRequest *OHAbility_ShowNotificationOptionsRequest_Clone(
    const OHAbility_ShowNotificationOptionsRequest *value) {
    return oc_clone(&oc_ShowNotificationOptionsRequest, value);
}
void OHAbility_ShowNotificationOptionsRequest_Clear(
    OHAbility_ShowNotificationOptionsRequest *value) {
    oc_clear(&oc_ShowNotificationOptionsRequest, value);
}
void OHAbility_ShowNotificationOptionsRequest_Destroy(
    OHAbility_ShowNotificationOptionsRequest *value) {
    oc_destroy(&oc_ShowNotificationOptionsRequest, value);
}
static const OC_Field fields_ShowNotificationRequest[] = {
    {"tag", offsetof(OHAbility_ShowNotificationRequest, tag), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_ShowNotificationRequest, title), OC_REQUIRED, &oc_string},
    {"body", offsetof(OHAbility_ShowNotificationRequest, body), OC_REQUIRED, &oc_string},
    {"actions", offsetof(OHAbility_ShowNotificationRequest, actions), OC_REQUIRED,
     &oc_list_VecNotificationAction},
};
static const OC_Type oc_ShowNotificationRequest = {
    OC_OBJECT, sizeof(OHAbility_ShowNotificationRequest), fields_ShowNotificationRequest, 4, NULL};
OHAbility_ShowNotificationRequest *
OHAbility_ShowNotificationRequest_Clone(const OHAbility_ShowNotificationRequest *value) {
    return oc_clone(&oc_ShowNotificationRequest, value);
}
void OHAbility_ShowNotificationRequest_Clear(OHAbility_ShowNotificationRequest *value) {
    oc_clear(&oc_ShowNotificationRequest, value);
}
void OHAbility_ShowNotificationRequest_Destroy(OHAbility_ShowNotificationRequest *value) {
    oc_destroy(&oc_ShowNotificationRequest, value);
}
typedef struct {
    OHAbility_NotificationAcknowledgement_Completion fn;
    void *data;
} Completion_NotificationAcknowledgement;
static void completed_NotificationAcknowledgement(int status, const void *value, const char *error,
                                                  void *data) {
    Completion_NotificationAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_NotificationResponse_Completion fn;
    void *data;
} Completion_NotificationResponse;
static void completed_NotificationResponse(int status, const void *value, const char *error,
                                           void *data) {
    Completion_NotificationResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Dismiss = {"ohos.notification", "dismiss",
                                                      "ohos.notification.DismissRequest",
                                                      "ohos.notification.Acknowledgement"};
int OHAbility_Notification_Dismiss(const OHAbility_DismissNotificationRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_NotificationAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Dismiss, &oc_DismissNotificationRequest, &oc_NotificationAcknowledgement,
                 request, options, completed_NotificationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Notification_DismissPromise(napi_env env,
                                      const OHAbility_DismissNotificationRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Dismiss, &oc_DismissNotificationRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_DismissAll = {"ohos.notification", "dismiss-all",
                                                         "ohos.notification.EmptyRequest",
                                                         "ohos.notification.Acknowledgement"};
int OHAbility_Notification_DismissAll(const OHAbility_NotificationEmptyRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_NotificationAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_DismissAll, &oc_NotificationEmptyRequest, &oc_NotificationAcknowledgement,
                 request, options, completed_NotificationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Notification_DismissAllPromise(napi_env env,
                                         const OHAbility_NotificationEmptyRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_DismissAll, &oc_NotificationEmptyRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ParseResponse = {"ohos.notification", "parse-response",
                                                            "ohos.notification.ResponseRequest",
                                                            "ohos.notification.Response"};
int OHAbility_Notification_ParseResponse(const OHAbility_NotificationResponseRequest *request,
                                         const OHAbility_CallOptions *options,
                                         OHAbility_NotificationResponse_Completion completion,
                                         void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_ParseResponse, &oc_NotificationResponseRequest, &oc_NotificationResponse,
                 request, options, completed_NotificationResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Notification_ParseResponsePromise(napi_env env,
                                            const OHAbility_NotificationResponseRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ParseResponse, &oc_NotificationResponseRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetBadge = {"ohos.notification", "set-badge",
                                                       "ohos.notification.SetBadgeRequest",
                                                       "ohos.notification.Acknowledgement"};
int OHAbility_Notification_SetBadge(const OHAbility_SetBadgeRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_NotificationAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetBadge, &oc_SetBadgeRequest, &oc_NotificationAcknowledgement,
                          request, options, completed_NotificationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Notification_SetBadgePromise(napi_env env,
                                                  const OHAbility_SetBadgeRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBadge, &oc_SetBadgeRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_Show = {"ohos.notification", "show",
                                                   "ohos.notification.ShowRequest",
                                                   "ohos.notification.Acknowledgement"};
int OHAbility_Notification_Show(const OHAbility_ShowNotificationRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_NotificationAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_Show, &oc_ShowNotificationRequest, &oc_NotificationAcknowledgement,
                 request, options, completed_NotificationAcknowledgement, ctx, 120000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Notification_ShowPromise(napi_env env,
                                              const OHAbility_ShowNotificationRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Show, &oc_ShowNotificationRequest, request, options, 120000);
}
static const OHAbility_BridgeMethod method_ShowSocial = {"ohos.notification", "show-social",
                                                         "ohos.notification.ShowAvatarRequest",
                                                         "ohos.notification.Acknowledgement"};
int OHAbility_Notification_ShowSocial(const OHAbility_ShowNotificationAvatarRequest *request,
                                      const OHAbility_CallOptions *options,
                                      OHAbility_NotificationAcknowledgement_Completion completion,
                                      void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ShowSocial, &oc_ShowNotificationAvatarRequest,
                          &oc_NotificationAcknowledgement, request, options,
                          completed_NotificationAcknowledgement, ctx, 120000);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Notification_ShowSocialPromise(napi_env env,
                                         const OHAbility_ShowNotificationAvatarRequest *request,
                                         const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ShowSocial, &oc_ShowNotificationAvatarRequest, request, options,
                      120000);
}
static const OHAbility_BridgeMethod method_ShowWithAvatar = {
    "ohos.notification", "show-with-avatar", "ohos.notification.ShowAvatarRequest",
    "ohos.notification.Acknowledgement"};
int OHAbility_Notification_ShowWithAvatar(
    const OHAbility_ShowNotificationAvatarRequest *request, const OHAbility_CallOptions *options,
    OHAbility_NotificationAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ShowWithAvatar, &oc_ShowNotificationAvatarRequest,
                          &oc_NotificationAcknowledgement, request, options,
                          completed_NotificationAcknowledgement, ctx, 120000);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Notification_ShowWithAvatarPromise(napi_env env,
                                             const OHAbility_ShowNotificationAvatarRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ShowWithAvatar, &oc_ShowNotificationAvatarRequest, request,
                      options, 120000);
}
static const OHAbility_BridgeMethod method_ShowWithOptions = {
    "ohos.notification", "show-with-options", "ohos.notification.ShowOptionsRequest",
    "ohos.notification.Acknowledgement"};
int OHAbility_Notification_ShowWithOptions(
    const OHAbility_ShowNotificationOptionsRequest *request, const OHAbility_CallOptions *options,
    OHAbility_NotificationAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NotificationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ShowWithOptions, &oc_ShowNotificationOptionsRequest,
                          &oc_NotificationAcknowledgement, request, options,
                          completed_NotificationAcknowledgement, ctx, 120000);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Notification_ShowWithOptionsPromise(
    napi_env env, const OHAbility_ShowNotificationOptionsRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ShowWithOptions, &oc_ShowNotificationOptionsRequest, request,
                      options, 120000);
}
static OHAbility_Notification_Handlers handlers;
static void *handler_data;
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Notification_RegisterPlugin(const OHAbility_Notification_Handlers *callbacks,
                                          void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = NULL,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.notification", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
