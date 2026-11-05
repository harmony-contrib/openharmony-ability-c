/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_statusbar.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_StatusBarAboutMetadata;
static const OC_Type oc_StatusBarAcknowledgement;
static const OC_Type oc_StatusBarAddRequest;
static const OC_Type oc_StatusBarIconClickEvent;
static const OC_Type oc_StatusBarMenuClickEvent;
static const OC_Type oc_StatusBarPredefinedRequest;
static const OC_Type oc_StatusBarRemoveRequest;
static const OC_Type oc_StatusBarUpdateIconRequest;
static const OC_Type oc_StatusBarUpdateMenuRequest;
static const OC_Type oc_StatusBarUpdateTipsRequest;
static const OC_Type oc_StatusBarAddItemsRequest;
static const OC_Type oc_StatusBarMenuActionData;
static const OC_Type oc_StatusBarMenuItemData;
static const OC_Type oc_StatusBarMenuOptionsData;
static const OC_Type oc_StatusBarSubMenuItemData;
static const OC_Type oc_StatusBarUpdateMenuItemsRequest;
static const OC_Type oc_list_VecStatusBarMenuItemData = {
    OC_LIST, sizeof(OHAbility_StatusBarMenuItemDataList), NULL, 0, &oc_StatusBarMenuItemData};
static const OC_Type oc_list_VecVecStatusBarMenuItemData = {
    OC_LIST, sizeof(OHAbility_NestedVecStatusBarMenuItemDataList), NULL, 0,
    &oc_list_VecStatusBarMenuItemData};
static const OC_Type oc_list_VecStatusBarSubMenuItemData = {
    OC_LIST, sizeof(OHAbility_StatusBarSubMenuItemDataList), NULL, 0, &oc_StatusBarSubMenuItemData};
static const OC_Field fields_StatusBarAboutMetadata[] = {
    {"name", offsetof(OHAbility_StatusBarAboutMetadata, name),
     offsetof(OHAbility_StatusBarAboutMetadata, has_name), &oc_string},
    {"version", offsetof(OHAbility_StatusBarAboutMetadata, version),
     offsetof(OHAbility_StatusBarAboutMetadata, has_version), &oc_string},
    {"shortVersion", offsetof(OHAbility_StatusBarAboutMetadata, short_version),
     offsetof(OHAbility_StatusBarAboutMetadata, has_short_version), &oc_string},
    {"authors", offsetof(OHAbility_StatusBarAboutMetadata, authors),
     offsetof(OHAbility_StatusBarAboutMetadata, has_authors), &oc_strings},
    {"comments", offsetof(OHAbility_StatusBarAboutMetadata, comments),
     offsetof(OHAbility_StatusBarAboutMetadata, has_comments), &oc_string},
    {"copyright", offsetof(OHAbility_StatusBarAboutMetadata, copyright),
     offsetof(OHAbility_StatusBarAboutMetadata, has_copyright), &oc_string},
    {"license", offsetof(OHAbility_StatusBarAboutMetadata, license),
     offsetof(OHAbility_StatusBarAboutMetadata, has_license), &oc_string},
    {"website", offsetof(OHAbility_StatusBarAboutMetadata, website),
     offsetof(OHAbility_StatusBarAboutMetadata, has_website), &oc_string},
};
static const OC_Type oc_StatusBarAboutMetadata = {
    OC_OBJECT, sizeof(OHAbility_StatusBarAboutMetadata), fields_StatusBarAboutMetadata, 8, NULL};
