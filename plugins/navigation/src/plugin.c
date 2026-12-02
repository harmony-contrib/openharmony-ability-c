/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_navigation.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_NavigationTabItem;
static const OC_Type oc_NavigationSetTabsRequest;
static const OC_Type oc_NavigationSelectTabRequest;
static const OC_Type oc_NavigationSetTabBadgeRequest;
static const OC_Type oc_NavigationSetTabTitleRequest;
static const OC_Type oc_NavigationCloseTabsRequest;
static const OC_Type oc_NavigationBarItem;
static const OC_Type oc_NavigationSetBarItemsRequest;
static const OC_Type oc_NavigationStackScreen;
static const OC_Type oc_NavigationSetStackRequest;
static const OC_Type oc_NavigationPushWindowRequest;
static const OC_Type oc_NavigationPopWindowRequest;
static const OC_Type oc_NavigationAcknowledgement;
static const OC_Type oc_NavigationTabSelectedEvent;
static const OC_Type oc_NavigationWindowPoppedEvent;
static const OC_Type oc_NavigationStackPoppedEvent;
static const OC_Type oc_NavigationBarItemClickedEvent;
static const OC_Type oc_NavigationEventAcknowledgement;
static const OC_Type oc_list_VecNavigationTabItem = {
    OC_LIST, sizeof(OHAbility_NavigationTabItemList), NULL, 0, &oc_NavigationTabItem};
static const OC_Type oc_list_VecNavigationBarItem = {
    OC_LIST, sizeof(OHAbility_NavigationBarItemList), NULL, 0, &oc_NavigationBarItem};
static const OC_Type oc_list_VecNavigationStackScreen = {
    OC_LIST, sizeof(OHAbility_NavigationStackScreenList), NULL, 0, &oc_NavigationStackScreen};
static const OC_Field fields_NavigationTabItem[] = {
    {"title", offsetof(OHAbility_NavigationTabItem, title), OC_REQUIRED, &oc_string},
    {"symbol", offsetof(OHAbility_NavigationTabItem, symbol),
     offsetof(OHAbility_NavigationTabItem, has_symbol), &oc_string},
    {"iconPng", offsetof(OHAbility_NavigationTabItem, icon_png),
     offsetof(OHAbility_NavigationTabItem, has_icon_png), &oc_bytes},
    {"badge", offsetof(OHAbility_NavigationTabItem, badge),
     offsetof(OHAbility_NavigationTabItem, has_badge), &oc_string},
    {"windowId", offsetof(OHAbility_NavigationTabItem, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_NavigationTabItem = {OC_OBJECT, sizeof(OHAbility_NavigationTabItem),
                                             fields_NavigationTabItem, 5, NULL};
OHAbility_NavigationTabItem *
OHAbility_NavigationTabItem_Clone(const OHAbility_NavigationTabItem *value) {
    return oc_clone(&oc_NavigationTabItem, value);
}
void OHAbility_NavigationTabItem_Clear(OHAbility_NavigationTabItem *value) {
    oc_clear(&oc_NavigationTabItem, value);
}
void OHAbility_NavigationTabItem_Destroy(OHAbility_NavigationTabItem *value) {
    oc_destroy(&oc_NavigationTabItem, value);
}
static const OC_Field fields_NavigationSetTabsRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSetTabsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"tabs", offsetof(OHAbility_NavigationSetTabsRequest, tabs), OC_REQUIRED,
     &oc_list_VecNavigationTabItem},
    {"selected", offsetof(OHAbility_NavigationSetTabsRequest, selected), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_NavigationSetTabsRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_NavigationSetTabsRequest),
                                                    fields_NavigationSetTabsRequest, 3, NULL};
OHAbility_NavigationSetTabsRequest *
OHAbility_NavigationSetTabsRequest_Clone(const OHAbility_NavigationSetTabsRequest *value) {
    return oc_clone(&oc_NavigationSetTabsRequest, value);
}
void OHAbility_NavigationSetTabsRequest_Clear(OHAbility_NavigationSetTabsRequest *value) {
    oc_clear(&oc_NavigationSetTabsRequest, value);
}
void OHAbility_NavigationSetTabsRequest_Destroy(OHAbility_NavigationSetTabsRequest *value) {
    oc_destroy(&oc_NavigationSetTabsRequest, value);
}
static const OC_Field fields_NavigationSelectTabRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSelectTabRequest, window_id), OC_REQUIRED, &oc_i64},
    {"index", offsetof(OHAbility_NavigationSelectTabRequest, index), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_NavigationSelectTabRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_NavigationSelectTabRequest),
                                                      fields_NavigationSelectTabRequest, 2, NULL};
