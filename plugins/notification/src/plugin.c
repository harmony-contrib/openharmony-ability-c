/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_notification.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_DismissNotificationRequest;
static const OC_Type oc_NotificationAcknowledgement;
static const OC_Type oc_NotificationAction;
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