OHAbility_StatusBarAboutMetadata *
OHAbility_StatusBarAboutMetadata_Clone(const OHAbility_StatusBarAboutMetadata *value) {
    return oc_clone(&oc_StatusBarAboutMetadata, value);
}
void OHAbility_StatusBarAboutMetadata_Clear(OHAbility_StatusBarAboutMetadata *value) {
    oc_clear(&oc_StatusBarAboutMetadata, value);
}
void OHAbility_StatusBarAboutMetadata_Destroy(OHAbility_StatusBarAboutMetadata *value) {
    oc_destroy(&oc_StatusBarAboutMetadata, value);
}
static const OC_Field fields_StatusBarAcknowledgement[] = {
    {"accepted", offsetof(OHAbility_StatusBarAcknowledgement, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_StatusBarAcknowledgement = {OC_OBJECT,
                                                    sizeof(OHAbility_StatusBarAcknowledgement),
                                                    fields_StatusBarAcknowledgement, 1, NULL};
OHAbility_StatusBarAcknowledgement *
OHAbility_StatusBarAcknowledgement_Clone(const OHAbility_StatusBarAcknowledgement *value) {
    return oc_clone(&oc_StatusBarAcknowledgement, value);
}
void OHAbility_StatusBarAcknowledgement_Clear(OHAbility_StatusBarAcknowledgement *value) {
    oc_clear(&oc_StatusBarAcknowledgement, value);
}
void OHAbility_StatusBarAcknowledgement_Destroy(OHAbility_StatusBarAcknowledgement *value) {
    oc_destroy(&oc_StatusBarAcknowledgement, value);
}
static const OC_Field fields_StatusBarAddRequest[] = {
    {"whiteIcon", offsetof(OHAbility_StatusBarAddRequest, white_icon),
     offsetof(OHAbility_StatusBarAddRequest, has_white_icon), &oc_bytes},
    {"blackIcon", offsetof(OHAbility_StatusBarAddRequest, black_icon),
     offsetof(OHAbility_StatusBarAddRequest, has_black_icon), &oc_bytes},
    {"iconSize", offsetof(OHAbility_StatusBarAddRequest, icon_size), OC_REQUIRED, &oc_u32},
    {"abilityName", offsetof(OHAbility_StatusBarAddRequest, ability_name), OC_REQUIRED, &oc_string},
    {"title", offsetof(OHAbility_StatusBarAddRequest, title), OC_REQUIRED, &oc_string},
    {"height", offsetof(OHAbility_StatusBarAddRequest, height), OC_REQUIRED, &oc_u32},
    {"moduleName", offsetof(OHAbility_StatusBarAddRequest, module_name),
     offsetof(OHAbility_StatusBarAddRequest, has_module_name), &oc_string},
    {"loadingStatus", offsetof(OHAbility_StatusBarAddRequest, loading_status),
     offsetof(OHAbility_StatusBarAddRequest, has_loading_status), &oc_bool},
    {"menuJson", offsetof(OHAbility_StatusBarAddRequest, menu_json),
     offsetof(OHAbility_StatusBarAddRequest, has_menu_json), &oc_string},
    {"hoverTips", offsetof(OHAbility_StatusBarAddRequest, hover_tips),
     offsetof(OHAbility_StatusBarAddRequest, has_hover_tips), &oc_string},
};
static const OC_Type oc_StatusBarAddRequest = {OC_OBJECT, sizeof(OHAbility_StatusBarAddRequest),
                                               fields_StatusBarAddRequest, 10, NULL};
OHAbility_StatusBarAddRequest *
OHAbility_StatusBarAddRequest_Clone(const OHAbility_StatusBarAddRequest *value) {
    return oc_clone(&oc_StatusBarAddRequest, value);
}
void OHAbility_StatusBarAddRequest_Clear(OHAbility_StatusBarAddRequest *value) {
    oc_clear(&oc_StatusBarAddRequest, value);
}
void OHAbility_StatusBarAddRequest_Destroy(OHAbility_StatusBarAddRequest *value) {
    oc_destroy(&oc_StatusBarAddRequest, value);
}
static const OC_Field fields_StatusBarIconClickEvent[] = {
    {"clickType", offsetof(OHAbility_StatusBarIconClickEvent, click_type), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_StatusBarIconClickEvent = {
    OC_OBJECT, sizeof(OHAbility_StatusBarIconClickEvent), fields_StatusBarIconClickEvent, 1, NULL};
OHAbility_StatusBarIconClickEvent *
OHAbility_StatusBarIconClickEvent_Clone(const OHAbility_StatusBarIconClickEvent *value) {
    return oc_clone(&oc_StatusBarIconClickEvent, value);
}
void OHAbility_StatusBarIconClickEvent_Clear(OHAbility_StatusBarIconClickEvent *value) {
    oc_clear(&oc_StatusBarIconClickEvent, value);
}
void OHAbility_StatusBarIconClickEvent_Destroy(OHAbility_StatusBarIconClickEvent *value) {
    oc_destroy(&oc_StatusBarIconClickEvent, value);
}
static const OC_Field fields_StatusBarMenuClickEvent[] = {
    {"menuCode", offsetof(OHAbility_StatusBarMenuClickEvent, menu_code), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_StatusBarMenuClickEvent = {
    OC_OBJECT, sizeof(OHAbility_StatusBarMenuClickEvent), fields_StatusBarMenuClickEvent, 1, NULL};
OHAbility_StatusBarMenuClickEvent *
OHAbility_StatusBarMenuClickEvent_Clone(const OHAbility_StatusBarMenuClickEvent *value) {
    return oc_clone(&oc_StatusBarMenuClickEvent, value);
}
void OHAbility_StatusBarMenuClickEvent_Clear(OHAbility_StatusBarMenuClickEvent *value) {
    oc_clear(&oc_StatusBarMenuClickEvent, value);
}
void OHAbility_StatusBarMenuClickEvent_Destroy(OHAbility_StatusBarMenuClickEvent *value) {
    oc_destroy(&oc_StatusBarMenuClickEvent, value);
}
static const OC_Field fields_StatusBarPredefinedRequest[] = {
    {"action", offsetof(OHAbility_StatusBarPredefinedRequest, action), OC_REQUIRED, &oc_string},
    {"aboutMetadata", offsetof(OHAbility_StatusBarPredefinedRequest, about_metadata),
     offsetof(OHAbility_StatusBarPredefinedRequest, has_about_metadata),
     &oc_StatusBarAboutMetadata},
};
static const OC_Type oc_StatusBarPredefinedRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_StatusBarPredefinedRequest),
                                                      fields_StatusBarPredefinedRequest, 2, NULL};
OHAbility_StatusBarPredefinedRequest *
OHAbility_StatusBarPredefinedRequest_Clone(const OHAbility_StatusBarPredefinedRequest *value) {
    return oc_clone(&oc_StatusBarPredefinedRequest, value);
}
void OHAbility_StatusBarPredefinedRequest_Clear(OHAbility_StatusBarPredefinedRequest *value) {
    oc_clear(&oc_StatusBarPredefinedRequest, value);
}
void OHAbility_StatusBarPredefinedRequest_Destroy(OHAbility_StatusBarPredefinedRequest *value) {
    oc_destroy(&oc_StatusBarPredefinedRequest, value);
}
static const OC_Type oc_StatusBarRemoveRequest = {
    OC_OBJECT, sizeof(OHAbility_StatusBarRemoveRequest), NULL, 0, NULL};
OHAbility_StatusBarRemoveRequest *
OHAbility_StatusBarRemoveRequest_Clone(const OHAbility_StatusBarRemoveRequest *value) {
    return oc_clone(&oc_StatusBarRemoveRequest, value);
}
void OHAbility_StatusBarRemoveRequest_Clear(OHAbility_StatusBarRemoveRequest *value) {
    oc_clear(&oc_StatusBarRemoveRequest, value);
}
void OHAbility_StatusBarRemoveRequest_Destroy(OHAbility_StatusBarRemoveRequest *value) {
    oc_destroy(&oc_StatusBarRemoveRequest, value);
}
static const OC_Field fields_StatusBarUpdateIconRequest[] = {
    {"whiteIcon", offsetof(OHAbility_StatusBarUpdateIconRequest, white_icon),
     offsetof(OHAbility_StatusBarUpdateIconRequest, has_white_icon), &oc_bytes},
    {"blackIcon", offsetof(OHAbility_StatusBarUpdateIconRequest, black_icon),
     offsetof(OHAbility_StatusBarUpdateIconRequest, has_black_icon), &oc_bytes},
    {"iconSize", offsetof(OHAbility_StatusBarUpdateIconRequest, icon_size), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_StatusBarUpdateIconRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_StatusBarUpdateIconRequest),
                                                      fields_StatusBarUpdateIconRequest, 3, NULL};
OHAbility_StatusBarUpdateIconRequest *
OHAbility_StatusBarUpdateIconRequest_Clone(const OHAbility_StatusBarUpdateIconRequest *value) {
    return oc_clone(&oc_StatusBarUpdateIconRequest, value);
}
void OHAbility_StatusBarUpdateIconRequest_Clear(OHAbility_StatusBarUpdateIconRequest *value) {
    oc_clear(&oc_StatusBarUpdateIconRequest, value);
}
void OHAbility_StatusBarUpdateIconRequest_Destroy(OHAbility_StatusBarUpdateIconRequest *value) {
    oc_destroy(&oc_StatusBarUpdateIconRequest, value);
}
static const OC_Field fields_StatusBarUpdateMenuRequest[] = {
    {"menuJson", offsetof(OHAbility_StatusBarUpdateMenuRequest, menu_json), OC_REQUIRED,
     &oc_string},
};
static const OC_Type oc_StatusBarUpdateMenuRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_StatusBarUpdateMenuRequest),
                                                      fields_StatusBarUpdateMenuRequest, 1, NULL};
OHAbility_StatusBarUpdateMenuRequest *
OHAbility_StatusBarUpdateMenuRequest_Clone(const OHAbility_StatusBarUpdateMenuRequest *value) {
    return oc_clone(&oc_StatusBarUpdateMenuRequest, value);
}
void OHAbility_StatusBarUpdateMenuRequest_Clear(OHAbility_StatusBarUpdateMenuRequest *value) {
    oc_clear(&oc_StatusBarUpdateMenuRequest, value);
}
void OHAbility_StatusBarUpdateMenuRequest_Destroy(OHAbility_StatusBarUpdateMenuRequest *value) {
    oc_destroy(&oc_StatusBarUpdateMenuRequest, value);
}
static const OC_Field fields_StatusBarUpdateTipsRequest[] = {
    {"tips", offsetof(OHAbility_StatusBarUpdateTipsRequest, tips), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_StatusBarUpdateTipsRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_StatusBarUpdateTipsRequest),
                                                      fields_StatusBarUpdateTipsRequest, 1, NULL};
OHAbility_StatusBarUpdateTipsRequest *
OHAbility_StatusBarUpdateTipsRequest_Clone(const OHAbility_StatusBarUpdateTipsRequest *value) {
    return oc_clone(&oc_StatusBarUpdateTipsRequest, value);
}
void OHAbility_StatusBarUpdateTipsRequest_Clear(OHAbility_StatusBarUpdateTipsRequest *value) {
    oc_clear(&oc_StatusBarUpdateTipsRequest, value);
}
void OHAbility_StatusBarUpdateTipsRequest_Destroy(OHAbility_StatusBarUpdateTipsRequest *value) {
    oc_destroy(&oc_StatusBarUpdateTipsRequest, value);
}
static const OC_Field fields_StatusBarAddItemsRequest[] = {
    {"whiteIcon", offsetof(OHAbility_StatusBarAddItemsRequest, white_icon),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_white_icon), &oc_bytes},
    {"blackIcon", offsetof(OHAbility_StatusBarAddItemsRequest, black_icon),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_black_icon), &oc_bytes},
    {"iconSize", offsetof(OHAbility_StatusBarAddItemsRequest, icon_size), OC_REQUIRED, &oc_u32},
    {"abilityName", offsetof(OHAbility_StatusBarAddItemsRequest, ability_name), OC_REQUIRED,
     &oc_string},
    {"title", offsetof(OHAbility_StatusBarAddItemsRequest, title), OC_REQUIRED, &oc_string},
    {"height", offsetof(OHAbility_StatusBarAddItemsRequest, height), OC_REQUIRED, &oc_u32},
    {"moduleName", offsetof(OHAbility_StatusBarAddItemsRequest, module_name),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_module_name), &oc_string},
    {"loadingStatus", offsetof(OHAbility_StatusBarAddItemsRequest, loading_status),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_loading_status), &oc_bool},
    {"menuGroups", offsetof(OHAbility_StatusBarAddItemsRequest, menu_groups),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_menu_groups),
     &oc_list_VecVecStatusBarMenuItemData},
    {"hoverTips", offsetof(OHAbility_StatusBarAddItemsRequest, hover_tips),
     offsetof(OHAbility_StatusBarAddItemsRequest, has_hover_tips), &oc_string},
};
static const OC_Type oc_StatusBarAddItemsRequest = {OC_OBJECT,
                                                    sizeof(OHAbility_StatusBarAddItemsRequest),
                                                    fields_StatusBarAddItemsRequest, 10, NULL};