OHAbility_NavigationSelectTabRequest *
OHAbility_NavigationSelectTabRequest_Clone(const OHAbility_NavigationSelectTabRequest *value) {
    return oc_clone(&oc_NavigationSelectTabRequest, value);
}
void OHAbility_NavigationSelectTabRequest_Clear(OHAbility_NavigationSelectTabRequest *value) {
    oc_clear(&oc_NavigationSelectTabRequest, value);
}
void OHAbility_NavigationSelectTabRequest_Destroy(OHAbility_NavigationSelectTabRequest *value) {
    oc_destroy(&oc_NavigationSelectTabRequest, value);
}
static const OC_Field fields_NavigationSetTabBadgeRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSetTabBadgeRequest, window_id), OC_REQUIRED, &oc_i64},
    {"index", offsetof(OHAbility_NavigationSetTabBadgeRequest, index), OC_REQUIRED, &oc_i32},
    {"badge", offsetof(OHAbility_NavigationSetTabBadgeRequest, badge), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NavigationSetTabBadgeRequest = {
    OC_OBJECT, sizeof(OHAbility_NavigationSetTabBadgeRequest), fields_NavigationSetTabBadgeRequest,
    3, NULL};
OHAbility_NavigationSetTabBadgeRequest *
OHAbility_NavigationSetTabBadgeRequest_Clone(const OHAbility_NavigationSetTabBadgeRequest *value) {
    return oc_clone(&oc_NavigationSetTabBadgeRequest, value);
}
void OHAbility_NavigationSetTabBadgeRequest_Clear(OHAbility_NavigationSetTabBadgeRequest *value) {
    oc_clear(&oc_NavigationSetTabBadgeRequest, value);
}
void OHAbility_NavigationSetTabBadgeRequest_Destroy(OHAbility_NavigationSetTabBadgeRequest *value) {
    oc_destroy(&oc_NavigationSetTabBadgeRequest, value);
}
static const OC_Field fields_NavigationSetTabTitleRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSetTabTitleRequest, window_id), OC_REQUIRED, &oc_i64},
    {"index", offsetof(OHAbility_NavigationSetTabTitleRequest, index), OC_REQUIRED, &oc_i32},
    {"title", offsetof(OHAbility_NavigationSetTabTitleRequest, title), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NavigationSetTabTitleRequest = {
    OC_OBJECT, sizeof(OHAbility_NavigationSetTabTitleRequest), fields_NavigationSetTabTitleRequest,
    3, NULL};
OHAbility_NavigationSetTabTitleRequest *
OHAbility_NavigationSetTabTitleRequest_Clone(const OHAbility_NavigationSetTabTitleRequest *value) {
    return oc_clone(&oc_NavigationSetTabTitleRequest, value);
}
void OHAbility_NavigationSetTabTitleRequest_Clear(OHAbility_NavigationSetTabTitleRequest *value) {
    oc_clear(&oc_NavigationSetTabTitleRequest, value);
}
void OHAbility_NavigationSetTabTitleRequest_Destroy(OHAbility_NavigationSetTabTitleRequest *value) {
    oc_destroy(&oc_NavigationSetTabTitleRequest, value);
}
static const OC_Field fields_NavigationCloseTabsRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationCloseTabsRequest, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_NavigationCloseTabsRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_NavigationCloseTabsRequest),
                                                      fields_NavigationCloseTabsRequest, 1, NULL};
