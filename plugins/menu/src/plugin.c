/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_menu.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_AboutMetadataData;
static const OC_Type oc_MenuAcknowledgement;
static const OC_Type oc_MenuClickEvent;
static const OC_Type oc_MenuCommandItem;
static const OC_Type oc_MenuItemData;
static const OC_Type oc_MenuOpenEvent;
static const OC_Type oc_MenuCloseEvent;
static const OC_Type oc_MenuPopupCommandsRequest;
static const OC_Type oc_MenuPopupMenubarRequest;
static const OC_Type oc_MenuPopupRequest;
static const OC_Type oc_MenuPredefinedRequest;
static const OC_Type oc_MenuSetMenubarRequest;
static const OC_Type oc_MenuSetVisibleRequest;
static const OC_Type oc_MenuPopupItemsRequest;
static const OC_Type oc_MenuSetMenubarItemsRequest;
static const OC_Type oc_list_VecMenuItemData = {OC_LIST, sizeof(OHAbility_MenuItemDataList), NULL,
                                                0, &oc_MenuItemData};
static const OC_Type oc_list_VecMenuCommandItem = {OC_LIST, sizeof(OHAbility_MenuCommandItemList),
                                                   NULL, 0, &oc_MenuCommandItem};
static const OC_Field fields_AboutMetadataData[] = {
    {"name", offsetof(OHAbility_AboutMetadataData, name),
     offsetof(OHAbility_AboutMetadataData, has_name), &oc_string},
    {"version", offsetof(OHAbility_AboutMetadataData, version),
     offsetof(OHAbility_AboutMetadataData, has_version), &oc_string},
    {"shortVersion", offsetof(OHAbility_AboutMetadataData, short_version),
     offsetof(OHAbility_AboutMetadataData, has_short_version), &oc_string},
    {"authors", offsetof(OHAbility_AboutMetadataData, authors),
     offsetof(OHAbility_AboutMetadataData, has_authors), &oc_strings},
    {"comments", offsetof(OHAbility_AboutMetadataData, comments),
     offsetof(OHAbility_AboutMetadataData, has_comments), &oc_string},
    {"copyright", offsetof(OHAbility_AboutMetadataData, copyright),
     offsetof(OHAbility_AboutMetadataData, has_copyright), &oc_string},
    {"license", offsetof(OHAbility_AboutMetadataData, license),
     offsetof(OHAbility_AboutMetadataData, has_license), &oc_string},
    {"website", offsetof(OHAbility_AboutMetadataData, website),
     offsetof(OHAbility_AboutMetadataData, has_website), &oc_string},
};
static const OC_Type oc_AboutMetadataData = {OC_OBJECT, sizeof(OHAbility_AboutMetadataData),
                                             fields_AboutMetadataData, 8, NULL};
OHAbility_AboutMetadataData *
OHAbility_AboutMetadataData_Clone(const OHAbility_AboutMetadataData *value) {
    return oc_clone(&oc_AboutMetadataData, value);
}
void OHAbility_AboutMetadataData_Clear(OHAbility_AboutMetadataData *value) {
    oc_clear(&oc_AboutMetadataData, value);
}
void OHAbility_AboutMetadataData_Destroy(OHAbility_AboutMetadataData *value) {
    oc_destroy(&oc_AboutMetadataData, value);
}
static const OC_Field fields_MenuAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_MenuAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_MenuAcknowledgement = {OC_OBJECT, sizeof(OHAbility_MenuAcknowledgement),
                                               fields_MenuAcknowledgement, 1, NULL};