OHAbility_StatusBarAddItemsRequest *
OHAbility_StatusBarAddItemsRequest_Clone(const OHAbility_StatusBarAddItemsRequest *value) {
    return oc_clone(&oc_StatusBarAddItemsRequest, value);
}
void OHAbility_StatusBarAddItemsRequest_Clear(OHAbility_StatusBarAddItemsRequest *value) {
    oc_clear(&oc_StatusBarAddItemsRequest, value);
}
void OHAbility_StatusBarAddItemsRequest_Destroy(OHAbility_StatusBarAddItemsRequest *value) {
    oc_destroy(&oc_StatusBarAddItemsRequest, value);
}
static const OC_Field fields_StatusBarMenuActionData[] = {
    {"abilityName", offsetof(OHAbility_StatusBarMenuActionData, ability_name), OC_REQUIRED,
     &oc_string},
    {"moduleName", offsetof(OHAbility_StatusBarMenuActionData, module_name),
     offsetof(OHAbility_StatusBarMenuActionData, has_module_name), &oc_string},
    {"menuCode", offsetof(OHAbility_StatusBarMenuActionData, menu_code),
     offsetof(OHAbility_StatusBarMenuActionData, has_menu_code), &oc_string},
    {"notifyOnly", offsetof(OHAbility_StatusBarMenuActionData, notify_only),
     offsetof(OHAbility_StatusBarMenuActionData, has_notify_only), &oc_bool},
};
static const OC_Type oc_StatusBarMenuActionData = {
    OC_OBJECT, sizeof(OHAbility_StatusBarMenuActionData), fields_StatusBarMenuActionData, 4, NULL};