OHAbility_NavigationCloseTabsRequest *
OHAbility_NavigationCloseTabsRequest_Clone(const OHAbility_NavigationCloseTabsRequest *value) {
    return oc_clone(&oc_NavigationCloseTabsRequest, value);
}
void OHAbility_NavigationCloseTabsRequest_Clear(OHAbility_NavigationCloseTabsRequest *value) {
    oc_clear(&oc_NavigationCloseTabsRequest, value);
}
void OHAbility_NavigationCloseTabsRequest_Destroy(OHAbility_NavigationCloseTabsRequest *value) {
    oc_destroy(&oc_NavigationCloseTabsRequest, value);
}
static const OC_Field fields_NavigationBarItem[] = {
    {"id", offsetof(OHAbility_NavigationBarItem, id), OC_REQUIRED, &oc_i32},
    {"title", offsetof(OHAbility_NavigationBarItem, title), OC_REQUIRED, &oc_string},
    {"symbol", offsetof(OHAbility_NavigationBarItem, symbol),
     offsetof(OHAbility_NavigationBarItem, has_symbol), &oc_string},
    {"iconPng", offsetof(OHAbility_NavigationBarItem, icon_png),
     offsetof(OHAbility_NavigationBarItem, has_icon_png), &oc_bytes},
};
static const OC_Type oc_NavigationBarItem = {OC_OBJECT, sizeof(OHAbility_NavigationBarItem),
                                             fields_NavigationBarItem, 4, NULL};
OHAbility_NavigationBarItem *
OHAbility_NavigationBarItem_Clone(const OHAbility_NavigationBarItem *value) {
    return oc_clone(&oc_NavigationBarItem, value);
}
void OHAbility_NavigationBarItem_Clear(OHAbility_NavigationBarItem *value) {
    oc_clear(&oc_NavigationBarItem, value);
}
void OHAbility_NavigationBarItem_Destroy(OHAbility_NavigationBarItem *value) {
    oc_destroy(&oc_NavigationBarItem, value);
}
static const OC_Field fields_NavigationSetBarItemsRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSetBarItemsRequest, window_id), OC_REQUIRED, &oc_i64},
    {"items", offsetof(OHAbility_NavigationSetBarItemsRequest, items), OC_REQUIRED,
     &oc_list_VecNavigationBarItem},
};
static const OC_Type oc_NavigationSetBarItemsRequest = {
    OC_OBJECT, sizeof(OHAbility_NavigationSetBarItemsRequest), fields_NavigationSetBarItemsRequest,
    2, NULL};
OHAbility_NavigationSetBarItemsRequest *
OHAbility_NavigationSetBarItemsRequest_Clone(const OHAbility_NavigationSetBarItemsRequest *value) {
    return oc_clone(&oc_NavigationSetBarItemsRequest, value);
}
void OHAbility_NavigationSetBarItemsRequest_Clear(OHAbility_NavigationSetBarItemsRequest *value) {
    oc_clear(&oc_NavigationSetBarItemsRequest, value);
}
void OHAbility_NavigationSetBarItemsRequest_Destroy(OHAbility_NavigationSetBarItemsRequest *value) {
    oc_destroy(&oc_NavigationSetBarItemsRequest, value);
}
static const OC_Field fields_NavigationStackScreen[] = {
    {"key", offsetof(OHAbility_NavigationStackScreen, key), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_NavigationStackScreen, title), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_NavigationStackScreen = {OC_OBJECT, sizeof(OHAbility_NavigationStackScreen),
                                                 fields_NavigationStackScreen, 2, NULL};
OHAbility_NavigationStackScreen *
OHAbility_NavigationStackScreen_Clone(const OHAbility_NavigationStackScreen *value) {
    return oc_clone(&oc_NavigationStackScreen, value);
}
void OHAbility_NavigationStackScreen_Clear(OHAbility_NavigationStackScreen *value) {
    oc_clear(&oc_NavigationStackScreen, value);
}
void OHAbility_NavigationStackScreen_Destroy(OHAbility_NavigationStackScreen *value) {
    oc_destroy(&oc_NavigationStackScreen, value);
}
static const OC_Field fields_NavigationSetStackRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationSetStackRequest, window_id), OC_REQUIRED, &oc_i64},
    {"screens", offsetof(OHAbility_NavigationSetStackRequest, screens), OC_REQUIRED,
     &oc_list_VecNavigationStackScreen},
    {"showRootBar", offsetof(OHAbility_NavigationSetStackRequest, show_root_bar), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_NavigationSetStackRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_NavigationSetStackRequest),
                                                     fields_NavigationSetStackRequest, 3, NULL};