OHAbility_MenuAcknowledgement *
OHAbility_MenuAcknowledgement_Clone(const OHAbility_MenuAcknowledgement *value) {
    return oc_clone(&oc_MenuAcknowledgement, value);
}
void OHAbility_MenuAcknowledgement_Clear(OHAbility_MenuAcknowledgement *value) {
    oc_clear(&oc_MenuAcknowledgement, value);
}
void OHAbility_MenuAcknowledgement_Destroy(OHAbility_MenuAcknowledgement *value) {
    oc_destroy(&oc_MenuAcknowledgement, value);
}
static const OC_Field fields_MenuClickEvent[] = {
    {"menuId", offsetof(OHAbility_MenuClickEvent, menu_id), OC_REQUIRED, &oc_string},
    {"windowId", offsetof(OHAbility_MenuClickEvent, window_id),
     offsetof(OHAbility_MenuClickEvent, has_window_id), &oc_string},
};
static const OC_Type oc_MenuClickEvent = {OC_OBJECT, sizeof(OHAbility_MenuClickEvent),
                                          fields_MenuClickEvent, 2, NULL};
OHAbility_MenuClickEvent *OHAbility_MenuClickEvent_Clone(const OHAbility_MenuClickEvent *value) {
    return oc_clone(&oc_MenuClickEvent, value);
}
void OHAbility_MenuClickEvent_Clear(OHAbility_MenuClickEvent *value) {
    oc_clear(&oc_MenuClickEvent, value);
}
void OHAbility_MenuClickEvent_Destroy(OHAbility_MenuClickEvent *value) {
    oc_destroy(&oc_MenuClickEvent, value);
}
static const OC_Field fields_MenuCommandItem[] = {
    {"id", offsetof(OHAbility_MenuCommandItem, id), OC_REQUIRED, &oc_string},
    {"text", offsetof(OHAbility_MenuCommandItem, text), OC_REQUIRED, &oc_string},
    {"enabled", offsetof(OHAbility_MenuCommandItem, enabled), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_MenuCommandItem = {OC_OBJECT, sizeof(OHAbility_MenuCommandItem),
                                           fields_MenuCommandItem, 3, NULL};
OHAbility_MenuCommandItem *OHAbility_MenuCommandItem_Clone(const OHAbility_MenuCommandItem *value) {
    return oc_clone(&oc_MenuCommandItem, value);
}
void OHAbility_MenuCommandItem_Clear(OHAbility_MenuCommandItem *value) {
    oc_clear(&oc_MenuCommandItem, value);
}
void OHAbility_MenuCommandItem_Destroy(OHAbility_MenuCommandItem *value) {
    oc_destroy(&oc_MenuCommandItem, value);
}
static const OC_Field fields_MenuItemData[] = {
    {"id", offsetof(OHAbility_MenuItemData, id), OC_REQUIRED, &oc_string},
    {"type", offsetof(OHAbility_MenuItemData, item_type), OC_REQUIRED, &oc_string},
    {"text", offsetof(OHAbility_MenuItemData, text), offsetof(OHAbility_MenuItemData, has_text),
     &oc_string},
    {"enabled", offsetof(OHAbility_MenuItemData, enabled),
     offsetof(OHAbility_MenuItemData, has_enabled), &oc_bool},
    {"accelerator", offsetof(OHAbility_MenuItemData, accelerator),
     offsetof(OHAbility_MenuItemData, has_accelerator), &oc_string},
    {"acceleratorDisplayOnly", offsetof(OHAbility_MenuItemData, accelerator_display_only),
     offsetof(OHAbility_MenuItemData, has_accelerator_display_only), &oc_bool},
    {"predefinedType", offsetof(OHAbility_MenuItemData, predefined_type),
     offsetof(OHAbility_MenuItemData, has_predefined_type), &oc_string},
    {"checked", offsetof(OHAbility_MenuItemData, checked),
     offsetof(OHAbility_MenuItemData, has_checked), &oc_bool},
    {"icon", offsetof(OHAbility_MenuItemData, icon), offsetof(OHAbility_MenuItemData, has_icon),
     &oc_string},
    {"nativeIcon", offsetof(OHAbility_MenuItemData, native_icon),
     offsetof(OHAbility_MenuItemData, has_native_icon), &oc_string},
    {"submenuItems", offsetof(OHAbility_MenuItemData, submenu_items),
     offsetof(OHAbility_MenuItemData, has_submenu_items), &oc_list_VecMenuItemData},
    {"aboutMetadata", offsetof(OHAbility_MenuItemData, about_metadata),
     offsetof(OHAbility_MenuItemData, has_about_metadata), &oc_AboutMetadataData},
};
static const OC_Type oc_MenuItemData = {OC_OBJECT, sizeof(OHAbility_MenuItemData),
                                        fields_MenuItemData, 12, NULL};
OHAbility_MenuItemData *OHAbility_MenuItemData_Clone(const OHAbility_MenuItemData *value) {
    return oc_clone(&oc_MenuItemData, value);
}
void OHAbility_MenuItemData_Clear(OHAbility_MenuItemData *value) {
    oc_clear(&oc_MenuItemData, value);
}
void OHAbility_MenuItemData_Destroy(OHAbility_MenuItemData *value) {
    oc_destroy(&oc_MenuItemData, value);
}
static const OC_Field fields_MenuOpenEvent[] = {
    {"windowId", offsetof(OHAbility_MenuOpenEvent, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuOpenEvent = {OC_OBJECT, sizeof(OHAbility_MenuOpenEvent),
                                         fields_MenuOpenEvent, 1, NULL};
OHAbility_MenuOpenEvent *OHAbility_MenuOpenEvent_Clone(const OHAbility_MenuOpenEvent *value) {
    return oc_clone(&oc_MenuOpenEvent, value);
}
void OHAbility_MenuOpenEvent_Clear(OHAbility_MenuOpenEvent *value) {
    oc_clear(&oc_MenuOpenEvent, value);
}
void OHAbility_MenuOpenEvent_Destroy(OHAbility_MenuOpenEvent *value) {
    oc_destroy(&oc_MenuOpenEvent, value);
}
static const OC_Field fields_MenuCloseEvent[] = {
    {"windowId", offsetof(OHAbility_MenuCloseEvent, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuCloseEvent = {OC_OBJECT, sizeof(OHAbility_MenuCloseEvent),
                                          fields_MenuCloseEvent, 1, NULL};
OHAbility_MenuCloseEvent *OHAbility_MenuCloseEvent_Clone(const OHAbility_MenuCloseEvent *value) {
    return oc_clone(&oc_MenuCloseEvent, value);
}
void OHAbility_MenuCloseEvent_Clear(OHAbility_MenuCloseEvent *value) {
    oc_clear(&oc_MenuCloseEvent, value);
}
void OHAbility_MenuCloseEvent_Destroy(OHAbility_MenuCloseEvent *value) {
    oc_destroy(&oc_MenuCloseEvent, value);
}
static const OC_Field fields_MenuPopupCommandsRequest[] = {
    {"windowId", offsetof(OHAbility_MenuPopupCommandsRequest, window_id), OC_REQUIRED, &oc_string},
    {"items", offsetof(OHAbility_MenuPopupCommandsRequest, items), OC_REQUIRED,
     &oc_list_VecMenuCommandItem},
    {"x", offsetof(OHAbility_MenuPopupCommandsRequest, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_MenuPopupCommandsRequest, y), OC_REQUIRED, &oc_f64},
    {"restoreFocusId", offsetof(OHAbility_MenuPopupCommandsRequest, restore_focus_id),
     offsetof(OHAbility_MenuPopupCommandsRequest, has_restore_focus_id), &oc_string},
};
static const OC_Type oc_MenuPopupCommandsRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_MenuPopupCommandsRequest),
                                                    fields_MenuPopupCommandsRequest, 5, NULL};
OHAbility_MenuPopupCommandsRequest *
OHAbility_MenuPopupCommandsRequest_Clone(const OHAbility_MenuPopupCommandsRequest *value) {
    return oc_clone(&oc_MenuPopupCommandsRequest, value);
}
void OHAbility_MenuPopupCommandsRequest_Clear(OHAbility_MenuPopupCommandsRequest *value) {
    oc_clear(&oc_MenuPopupCommandsRequest, value);
}
void OHAbility_MenuPopupCommandsRequest_Destroy(OHAbility_MenuPopupCommandsRequest *value) {
    oc_destroy(&oc_MenuPopupCommandsRequest, value);
}
static const OC_Field fields_MenuPopupMenubarRequest[] = {
    {"windowId", offsetof(OHAbility_MenuPopupMenubarRequest, window_id), OC_REQUIRED, &oc_string},
    {"menuName", offsetof(OHAbility_MenuPopupMenubarRequest, menu_name),
     offsetof(OHAbility_MenuPopupMenubarRequest, has_menu_name), &oc_string},
    {"x", offsetof(OHAbility_MenuPopupMenubarRequest, x), OC_REQUIRED, &oc_f64},
    {"y", offsetof(OHAbility_MenuPopupMenubarRequest, y), OC_REQUIRED, &oc_f64},
    {"restoreFocusId", offsetof(OHAbility_MenuPopupMenubarRequest, restore_focus_id),
     offsetof(OHAbility_MenuPopupMenubarRequest, has_restore_focus_id), &oc_string},
};
static const OC_Type oc_MenuPopupMenubarRequest = {
    OC_OBJECT, sizeof(OHAbility_MenuPopupMenubarRequest), fields_MenuPopupMenubarRequest, 5, NULL};
OHAbility_MenuPopupMenubarRequest *
OHAbility_MenuPopupMenubarRequest_Clone(const OHAbility_MenuPopupMenubarRequest *value) {
    return oc_clone(&oc_MenuPopupMenubarRequest, value);
}
void OHAbility_MenuPopupMenubarRequest_Clear(OHAbility_MenuPopupMenubarRequest *value) {
    oc_clear(&oc_MenuPopupMenubarRequest, value);
}
void OHAbility_MenuPopupMenubarRequest_Destroy(OHAbility_MenuPopupMenubarRequest *value) {
    oc_destroy(&oc_MenuPopupMenubarRequest, value);
}
static const OC_Field fields_MenuPopupRequest[] = {
    {"jsonData", offsetof(OHAbility_MenuPopupRequest, json_data), OC_REQUIRED, &oc_string},
    {"x", offsetof(OHAbility_MenuPopupRequest, x), offsetof(OHAbility_MenuPopupRequest, has_x),
     &oc_f64},
    {"y", offsetof(OHAbility_MenuPopupRequest, y), offsetof(OHAbility_MenuPopupRequest, has_y),
     &oc_f64},
    {"windowId", offsetof(OHAbility_MenuPopupRequest, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuPopupRequest = {OC_OBJECT, sizeof(OHAbility_MenuPopupRequest),
                                            fields_MenuPopupRequest, 4, NULL};
OHAbility_MenuPopupRequest *
OHAbility_MenuPopupRequest_Clone(const OHAbility_MenuPopupRequest *value) {
    return oc_clone(&oc_MenuPopupRequest, value);
}
void OHAbility_MenuPopupRequest_Clear(OHAbility_MenuPopupRequest *value) {
    oc_clear(&oc_MenuPopupRequest, value);
}
void OHAbility_MenuPopupRequest_Destroy(OHAbility_MenuPopupRequest *value) {
    oc_destroy(&oc_MenuPopupRequest, value);
}
static const OC_Field fields_MenuPredefinedRequest[] = {
    {"action", offsetof(OHAbility_MenuPredefinedRequest, action), OC_REQUIRED, &oc_string},
    {"windowId", offsetof(OHAbility_MenuPredefinedRequest, window_id),
     offsetof(OHAbility_MenuPredefinedRequest, has_window_id), &oc_string},
};
static const OC_Type oc_MenuPredefinedRequest = {OC_OBJECT, sizeof(OHAbility_MenuPredefinedRequest),
                                                 fields_MenuPredefinedRequest, 2, NULL};
OHAbility_MenuPredefinedRequest *
OHAbility_MenuPredefinedRequest_Clone(const OHAbility_MenuPredefinedRequest *value) {
    return oc_clone(&oc_MenuPredefinedRequest, value);
}
void OHAbility_MenuPredefinedRequest_Clear(OHAbility_MenuPredefinedRequest *value) {
    oc_clear(&oc_MenuPredefinedRequest, value);
}
void OHAbility_MenuPredefinedRequest_Destroy(OHAbility_MenuPredefinedRequest *value) {
    oc_destroy(&oc_MenuPredefinedRequest, value);
}
static const OC_Field fields_MenuSetMenubarRequest[] = {
    {"jsonData", offsetof(OHAbility_MenuSetMenubarRequest, json_data), OC_REQUIRED, &oc_string},
    {"windowId", offsetof(OHAbility_MenuSetMenubarRequest, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuSetMenubarRequest = {OC_OBJECT, sizeof(OHAbility_MenuSetMenubarRequest),
                                                 fields_MenuSetMenubarRequest, 2, NULL};
OHAbility_MenuSetMenubarRequest *
OHAbility_MenuSetMenubarRequest_Clone(const OHAbility_MenuSetMenubarRequest *value) {
    return oc_clone(&oc_MenuSetMenubarRequest, value);
}
void OHAbility_MenuSetMenubarRequest_Clear(OHAbility_MenuSetMenubarRequest *value) {
    oc_clear(&oc_MenuSetMenubarRequest, value);
}
void OHAbility_MenuSetMenubarRequest_Destroy(OHAbility_MenuSetMenubarRequest *value) {
    oc_destroy(&oc_MenuSetMenubarRequest, value);
}
static const OC_Field fields_MenuSetVisibleRequest[] = {
    {"visible", offsetof(OHAbility_MenuSetVisibleRequest, visible), OC_REQUIRED, &oc_bool},
    {"windowId", offsetof(OHAbility_MenuSetVisibleRequest, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuSetVisibleRequest = {OC_OBJECT, sizeof(OHAbility_MenuSetVisibleRequest),
                                                 fields_MenuSetVisibleRequest, 2, NULL};
OHAbility_MenuSetVisibleRequest *
OHAbility_MenuSetVisibleRequest_Clone(const OHAbility_MenuSetVisibleRequest *value) {
    return oc_clone(&oc_MenuSetVisibleRequest, value);
}
void OHAbility_MenuSetVisibleRequest_Clear(OHAbility_MenuSetVisibleRequest *value) {
    oc_clear(&oc_MenuSetVisibleRequest, value);
}
void OHAbility_MenuSetVisibleRequest_Destroy(OHAbility_MenuSetVisibleRequest *value) {
    oc_destroy(&oc_MenuSetVisibleRequest, value);
}
static const OC_Field fields_MenuPopupItemsRequest[] = {
    {"items", offsetof(OHAbility_MenuPopupItemsRequest, items), OC_REQUIRED,
     &oc_list_VecMenuItemData},
    {"x", offsetof(OHAbility_MenuPopupItemsRequest, x),
     offsetof(OHAbility_MenuPopupItemsRequest, has_x), &oc_f64},
    {"y", offsetof(OHAbility_MenuPopupItemsRequest, y),
     offsetof(OHAbility_MenuPopupItemsRequest, has_y), &oc_f64},
    {"windowId", offsetof(OHAbility_MenuPopupItemsRequest, window_id), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_MenuPopupItemsRequest = {OC_OBJECT, sizeof(OHAbility_MenuPopupItemsRequest),
                                                 fields_MenuPopupItemsRequest, 4, NULL};
OHAbility_MenuPopupItemsRequest *
OHAbility_MenuPopupItemsRequest_Clone(const OHAbility_MenuPopupItemsRequest *value) {
    return oc_clone(&oc_MenuPopupItemsRequest, value);
}
void OHAbility_MenuPopupItemsRequest_Clear(OHAbility_MenuPopupItemsRequest *value) {
    oc_clear(&oc_MenuPopupItemsRequest, value);
}
void OHAbility_MenuPopupItemsRequest_Destroy(OHAbility_MenuPopupItemsRequest *value) {
    oc_destroy(&oc_MenuPopupItemsRequest, value);
}
static const OC_Field fields_MenuSetMenubarItemsRequest[] = {
    {"items", offsetof(OHAbility_MenuSetMenubarItemsRequest, items), OC_REQUIRED,
     &oc_list_VecMenuItemData},
    {"windowId", offsetof(OHAbility_MenuSetMenubarItemsRequest, window_id), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_MenuSetMenubarItemsRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_MenuSetMenubarItemsRequest),
                                                      fields_MenuSetMenubarItemsRequest, 2, NULL};
OHAbility_MenuSetMenubarItemsRequest *
OHAbility_MenuSetMenubarItemsRequest_Clone(const OHAbility_MenuSetMenubarItemsRequest *value) {
    return oc_clone(&oc_MenuSetMenubarItemsRequest, value);
}
void OHAbility_MenuSetMenubarItemsRequest_Clear(OHAbility_MenuSetMenubarItemsRequest *value) {
    oc_clear(&oc_MenuSetMenubarItemsRequest, value);
}
void OHAbility_MenuSetMenubarItemsRequest_Destroy(OHAbility_MenuSetMenubarItemsRequest *value) {
    oc_destroy(&oc_MenuSetMenubarItemsRequest, value);
}
typedef struct {
    OHAbility_MenuAcknowledgement_Completion fn;
    void *data;
} Completion_MenuAcknowledgement;
static void completed_MenuAcknowledgement(int status, const void *value, const char *error,
                                          void *data) {
    Completion_MenuAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_ExecutePredefined = {
    "ohos.menu", "execute-predefined", "ohos.menu.PredefinedRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_ExecutePredefined(const OHAbility_MenuPredefinedRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_MenuAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_ExecutePredefined, &oc_MenuPredefinedRequest, &oc_MenuAcknowledgement,
                 request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_ExecutePredefinedPromise(napi_env env,
                                                   const OHAbility_MenuPredefinedRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ExecutePredefined, &oc_MenuPredefinedRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_Popup = {"ohos.menu", "popup", "ohos.menu.PopupRequest",
                                                    "ohos.menu.Acknowledgement"};
int OHAbility_Menu_Popup(const OHAbility_MenuPopupRequest *request,
                         const OHAbility_CallOptions *options,
                         OHAbility_MenuAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Popup, &oc_MenuPopupRequest, &oc_MenuAcknowledgement, request,
                          options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_PopupPromise(napi_env env, const OHAbility_MenuPopupRequest *request,
                                       const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Popup, &oc_MenuPopupRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_PopupCommands = {
    "ohos.menu", "popup-commands", "ohos.menu.PopupCommandsRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_PopupCommands(const OHAbility_MenuPopupCommandsRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_MenuAcknowledgement_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_PopupCommands, &oc_MenuPopupCommandsRequest, &oc_MenuAcknowledgement,
                 request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_PopupCommandsPromise(napi_env env,
                                               const OHAbility_MenuPopupCommandsRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PopupCommands, &oc_MenuPopupCommandsRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_PopupItems = {
    "ohos.menu", "popup-items", "ohos.menu.PopupItemsRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_PopupItems(const OHAbility_MenuPopupItemsRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_MenuAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_PopupItems, &oc_MenuPopupItemsRequest, &oc_MenuAcknowledgement,
                          request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_PopupItemsPromise(napi_env env,
                                            const OHAbility_MenuPopupItemsRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PopupItems, &oc_MenuPopupItemsRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_PopupMenubar = {
    "ohos.menu", "popup-menubar", "ohos.menu.PopupMenubarRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_PopupMenubar(const OHAbility_MenuPopupMenubarRequest *request,
                                const OHAbility_CallOptions *options,
                                OHAbility_MenuAcknowledgement_Completion completion,
                                void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_PopupMenubar, &oc_MenuPopupMenubarRequest, &oc_MenuAcknowledgement,
                 request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_PopupMenubarPromise(napi_env env,
                                              const OHAbility_MenuPopupMenubarRequest *request,
                                              const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_PopupMenubar, &oc_MenuPopupMenubarRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetMenubar = {
    "ohos.menu", "set-menubar", "ohos.menu.SetMenubarRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_SetMenubar(const OHAbility_MenuSetMenubarRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_MenuAcknowledgement_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_SetMenubar, &oc_MenuSetMenubarRequest, &oc_MenuAcknowledgement,
                          request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_SetMenubarPromise(napi_env env,
                                            const OHAbility_MenuSetMenubarRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetMenubar, &oc_MenuSetMenubarRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_SetMenubarItems = {"ohos.menu", "set-menubar-items",
                                                              "ohos.menu.SetMenubarItemsRequest",
                                                              "ohos.menu.Acknowledgement"};
int OHAbility_Menu_SetMenubarItems(const OHAbility_MenuSetMenubarItemsRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_MenuAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetMenubarItems, &oc_MenuSetMenubarItemsRequest, &oc_MenuAcknowledgement,
                 request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Menu_SetMenubarItemsPromise(napi_env env,
                                      const OHAbility_MenuSetMenubarItemsRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetMenubarItems, &oc_MenuSetMenubarItemsRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_SetMenubarVisible = {
    "ohos.menu", "set-menubar-visible", "ohos.menu.SetVisibleRequest", "ohos.menu.Acknowledgement"};
int OHAbility_Menu_SetMenubarVisible(const OHAbility_MenuSetVisibleRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_MenuAcknowledgement_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_MenuAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_SetMenubarVisible, &oc_MenuSetVisibleRequest, &oc_MenuAcknowledgement,
                 request, options, completed_MenuAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Menu_SetMenubarVisiblePromise(napi_env env,
                                                   const OHAbility_MenuSetVisibleRequest *request,
                                                   const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_SetMenubarVisible, &oc_MenuSetVisibleRequest, request, options,
                      0);
}
static int reply_MenuClick(const bool *response, void *context) {
    return oc_reply(response, context);
}
static int reply_MenuOpen(const bool *response, void *context) {
    return oc_reply(response, context);
}
static int reply_MenuClose(const bool *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_Menu_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "menu-click")) {
        if (!oc_named(request_type, response_type, "ohos.menu.MenuClickEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_MenuClickEvent request = {0};
        int status = oc_decode(env, &oc_MenuClickEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_menu_click)
            handlers.on_menu_click(&request, reply_MenuClick, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_MenuClickEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "menu-open")) {
        if (!oc_named(request_type, response_type, "ohos.menu.MenuOpenEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_MenuOpenEvent request = {0};
        int status = oc_decode(env, &oc_MenuOpenEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_menu_open)
            handlers.on_menu_open(&request, reply_MenuOpen, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_MenuOpenEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "menu-close")) {
        if (!oc_named(request_type, response_type, "ohos.menu.MenuCloseEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_MenuCloseEvent request = {0};
        int status = oc_decode(env, &oc_MenuCloseEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_menu_close)
            handlers.on_menu_close(&request, reply_MenuClose, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_MenuCloseEvent, &request);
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
int OHAbility_Menu_RegisterPlugin(const OHAbility_Menu_Handlers *callbacks, void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_UI,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.menu", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