OHAbility_StatusBarMenuActionData *
OHAbility_StatusBarMenuActionData_Clone(const OHAbility_StatusBarMenuActionData *value) {
    return oc_clone(&oc_StatusBarMenuActionData, value);
}
void OHAbility_StatusBarMenuActionData_Clear(OHAbility_StatusBarMenuActionData *value) {
    oc_clear(&oc_StatusBarMenuActionData, value);
}
void OHAbility_StatusBarMenuActionData_Destroy(OHAbility_StatusBarMenuActionData *value) {
    oc_destroy(&oc_StatusBarMenuActionData, value);
}
static const OC_Field fields_StatusBarMenuItemData[] = {
    {"title", offsetof(OHAbility_StatusBarMenuItemData, title), OC_REQUIRED, &oc_string},
    {"menuCode", offsetof(OHAbility_StatusBarMenuItemData, menu_code),
     offsetof(OHAbility_StatusBarMenuItemData, has_menu_code), &oc_string},
    {"subMenu", offsetof(OHAbility_StatusBarMenuItemData, sub_menu),
     offsetof(OHAbility_StatusBarMenuItemData, has_sub_menu), &oc_list_VecStatusBarSubMenuItemData},
    {"menuAction", offsetof(OHAbility_StatusBarMenuItemData, menu_action),
     offsetof(OHAbility_StatusBarMenuItemData, has_menu_action), &oc_StatusBarMenuActionData},
    {"options", offsetof(OHAbility_StatusBarMenuItemData, options),
     offsetof(OHAbility_StatusBarMenuItemData, has_options), &oc_StatusBarMenuOptionsData},
};
static const OC_Type oc_StatusBarMenuItemData = {OC_OBJECT, sizeof(OHAbility_StatusBarMenuItemData),
                                                 fields_StatusBarMenuItemData, 5, NULL};