OHAbility_NavigationSetStackRequest *
OHAbility_NavigationSetStackRequest_Clone(const OHAbility_NavigationSetStackRequest *value) {
    return oc_clone(&oc_NavigationSetStackRequest, value);
}
void OHAbility_NavigationSetStackRequest_Clear(OHAbility_NavigationSetStackRequest *value) {
    oc_clear(&oc_NavigationSetStackRequest, value);
}
void OHAbility_NavigationSetStackRequest_Destroy(OHAbility_NavigationSetStackRequest *value) {
    oc_destroy(&oc_NavigationSetStackRequest, value);
}
static const OC_Field fields_NavigationPushWindowRequest[] = {
    {"parentWindowId", offsetof(OHAbility_NavigationPushWindowRequest, parent_window_id),
     OC_REQUIRED, &oc_i64},
    {"childWindowId", offsetof(OHAbility_NavigationPushWindowRequest, child_window_id), OC_REQUIRED,
     &oc_i64},
    {"title", offsetof(OHAbility_NavigationPushWindowRequest, title), OC_REQUIRED, &oc_string},
    {"animated", offsetof(OHAbility_NavigationPushWindowRequest, animated), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_NavigationPushWindowRequest = {
    OC_OBJECT, sizeof(OHAbility_NavigationPushWindowRequest), fields_NavigationPushWindowRequest, 4,
    NULL};
OHAbility_NavigationPushWindowRequest *
OHAbility_NavigationPushWindowRequest_Clone(const OHAbility_NavigationPushWindowRequest *value) {
    return oc_clone(&oc_NavigationPushWindowRequest, value);
}
void OHAbility_NavigationPushWindowRequest_Clear(OHAbility_NavigationPushWindowRequest *value) {
    oc_clear(&oc_NavigationPushWindowRequest, value);
}
void OHAbility_NavigationPushWindowRequest_Destroy(OHAbility_NavigationPushWindowRequest *value) {
    oc_destroy(&oc_NavigationPushWindowRequest, value);
}
static const OC_Field fields_NavigationPopWindowRequest[] = {
    {"windowId", offsetof(OHAbility_NavigationPopWindowRequest, window_id), OC_REQUIRED, &oc_i64},
    {"animated", offsetof(OHAbility_NavigationPopWindowRequest, animated), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_NavigationPopWindowRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_NavigationPopWindowRequest),
                                                      fields_NavigationPopWindowRequest, 2, NULL};
OHAbility_NavigationPopWindowRequest *
OHAbility_NavigationPopWindowRequest_Clone(const OHAbility_NavigationPopWindowRequest *value) {
    return oc_clone(&oc_NavigationPopWindowRequest, value);
}
void OHAbility_NavigationPopWindowRequest_Clear(OHAbility_NavigationPopWindowRequest *value) {
    oc_clear(&oc_NavigationPopWindowRequest, value);
}
void OHAbility_NavigationPopWindowRequest_Destroy(OHAbility_NavigationPopWindowRequest *value) {
    oc_destroy(&oc_NavigationPopWindowRequest, value);
}
static const OC_Field fields_NavigationAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_NavigationAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_NavigationAcknowledgement = {OC_OBJECT,
                                                     sizeof(OHAbility_NavigationAcknowledgement),
                                                     fields_NavigationAcknowledgement, 1, NULL};
OHAbility_NavigationAcknowledgement *
OHAbility_NavigationAcknowledgement_Clone(const OHAbility_NavigationAcknowledgement *value) {
    return oc_clone(&oc_NavigationAcknowledgement, value);
}
void OHAbility_NavigationAcknowledgement_Clear(OHAbility_NavigationAcknowledgement *value) {
    oc_clear(&oc_NavigationAcknowledgement, value);
}
void OHAbility_NavigationAcknowledgement_Destroy(OHAbility_NavigationAcknowledgement *value) {
    oc_destroy(&oc_NavigationAcknowledgement, value);
}
static const OC_Field fields_NavigationTabSelectedEvent[] = {
    {"windowId", offsetof(OHAbility_NavigationTabSelectedEvent, window_id), OC_REQUIRED, &oc_i64},
    {"index", offsetof(OHAbility_NavigationTabSelectedEvent, index), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_NavigationTabSelectedEvent = {OC_OBJECT,
                                                      sizeof(OHAbility_NavigationTabSelectedEvent),
                                                      fields_NavigationTabSelectedEvent, 2, NULL};
OHAbility_NavigationTabSelectedEvent *
OHAbility_NavigationTabSelectedEvent_Clone(const OHAbility_NavigationTabSelectedEvent *value) {
    return oc_clone(&oc_NavigationTabSelectedEvent, value);
}
void OHAbility_NavigationTabSelectedEvent_Clear(OHAbility_NavigationTabSelectedEvent *value) {
    oc_clear(&oc_NavigationTabSelectedEvent, value);
}
void OHAbility_NavigationTabSelectedEvent_Destroy(OHAbility_NavigationTabSelectedEvent *value) {
    oc_destroy(&oc_NavigationTabSelectedEvent, value);
}
static const OC_Field fields_NavigationWindowPoppedEvent[] = {
    {"windowId", offsetof(OHAbility_NavigationWindowPoppedEvent, window_id), OC_REQUIRED, &oc_i64},
};
static const OC_Type oc_NavigationWindowPoppedEvent = {
    OC_OBJECT, sizeof(OHAbility_NavigationWindowPoppedEvent), fields_NavigationWindowPoppedEvent, 1,
    NULL};
OHAbility_NavigationWindowPoppedEvent *
OHAbility_NavigationWindowPoppedEvent_Clone(const OHAbility_NavigationWindowPoppedEvent *value) {
    return oc_clone(&oc_NavigationWindowPoppedEvent, value);
}
void OHAbility_NavigationWindowPoppedEvent_Clear(OHAbility_NavigationWindowPoppedEvent *value) {
    oc_clear(&oc_NavigationWindowPoppedEvent, value);
}
void OHAbility_NavigationWindowPoppedEvent_Destroy(OHAbility_NavigationWindowPoppedEvent *value) {
    oc_destroy(&oc_NavigationWindowPoppedEvent, value);
}
static const OC_Field fields_NavigationStackPoppedEvent[] = {
    {"windowId", offsetof(OHAbility_NavigationStackPoppedEvent, window_id), OC_REQUIRED, &oc_i64},
    {"toDepth", offsetof(OHAbility_NavigationStackPoppedEvent, to_depth), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_NavigationStackPoppedEvent = {OC_OBJECT,
                                                      sizeof(OHAbility_NavigationStackPoppedEvent),
                                                      fields_NavigationStackPoppedEvent, 2, NULL};
OHAbility_NavigationStackPoppedEvent *
OHAbility_NavigationStackPoppedEvent_Clone(const OHAbility_NavigationStackPoppedEvent *value) {
    return oc_clone(&oc_NavigationStackPoppedEvent, value);
}
void OHAbility_NavigationStackPoppedEvent_Clear(OHAbility_NavigationStackPoppedEvent *value) {
    oc_clear(&oc_NavigationStackPoppedEvent, value);
}
void OHAbility_NavigationStackPoppedEvent_Destroy(OHAbility_NavigationStackPoppedEvent *value) {
    oc_destroy(&oc_NavigationStackPoppedEvent, value);
}
static const OC_Field fields_NavigationBarItemClickedEvent[] = {
    {"windowId", offsetof(OHAbility_NavigationBarItemClickedEvent, window_id), OC_REQUIRED,
     &oc_i64},
    {"itemId", offsetof(OHAbility_NavigationBarItemClickedEvent, item_id), OC_REQUIRED, &oc_i32},
};
static const OC_Type oc_NavigationBarItemClickedEvent = {
    OC_OBJECT, sizeof(OHAbility_NavigationBarItemClickedEvent),
    fields_NavigationBarItemClickedEvent, 2, NULL};
OHAbility_NavigationBarItemClickedEvent *OHAbility_NavigationBarItemClickedEvent_Clone(
    const OHAbility_NavigationBarItemClickedEvent *value) {
    return oc_clone(&oc_NavigationBarItemClickedEvent, value);
}
void OHAbility_NavigationBarItemClickedEvent_Clear(OHAbility_NavigationBarItemClickedEvent *value) {
    oc_clear(&oc_NavigationBarItemClickedEvent, value);
}
void OHAbility_NavigationBarItemClickedEvent_Destroy(
    OHAbility_NavigationBarItemClickedEvent *value) {
    oc_destroy(&oc_NavigationBarItemClickedEvent, value);
}
static const OC_Field fields_NavigationEventAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_NavigationEventAcknowledgement, accepted), OC_REQUIRED,
     &oc_bool},
};
static const OC_Type oc_NavigationEventAcknowledgement = {
    OC_OBJECT, sizeof(OHAbility_NavigationEventAcknowledgement),
    fields_NavigationEventAcknowledgement, 1, NULL};
OHAbility_NavigationEventAcknowledgement *OHAbility_NavigationEventAcknowledgement_Clone(
    const OHAbility_NavigationEventAcknowledgement *value) {
    return oc_clone(&oc_NavigationEventAcknowledgement, value);
}
void OHAbility_NavigationEventAcknowledgement_Clear(
    OHAbility_NavigationEventAcknowledgement *value) {
    oc_clear(&oc_NavigationEventAcknowledgement, value);
}
void OHAbility_NavigationEventAcknowledgement_Destroy(
    OHAbility_NavigationEventAcknowledgement *value) {
    oc_destroy(&oc_NavigationEventAcknowledgement, value);
}
typedef struct {
    OHAbility_NavigationAcknowledgement_Completion fn;
    void *data;
} Completion_NavigationAcknowledgement;
static void completed_NavigationAcknowledgement(int status, const void *value, const char *error,
                                                void *data) {
    Completion_NavigationAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_CloseTabs = {"ohos.navigation", "close-tabs",
                                                        "ohos.navigation.CloseTabsRequest",
                                                        "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_CloseTabs(const OHAbility_NavigationCloseTabsRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_NavigationAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_CloseTabs, &oc_NavigationCloseTabsRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_CloseTabsPromise(napi_env env,
                                      const OHAbility_NavigationCloseTabsRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_CloseTabs, &oc_NavigationCloseTabsRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_PopWindow = {"ohos.navigation", "pop-window",
                                                        "ohos.navigation.PopWindowRequest",
                                                        "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_PopWindow(const OHAbility_NavigationPopWindowRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_NavigationAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_PopWindow, &oc_NavigationPopWindowRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_PopWindowPromise(napi_env env,
                                      const OHAbility_NavigationPopWindowRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PopWindow, &oc_NavigationPopWindowRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_PushWindow = {"ohos.navigation", "push-window",
                                                         "ohos.navigation.PushWindowRequest",
                                                         "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_PushWindow(const OHAbility_NavigationPushWindowRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_NavigationAcknowledgement_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_PushWindow, &oc_NavigationPushWindowRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_PushWindowPromise(napi_env env,
                                       const OHAbility_NavigationPushWindowRequest *request,
                                       const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PushWindow, &oc_NavigationPushWindowRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SelectTab = {"ohos.navigation", "select-tab",
                                                        "ohos.navigation.SelectTabRequest",
                                                        "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SelectTab(const OHAbility_NavigationSelectTabRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_NavigationAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SelectTab, &oc_NavigationSelectTabRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_SelectTabPromise(napi_env env,
                                      const OHAbility_NavigationSelectTabRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SelectTab, &oc_NavigationSelectTabRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetBarItems = {"ohos.navigation", "set-bar-items",
                                                          "ohos.navigation.SetBarItemsRequest",
                                                          "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SetBarItems(const OHAbility_NavigationSetBarItemsRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_NavigationAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetBarItems, &oc_NavigationSetBarItemsRequest,
                          &oc_NavigationAcknowledgement, request, options,
                          completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_SetBarItemsPromise(napi_env env,
                                        const OHAbility_NavigationSetBarItemsRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetBarItems, &oc_NavigationSetBarItemsRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetStack = {"ohos.navigation", "set-stack",
                                                       "ohos.navigation.SetStackRequest",
                                                       "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SetStack(const OHAbility_NavigationSetStackRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_NavigationAcknowledgement_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetStack, &oc_NavigationSetStackRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Navigation_SetStackPromise(napi_env env,
                                                const OHAbility_NavigationSetStackRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetStack, &oc_NavigationSetStackRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetTabBadge = {"ohos.navigation", "set-tab-badge",
                                                          "ohos.navigation.SetTabBadgeRequest",
                                                          "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SetTabBadge(const OHAbility_NavigationSetTabBadgeRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_NavigationAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetTabBadge, &oc_NavigationSetTabBadgeRequest,
                          &oc_NavigationAcknowledgement, request, options,
                          completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_SetTabBadgePromise(napi_env env,
                                        const OHAbility_NavigationSetTabBadgeRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTabBadge, &oc_NavigationSetTabBadgeRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetTabTitle = {"ohos.navigation", "set-tab-title",
                                                          "ohos.navigation.SetTabTitleRequest",
                                                          "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SetTabTitle(const OHAbility_NavigationSetTabTitleRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_NavigationAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetTabTitle, &oc_NavigationSetTabTitleRequest,
                          &oc_NavigationAcknowledgement, request, options,
                          completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Navigation_SetTabTitlePromise(napi_env env,
                                        const OHAbility_NavigationSetTabTitleRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTabTitle, &oc_NavigationSetTabTitleRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_SetTabs = {"ohos.navigation", "set-tabs",
                                                      "ohos.navigation.SetTabsRequest",
                                                      "ohos.navigation.Acknowledgement"};
int OHAbility_Navigation_SetTabs(const OHAbility_NavigationSetTabsRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_NavigationAcknowledgement_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_NavigationAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetTabs, &oc_NavigationSetTabsRequest, &oc_NavigationAcknowledgement,
                 request, options, completed_NavigationAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Navigation_SetTabsPromise(napi_env env,
                                               const OHAbility_NavigationSetTabsRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetTabs, &oc_NavigationSetTabsRequest, request, options, 0);
}
static int reply_TabSelected(const OHAbility_NavigationEventAcknowledgement *response,
                             void *context) {
    return oc_reply(response, context);
}
static int reply_WindowPopped(const OHAbility_NavigationEventAcknowledgement *response,
                              void *context) {
    return oc_reply(response, context);
}
static int reply_StackPopped(const OHAbility_NavigationEventAcknowledgement *response,
                             void *context) {
    return oc_reply(response, context);
}
static int reply_BarItemClicked(const OHAbility_NavigationEventAcknowledgement *response,
                                void *context) {
    return oc_reply(response, context);
}
static OHAbility_Navigation_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "tab-selected")) {
        if (!oc_named(request_type, response_type, "ohos.navigation.TabSelectedEvent",
                      "ohos.navigation.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NavigationTabSelectedEvent request = {0};
        int status = oc_decode(env, &oc_NavigationTabSelectedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_NavigationEventAcknowledgement,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_tab_selected)
            handlers.on_tab_selected(&request, reply_TabSelected, &reply, handler_data);
        else {
            OHAbility_NavigationEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NavigationTabSelectedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "window-popped")) {
        if (!oc_named(request_type, response_type, "ohos.navigation.WindowPoppedEvent",
                      "ohos.navigation.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NavigationWindowPoppedEvent request = {0};
        int status = oc_decode(env, &oc_NavigationWindowPoppedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_NavigationEventAcknowledgement,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_window_popped)
            handlers.on_window_popped(&request, reply_WindowPopped, &reply, handler_data);
        else {
            OHAbility_NavigationEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NavigationWindowPoppedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "stack-popped")) {
        if (!oc_named(request_type, response_type, "ohos.navigation.StackPoppedEvent",
                      "ohos.navigation.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NavigationStackPoppedEvent request = {0};
        int status = oc_decode(env, &oc_NavigationStackPoppedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_NavigationEventAcknowledgement,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_stack_popped)
            handlers.on_stack_popped(&request, reply_StackPopped, &reply, handler_data);
        else {
            OHAbility_NavigationEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NavigationStackPoppedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "bar-item-clicked")) {
        if (!oc_named(request_type, response_type, "ohos.navigation.BarItemClickedEvent",
                      "ohos.navigation.EventAcknowledgement"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_NavigationBarItemClickedEvent request = {0};
        int status = oc_decode(env, &oc_NavigationBarItemClickedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env,
                          .type = &oc_NavigationEventAcknowledgement,
                          .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_bar_item_clicked)
            handlers.on_bar_item_clicked(&request, reply_BarItemClicked, &reply, handler_data);
        else {
            OHAbility_NavigationEventAcknowledgement response = {0};
            response.accepted = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_NavigationBarItemClickedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    return OH_ABILITY_ERROR_NOT_FOUND;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Navigation_RegisterPlugin(const OHAbility_Navigation_Handlers *callbacks,
                                        void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_UI,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.navigation", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
