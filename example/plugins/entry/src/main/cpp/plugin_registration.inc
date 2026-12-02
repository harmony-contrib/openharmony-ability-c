/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifdef OH_EXAMPLE_ACCESSIBILITY
#include <oh_ability_accessibility.h>
#endif
#ifdef OH_EXAMPLE_ACCOUNT
#include <oh_ability_account.h>
#endif
#ifdef OH_EXAMPLE_APP_CONTROL
#include <oh_ability_app_control.h>
#endif
#ifdef OH_EXAMPLE_AUDIO
#include <oh_ability_audio_plugin.h>
#endif
#ifdef OH_EXAMPLE_AUTOSTART
#include <oh_ability_autostart.h>
#endif
#ifdef OH_EXAMPLE_CLIPBOARD
#include <oh_ability_clipboard.h>
#endif
#ifdef OH_EXAMPLE_CONTINUATION
#include <oh_ability_continuation.h>
#endif
#ifdef OH_EXAMPLE_DEEP_LINK
#include <oh_ability_deep_link.h>
#endif
#ifdef OH_EXAMPLE_FAULT_INJECTION
#include <oh_ability_fault_injection.h>
#endif
#ifdef OH_EXAMPLE_FILES
#include <oh_ability_files.h>
#endif
#ifdef OH_EXAMPLE_GLOBAL_SHORTCUT
#include <oh_ability_global_shortcut.h>
#endif
#ifdef OH_EXAMPLE_MENU
#include <oh_ability_menu.h>
#endif
#ifdef OH_EXAMPLE_NOTIFICATION
#include <oh_ability_notification.h>
#endif
#ifdef OH_EXAMPLE_PERMISSION
#include <oh_ability_permission.h>
#endif
#ifdef OH_EXAMPLE_PROCESS
#include <oh_ability_process.h>
#endif
#ifdef OH_EXAMPLE_RESOURCE
#include <oh_ability_resource.h>
#endif
#ifdef OH_EXAMPLE_SCREENSHOT
#include <oh_ability_screenshot.h>
#endif
#ifdef OH_EXAMPLE_STATUSBAR
#include <oh_ability_statusbar.h>
#endif
#ifdef OH_EXAMPLE_SYSTEM_STATE
#include <oh_ability_system_state.h>
#endif
#ifdef OH_EXAMPLE_UPDATER
#include <oh_ability_updater.h>
#endif
#ifdef OH_EXAMPLE_URL
#include <oh_ability_url.h>
#endif
#ifdef OH_EXAMPLE_WEBVIEW
#include <oh_ability_webview.h>
#endif
#ifdef OH_EXAMPLE_WINDOW
#include <oh_ability_window.h>
#endif
#ifdef OH_EXAMPLE_MENU
static void menu_clicked(const OHAbility_MenuClickEvent *, OHAbility_Menu_MenuClickReply, void *, void *);
static void menu_opened(const OHAbility_MenuOpenEvent *, OHAbility_Menu_MenuOpenReply, void *, void *);
#endif
static int register_plugins(void) {
    int status = 0;
#ifdef OH_EXAMPLE_ACCESSIBILITY
    if ((status = OHAbility_Accessibility_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_ACCOUNT
    if ((status = OHAbility_Account_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_APP_CONTROL
    if ((status = OHAbility_AppControl_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_AUDIO
    if ((status = OHAbility_Audio_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_AUTOSTART
    if ((status = OHAbility_Autostart_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_CLIPBOARD
    if ((status = OHAbility_Clipboard_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_DEEP_LINK
    if ((status = OHAbility_DeepLink_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_FAULT_INJECTION
    if ((status = OHAbility_FaultInjection_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_FILES
    if ((status = OHAbility_Files_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_GLOBAL_SHORTCUT
    if ((status = OHAbility_GlobalShortcut_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_MENU
    if ((status = OHAbility_Menu_RegisterPlugin(&(OHAbility_Menu_Handlers){.on_menu_click=menu_clicked,.on_menu_open=menu_opened}, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_NOTIFICATION
    if ((status = OHAbility_Notification_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_PERMISSION
    if ((status = OHAbility_Permission_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_PROCESS
    if ((status = OHAbility_Process_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_RESOURCE
    if ((status = OHAbility_Resource_RegisterPlugin()) != 0) return status;
#endif
#ifdef OH_EXAMPLE_STATUSBAR
    if ((status = OHAbility_Statusbar_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_SYSTEM_STATE
    if ((status = OHAbility_SystemState_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_UPDATER
    if ((status = OHAbility_Updater_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_URL
    if ((status = OHAbility_Url_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_WEBVIEW
    if ((status = OHAbility_Webview_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
#ifdef OH_EXAMPLE_WINDOW
    if ((status = OHAbility_Window_RegisterPlugin(NULL, NULL)) != 0) return status;
#endif
    return status;
}