OHAbility_StatusBarMenuItemData *
OHAbility_StatusBarMenuItemData_Clone(const OHAbility_StatusBarMenuItemData *value) {
    return oc_clone(&oc_StatusBarMenuItemData, value);
}
void OHAbility_StatusBarMenuItemData_Clear(OHAbility_StatusBarMenuItemData *value) {
    oc_clear(&oc_StatusBarMenuItemData, value);
}
void OHAbility_StatusBarMenuItemData_Destroy(OHAbility_StatusBarMenuItemData *value) {
    oc_destroy(&oc_StatusBarMenuItemData, value);
}
static const OC_Field fields_StatusBarMenuOptionsData[] = {
    {"selected", offsetof(OHAbility_StatusBarMenuOptionsData, selected),
     offsetof(OHAbility_StatusBarMenuOptionsData, has_selected), &oc_bool},
    {"iconRgba", offsetof(OHAbility_StatusBarMenuOptionsData, icon_rgba),
     offsetof(OHAbility_StatusBarMenuOptionsData, has_icon_rgba), &oc_bytes},
    {"iconWidth", offsetof(OHAbility_StatusBarMenuOptionsData, icon_width),
     offsetof(OHAbility_StatusBarMenuOptionsData, has_icon_width), &oc_u32},
    {"iconHeight", offsetof(OHAbility_StatusBarMenuOptionsData, icon_height),
     offsetof(OHAbility_StatusBarMenuOptionsData, has_icon_height), &oc_u32},
};
static const OC_Type oc_StatusBarMenuOptionsData = {OC_OBJECT,
                                                    sizeof(OHAbility_StatusBarMenuOptionsData),
                                                    fields_StatusBarMenuOptionsData, 4, NULL};
OHAbility_StatusBarMenuOptionsData *
OHAbility_StatusBarMenuOptionsData_Clone(const OHAbility_StatusBarMenuOptionsData *value) {
    return oc_clone(&oc_StatusBarMenuOptionsData, value);
}
void OHAbility_StatusBarMenuOptionsData_Clear(OHAbility_StatusBarMenuOptionsData *value) {
    oc_clear(&oc_StatusBarMenuOptionsData, value);
}
void OHAbility_StatusBarMenuOptionsData_Destroy(OHAbility_StatusBarMenuOptionsData *value) {
    oc_destroy(&oc_StatusBarMenuOptionsData, value);
}
static const OC_Field fields_StatusBarSubMenuItemData[] = {
    {"subTitle", offsetof(OHAbility_StatusBarSubMenuItemData, sub_title), OC_REQUIRED, &oc_string},
    {"menuCode", offsetof(OHAbility_StatusBarSubMenuItemData, menu_code),
     offsetof(OHAbility_StatusBarSubMenuItemData, has_menu_code), &oc_string},
    {"menuAction", offsetof(OHAbility_StatusBarSubMenuItemData, menu_action), OC_REQUIRED,
     &oc_StatusBarMenuActionData},
    {"options", offsetof(OHAbility_StatusBarSubMenuItemData, options),
     offsetof(OHAbility_StatusBarSubMenuItemData, has_options), &oc_StatusBarMenuOptionsData},
};
static const OC_Type oc_StatusBarSubMenuItemData = {OC_OBJECT,
                                                    sizeof(OHAbility_StatusBarSubMenuItemData),
                                                    fields_StatusBarSubMenuItemData, 4, NULL};
OHAbility_StatusBarSubMenuItemData *
OHAbility_StatusBarSubMenuItemData_Clone(const OHAbility_StatusBarSubMenuItemData *value) {
    return oc_clone(&oc_StatusBarSubMenuItemData, value);
}
void OHAbility_StatusBarSubMenuItemData_Clear(OHAbility_StatusBarSubMenuItemData *value) {
    oc_clear(&oc_StatusBarSubMenuItemData, value);
}
void OHAbility_StatusBarSubMenuItemData_Destroy(OHAbility_StatusBarSubMenuItemData *value) {
    oc_destroy(&oc_StatusBarSubMenuItemData, value);
}
static const OC_Field fields_StatusBarUpdateMenuItemsRequest[] = {
    {"menuGroups", offsetof(OHAbility_StatusBarUpdateMenuItemsRequest, menu_groups), OC_REQUIRED,
     &oc_list_VecVecStatusBarMenuItemData},
};
static const OC_Type oc_StatusBarUpdateMenuItemsRequest = {
    OC_OBJECT, sizeof(OHAbility_StatusBarUpdateMenuItemsRequest),
    fields_StatusBarUpdateMenuItemsRequest, 1, NULL};
OHAbility_StatusBarUpdateMenuItemsRequest *OHAbility_StatusBarUpdateMenuItemsRequest_Clone(
    const OHAbility_StatusBarUpdateMenuItemsRequest *value) {
    return oc_clone(&oc_StatusBarUpdateMenuItemsRequest, value);
}
void OHAbility_StatusBarUpdateMenuItemsRequest_Clear(
    OHAbility_StatusBarUpdateMenuItemsRequest *value) {
    oc_clear(&oc_StatusBarUpdateMenuItemsRequest, value);
}
void OHAbility_StatusBarUpdateMenuItemsRequest_Destroy(
    OHAbility_StatusBarUpdateMenuItemsRequest *value) {
    oc_destroy(&oc_StatusBarUpdateMenuItemsRequest, value);
}
typedef struct {
    OHAbility_StatusBarAcknowledgement_Completion fn;
    void *data;
} Completion_StatusBarAcknowledgement;
static void completed_StatusBarAcknowledgement(int status, const void *value, const char *error,
                                               void *data) {
    Completion_StatusBarAcknowledgement *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Add = {
    "ohos.statusbar", "add", "ohos.statusbar.AddRequest", "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_Add(const OHAbility_StatusBarAddRequest *request,
                            const OHAbility_CallOptions *options,
                            OHAbility_StatusBarAcknowledgement_Completion completion,
                            void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Add, &oc_StatusBarAddRequest, &oc_StatusBarAcknowledgement,
                          request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Statusbar_AddPromise(napi_env env,
                                          const OHAbility_StatusBarAddRequest *request,
                                          const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Add, &oc_StatusBarAddRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_AddItems = {"ohos.statusbar", "add-items",
                                                       "ohos.statusbar.AddItemsRequest",
                                                       "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_AddItems(const OHAbility_StatusBarAddItemsRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_StatusBarAcknowledgement_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_AddItems, &oc_StatusBarAddItemsRequest, &oc_StatusBarAcknowledgement,
                 request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Statusbar_AddItemsPromise(napi_env env,
                                               const OHAbility_StatusBarAddItemsRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_AddItems, &oc_StatusBarAddItemsRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ExecutePredefined = {
    "ohos.statusbar", "execute-predefined", "ohos.statusbar.PredefinedRequest",
    "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_ExecutePredefined(const OHAbility_StatusBarPredefinedRequest *request,
                                          const OHAbility_CallOptions *options,
                                          OHAbility_StatusBarAcknowledgement_Completion completion,
                                          void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ExecutePredefined, &oc_StatusBarPredefinedRequest,
                          &oc_StatusBarAcknowledgement, request, options,
                          completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Statusbar_ExecutePredefinedPromise(napi_env env,
                                             const OHAbility_StatusBarPredefinedRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ExecutePredefined, &oc_StatusBarPredefinedRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_Remove = {
    "ohos.statusbar", "remove", "ohos.statusbar.RemoveRequest", "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_Remove(const OHAbility_StatusBarRemoveRequest *request,
                               const OHAbility_CallOptions *options,
                               OHAbility_StatusBarAcknowledgement_Completion completion,
                               void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Remove, &oc_StatusBarRemoveRequest, &oc_StatusBarAcknowledgement,
                          request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Statusbar_RemovePromise(napi_env env,
                                             const OHAbility_StatusBarRemoveRequest *request,
                                             const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Remove, &oc_StatusBarRemoveRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_UpdateIcon = {"ohos.statusbar", "update-icon",
                                                         "ohos.statusbar.UpdateIconRequest",
                                                         "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_UpdateIcon(const OHAbility_StatusBarUpdateIconRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_StatusBarAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_UpdateIcon, &oc_StatusBarUpdateIconRequest, &oc_StatusBarAcknowledgement,
                 request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Statusbar_UpdateIconPromise(napi_env env,
                                      const OHAbility_StatusBarUpdateIconRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UpdateIcon, &oc_StatusBarUpdateIconRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_UpdateMenu = {"ohos.statusbar", "update-menu",
                                                         "ohos.statusbar.UpdateMenuRequest",
                                                         "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_UpdateMenu(const OHAbility_StatusBarUpdateMenuRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_StatusBarAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_UpdateMenu, &oc_StatusBarUpdateMenuRequest, &oc_StatusBarAcknowledgement,
                 request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Statusbar_UpdateMenuPromise(napi_env env,
                                      const OHAbility_StatusBarUpdateMenuRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UpdateMenu, &oc_StatusBarUpdateMenuRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_UpdateMenuItems = {
    "ohos.statusbar", "update-menu-items", "ohos.statusbar.UpdateMenuItemsRequest",
    "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_UpdateMenuItems(const OHAbility_StatusBarUpdateMenuItemsRequest *request,
                                        const OHAbility_CallOptions *options,
                                        OHAbility_StatusBarAcknowledgement_Completion completion,
                                        void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_UpdateMenuItems, &oc_StatusBarUpdateMenuItemsRequest,
                          &oc_StatusBarAcknowledgement, request, options,
                          completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Statusbar_UpdateMenuItemsPromise(napi_env env,
                                           const OHAbility_StatusBarUpdateMenuItemsRequest *request,
                                           const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UpdateMenuItems, &oc_StatusBarUpdateMenuItemsRequest, request,
                      options, 0);
}
static const OHAbility_BridgeMethod method_UpdateTips = {"ohos.statusbar", "update-tips",
                                                         "ohos.statusbar.UpdateTipsRequest",
                                                         "ohos.statusbar.Acknowledgement"};
int OHAbility_Statusbar_UpdateTips(const OHAbility_StatusBarUpdateTipsRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_StatusBarAcknowledgement_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_StatusBarAcknowledgement *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_UpdateTips, &oc_StatusBarUpdateTipsRequest, &oc_StatusBarAcknowledgement,
                 request, options, completed_StatusBarAcknowledgement, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Statusbar_UpdateTipsPromise(napi_env env,
                                      const OHAbility_StatusBarUpdateTipsRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_UpdateTips, &oc_StatusBarUpdateTipsRequest, request, options, 0);
}
static int reply_IconClick(const bool *response, void *context) {
    return oc_reply(response, context);
}
static int reply_MenuClick(const bool *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_Statusbar_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "icon-click")) {
        if (!oc_named(request_type, response_type, "ohos.statusbar.IconClickEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_StatusBarIconClickEvent request = {0};
        int status = oc_decode(env, &oc_StatusBarIconClickEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_icon_click)
            handlers.on_icon_click(&request, reply_IconClick, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_StatusBarIconClickEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    if (!strcmp(event, "menu-click")) {
        if (!oc_named(request_type, response_type, "ohos.statusbar.MenuClickEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_StatusBarMenuClickEvent request = {0};
        int status = oc_decode(env, &oc_StatusBarMenuClickEvent, value, &request);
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
        oc_clear(&oc_StatusBarMenuClickEvent, &request);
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
int OHAbility_Statusbar_RegisterPlugin(const OHAbility_Statusbar_Handlers *callbacks,
                                       void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.statusbar", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
