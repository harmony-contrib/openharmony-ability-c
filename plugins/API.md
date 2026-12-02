# C plugin route reference

Generated contract inventory: named N-API objects match the paired Rust/ArkTS checkout.

## accessibility

ID: `ohos.accessibility`. Execution: `AsyncBridge`. Header: `oh_ability_accessibility.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `announce-live` | `OHAbility_AccessibilityLiveAnnouncement` | `OHAbility_AccessibilityEventAcknowledgement` | host default |
| `get-font-scale` | `OHAbility_AccessibilityGetFontScaleRequest` | `OHAbility_AccessibilityGetFontScaleResponse` | host default |
| `is-open-accessibility` | `OHAbility_AccessibilityIsOpenRequest` | `OHAbility_AccessibilityIsOpenResponse` | host default |
| `is-touch-explore-enabled` | `OHAbility_AccessibilityIsTouchExploreRequest` | `OHAbility_AccessibilityIsTouchExploreResponse` | host default |
| `observe-reduce-motion` | `OHAbility_AccessibilityMotionRequest` | `OHAbility_AccessibilityEventAcknowledgement` | host default |
| `send-event` | `OHAbility_AccessibilitySendEventRequest` | `OHAbility_AccessibilityEventAcknowledgement` | host default |
| `stop-observing-reduce-motion` | `OHAbility_AccessibilityMotionRequest` | `OHAbility_AccessibilityEventAcknowledgement` | host default |
| `subscribe-state-change` | `OHAbility_AccessibilitySubscribeRequest` | `OHAbility_AccessibilitySubscribeResponse` | host default |
| `unsubscribe-state-change` | `OHAbility_AccessibilityUnsubscribeRequest` | `OHAbility_AccessibilityUnsubscribeResponse` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `accessibility-state-changed` | `OHAbility_AccessibilityStateChangedEvent` | `OHAbility_AccessibilityEventAcknowledgement` |
| `subscriptions-ready` | `OHAbility_AccessibilitySubscriptionsRequest` | `OHAbility_AccessibilitySubscriptions` |
| `reduce-motion-changed` | `OHAbility_AccessibilityMotionState` | `OHAbility_AccessibilityEventAcknowledgement` |

## account

ID: `ohos.account`. Execution: `AsyncBridge`. Header: `oh_ability_account.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `login` | `OHAbility_AccountLoginRequest` | `OHAbility_AccountLoginResponse` | 300s |
| `logout` | `OHAbility_AccountLogoutRequest` | `OHAbility_AccountLogoutResponse` | host default |
| `silentLogin` | `OHAbility_AccountLoginRequest` | `OHAbility_AccountLoginResponse` | host default |

## app-control

ID: `ohos.app-control`. Execution: `MainThreadSyncBridge`. Header: `oh_ability_app_control.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `hide-ability` | `OHAbility_HideAbilityRequest` | `OHAbility_HideAbilityResponse` | host default |
| `restart` | `OHAbility_AppControlRestartRequest` | `OHAbility_AppControlRestartResponse` | host default |
| `set-color-mode` | `OHAbility_SetColorModeRequest` | `OHAbility_SetColorModeResponse` | host default |
| `show-ability` | `OHAbility_ShowAbilityRequest` | `OHAbility_ShowAbilityResponse` | host default |
| `terminate` | `OHAbility_TerminateRequest` | `OHAbility_TerminateResponse` | host default |

## audio

ID: `ohos.audio`. Execution: `AsyncBridge`. Header: `oh_ability_audio_plugin.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `update` | `OHAbility_AudioUpdatePayload` | `OHAbility_AudioUpdateResponse` | host default |

## autostart

ID: `ohos.autostart`. Execution: `AsyncBridge`. Header: `oh_ability_autostart.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `disable` | `OHAbility_AutostartDisableRequest` | `OHAbility_AutostartAcknowledgement` | host default |
| `enable` | `OHAbility_AutostartEnableRequest` | `OHAbility_AutostartAcknowledgement` | host default |
| `is-enabled` | `OHAbility_AutostartIsEnabledRequest` | `OHAbility_AutostartIsEnabledResponse` | host default |

## clipboard

ID: `ohos.clipboard`. Execution: `AsyncBridge`. Header: `oh_ability_clipboard.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|

## deep-link

ID: `ohos.deep-link`. Execution: `AsyncBridge`. Header: `oh_ability_deep_link.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `get-initial-uri` | `OHAbility_DeepLinkGetUriRequest` | `OHAbility_DeepLinkGetUriResponse` | host default |
| `get-latest-uri` | `OHAbility_DeepLinkGetUriRequest` | `OHAbility_DeepLinkGetUriResponse` | host default |

## fault-injection

ID: `ohos.fault-injection`. Execution: `AsyncBridge`. Header: `oh_ability_fault_injection.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `clear` | `OHAbility_FaultNoopRequest` | `OHAbility_FaultInjectionAck` | host default |
| `disable` | `OHAbility_FaultNoopRequest` | `OHAbility_FaultInjectionAck` | host default |
| `enable` | `OHAbility_FaultNoopRequest` | `OHAbility_FaultInjectionAck` | host default |
| `set-rule` | `OHAbility_FaultRuleWire` | `OHAbility_FaultInjectionAck` | host default |

## files

ID: `ohos.files`. Execution: `AsyncBridge`. Header: `oh_ability_files.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `file-dialog` | `OHAbility_FileDialogOptions` | `OHAbility_FileDialogResponse` | 300s |
| `get-file-icon` | `OHAbility_FileIconRequest` | `OHAbility_FileIconResponse` | 30s |
| `trash-item` | `OHAbility_TrashItemRequest` | `OHAbility_TrashItemResponse` | host default |

## global-shortcut

ID: `ohos.global-shortcut`. Execution: `AsyncBridge`. Header: `oh_ability_global_shortcut.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `register` | `OHAbility_ShortcutRegisterRequest` | `OHAbility_ShortcutAcknowledgement` | host default |
| `unregister` | `OHAbility_ShortcutUnregisterRequest` | `OHAbility_ShortcutAcknowledgement` | host default |
| `unregister-all` | `OHAbility_ShortcutUnregisterAllRequest` | `OHAbility_ShortcutAcknowledgement` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `on-shortcut-triggered` | `OHAbility_ShortcutTriggeredEvent` | `bool` |

## menu

ID: `ohos.menu`. Execution: `AsyncBridge`. Header: `oh_ability_menu.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `execute-predefined` | `OHAbility_MenuPredefinedRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `popup` | `OHAbility_MenuPopupRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `popup-commands` | `OHAbility_MenuPopupCommandsRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `popup-items` | `OHAbility_MenuPopupItemsRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `popup-menubar` | `OHAbility_MenuPopupMenubarRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `set-menubar` | `OHAbility_MenuSetMenubarRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `set-menubar-items` | `OHAbility_MenuSetMenubarItemsRequest` | `OHAbility_MenuAcknowledgement` | host default |
| `set-menubar-visible` | `OHAbility_MenuSetVisibleRequest` | `OHAbility_MenuAcknowledgement` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `menu-click` | `OHAbility_MenuClickEvent` | `bool` |
| `menu-open` | `OHAbility_MenuOpenEvent` | `bool` |
| `menu-close` | `OHAbility_MenuCloseEvent` | `bool` |

## navigation

ID: `ohos.navigation`. Execution: `AsyncBridge`. Header: `oh_ability_navigation.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `close-tabs` | `OHAbility_NavigationCloseTabsRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `pop-window` | `OHAbility_NavigationPopWindowRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `push-window` | `OHAbility_NavigationPushWindowRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `select-tab` | `OHAbility_NavigationSelectTabRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `set-bar-items` | `OHAbility_NavigationSetBarItemsRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `set-stack` | `OHAbility_NavigationSetStackRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `set-tab-badge` | `OHAbility_NavigationSetTabBadgeRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `set-tab-title` | `OHAbility_NavigationSetTabTitleRequest` | `OHAbility_NavigationAcknowledgement` | host default |
| `set-tabs` | `OHAbility_NavigationSetTabsRequest` | `OHAbility_NavigationAcknowledgement` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `tab-selected` | `OHAbility_NavigationTabSelectedEvent` | `OHAbility_NavigationEventAcknowledgement` |
| `window-popped` | `OHAbility_NavigationWindowPoppedEvent` | `OHAbility_NavigationEventAcknowledgement` |
| `stack-popped` | `OHAbility_NavigationStackPoppedEvent` | `OHAbility_NavigationEventAcknowledgement` |
| `bar-item-clicked` | `OHAbility_NavigationBarItemClickedEvent` | `OHAbility_NavigationEventAcknowledgement` |

## notification

ID: `ohos.notification`. Execution: `AsyncBridge`. Header: `oh_ability_notification.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `dismiss` | `OHAbility_DismissNotificationRequest` | `OHAbility_NotificationAcknowledgement` | host default |
| `dismiss-all` | `OHAbility_NotificationEmptyRequest` | `OHAbility_NotificationAcknowledgement` | host default |
| `parse-response` | `OHAbility_NotificationResponseRequest` | `OHAbility_NotificationResponse` | host default |
| `set-badge` | `OHAbility_SetBadgeRequest` | `OHAbility_NotificationAcknowledgement` | host default |
| `show` | `OHAbility_ShowNotificationRequest` | `OHAbility_NotificationAcknowledgement` | 120s |

## permission

ID: `ohos.permission`. Execution: `AsyncBridge`. Header: `oh_ability_permission.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `request` | `OHAbility_PermissionRequestPayload` | `OHAbility_PermissionResponsePayload` | 60s |

## process

ID: `ohos.process`. Execution: `AsyncBridge`. Header: `oh_ability_process.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `restart` | `OHAbility_RestartRequest` | `OHAbility_RestartResponse` | host default |

## resource

ID: `ohos.resource`. Execution: `AsyncBridge`. Header: `oh_ability_resource.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|

Inbound `resource-manager-ready` converts `ohos.resource.ResourceManagerRef` to a native manager and responds with `ohos.resource.ResourceManagerReadyResponse`. Use Acquire/Visit/Release; no platform N-API value is retained.

## statusbar

ID: `ohos.statusbar`. Execution: `AsyncBridge`. Header: `oh_ability_statusbar.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `add` | `OHAbility_StatusBarAddRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `add-items` | `OHAbility_StatusBarAddItemsRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `execute-predefined` | `OHAbility_StatusBarPredefinedRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `remove` | `OHAbility_StatusBarRemoveRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `update-icon` | `OHAbility_StatusBarUpdateIconRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `update-menu` | `OHAbility_StatusBarUpdateMenuRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `update-menu-items` | `OHAbility_StatusBarUpdateMenuItemsRequest` | `OHAbility_StatusBarAcknowledgement` | host default |
| `update-tips` | `OHAbility_StatusBarUpdateTipsRequest` | `OHAbility_StatusBarAcknowledgement` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `icon-click` | `OHAbility_StatusBarIconClickEvent` | `bool` |
| `menu-click` | `OHAbility_StatusBarMenuClickEvent` | `bool` |

## system-state

ID: `ohos.system-state`. Execution: `AsyncBridge`. Header: `oh_ability_system_state.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `cancel-suspend-delay` | `OHAbility_CancelSuspendDelayRequest` | `OHAbility_CancelSuspendDelayResponse` | host default |
| `get-available-area` | `OHAbility_GetAvailableAreaRequest` | `OHAbility_GetAvailableAreaResponse` | host default |
| `get-bundle-code-dir` | `OHAbility_GetBundleCodeDirRequest` | `OHAbility_GetBundleCodeDirResponse` | host default |
| `get-displays` | `OHAbility_GetDisplaysRequest` | `OHAbility_GetDisplaysResponse` | host default |
| `get-locale-region` | `OHAbility_GetLocaleRegionRequest` | `OHAbility_GetLocaleRegionResponse` | host default |
| `get-network-status` | `OHAbility_GetNetworkStatusRequest` | `OHAbility_GetNetworkStatusResponse` | host default |
| `get-package-info` | `OHAbility_GetPackageInfoRequest` | `OHAbility_GetPackageInfoResponse` | host default |
| `get-power-status` | `OHAbility_GetPowerStatusRequest` | `OHAbility_GetPowerStatusResponse` | host default |
| `get-thermal-level` | `OHAbility_GetThermalLevelRequest` | `OHAbility_GetThermalLevelResponse` | host default |
| `preferred-languages` | `OHAbility_PreferredLanguagesRequest` | `OHAbility_PreferredLanguagesResponse` | host default |
| `prevent-sleep` | `OHAbility_PreventSleepRequest` | `OHAbility_PreventSleepResponse` | host default |
| `release-sleep` | `OHAbility_ReleaseSleepRequest` | `OHAbility_ReleaseSleepResponse` | host default |
| `request-suspend-delay` | `OHAbility_SuspendDelayRequest` | `OHAbility_SuspendDelayResponse` | host default |
| `resolve-proxy` | `OHAbility_ResolveProxyRequest` | `OHAbility_ResolveProxyResponse` | host default |
| `set-app-preferred-language` | `OHAbility_SetAppPreferredLanguageRequest` | `OHAbility_SetAppPreferredLanguageResponse` | host default |
| `set-now-playing` | `OHAbility_SetNowPlayingRequest` | `OHAbility_SetNowPlayingResponse` | host default |

| Reverse event | Native request | Native response |
|---|---|---|
| `state-changed` | `OHAbility_SystemStateChangedEvent` | `bool` |
| `media-command` | `OHAbility_MediaCommandEvent` | `bool` |

## updater

ID: `ohos.updater`. Execution: `AsyncBridge`. Header: `oh_ability_updater.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `check` | `OHAbility_UpdaterCheckRequest` | `OHAbility_UpdaterCheckResponse` | host default |
| `downloadAndInstall` | `OHAbility_UpdaterDownloadAndInstallRequest` | `OHAbility_UpdaterDownloadAndInstallResponse` | host default |

## url

ID: `ohos.url`. Execution: `AsyncBridge`. Header: `oh_ability_url.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `check-scheme` | `OHAbility_UrlSchemeRequest` | `OHAbility_UrlSchemeResponse` | host default |
| `open-file` | `OHAbility_UrlOpenFileRequest` | `OHAbility_UrlOpenResponse` | host default |
| `open-url` | `OHAbility_UrlOpenRequest` | `OHAbility_UrlOpenResponse` | host default |
| `reveal-in-dir` | `OHAbility_UrlRevealRequest` | `OHAbility_UrlOpenResponse` | host default |

## webview

ID: `ohos.webview`. Execution: `AsyncBridge`. Header: `oh_ability_webview.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `can-go-back` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewBooleanResponse` | host default |
| `can-go-forward` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewBooleanResponse` | host default |
| `capture-webview` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewCaptureResponse` | 60s |
| `clear-all-browsing-data` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `clear-cookies` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `configure-native` | `OHAbility_NativeWebviewSettings` | `OHAbility_WebviewAcknowledgement` | host default |
| `cookies-details` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewCookiesResponse` | host default |
| `cookies-with-url` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewStringResponse` | host default |
| `create` | `OHAbility_WebviewCreateRequest` | `OHAbility_WebviewCreateResponse` | host default |
| `create-native` | `OHAbility_WebviewNativeCreateRequest` | `OHAbility_WebviewCreateResponse` | host default |
| `create-pdf` | `OHAbility_WebviewPrintRequest` | `OHAbility_WebviewPrintResponse` | host default |
| `default-clear-cookies` | `OHAbility_WebviewDefaultStoreRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `default-clear-http-auth` | `OHAbility_WebviewDefaultStoreRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `default-clear-resource-cache` | `OHAbility_WebviewDefaultStoreRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `default-clear-web-storage` | `OHAbility_WebviewDefaultStoreRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `default-cookies` | `OHAbility_WebviewDefaultStoreRequest` | `OHAbility_WebviewCookiesResponse` | host default |
| `default-set-cookie` | `OHAbility_WebviewDefaultSetCookieRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `evaluate-async-script` | `OHAbility_WebviewScriptRequest` | `OHAbility_WebviewAsyncScriptResponse` | 60s |
| `evaluate-script` | `OHAbility_WebviewScriptRequest` | `OHAbility_WebviewScriptResponse` | host default |
| `focus` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `get-url` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewStringResponse` | host default |
| `go-back` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `go-forward` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `load-html` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `load-url` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `pick-color` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewPickColorResponse` | 60s |
| `print` | `OHAbility_WebviewPrintRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `register-https-intercept` | `OHAbility_WebviewRegisterHttpsInterceptRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `reload` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `reload-ignore-cache` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `remove` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `resolve-download` | `OHAbility_WebviewResolveDownloadRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `resolve-http-auth` | `OHAbility_WebviewResolveHttpAuthRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `resolve-permission-request` | `OHAbility_WebviewResolvePermissionRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `resolve-ssl-error` | `OHAbility_WebviewResolveSslErrorRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `restore-state` | `OHAbility_WebviewRestoreStateRequest` | `OHAbility_WebviewBooleanResponse` | host default |
| `serialize-state` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewStateResponse` | host default |
| `set-audio-muted` | `OHAbility_WebviewAudioMutedRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-background-color` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-bounds` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-cookie` | `OHAbility_WebviewSetCookieRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-pointer-events` | `OHAbility_WebviewPointerEventsRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-user-agent` | `OHAbility_WebviewUserAgentRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-viewport` | `OHAbility_WebviewViewportRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-visible` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-web-debugging-access` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `set-zoom` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `stop-loading` | `OHAbility_WebviewControllerRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `update-document-options` | `OHAbility_WebviewDocumentOptionsRequest` | `OHAbility_WebviewAcknowledgement` | host default |
| `web-page-snapshot` | `OHAbility_WebviewSnapshotRequest` | `OHAbility_WebviewSnapshotResponse` | 60s |

| Reverse event | Native request | Native response |
|---|---|---|
| `seal-engine-schemes` | `OHAbility_WebviewEngineLifecycleEvent` | `OHAbility_WebviewEngineLifecycleResponse` |
| `before-engine-init` | `OHAbility_WebviewEngineLifecycleEvent` | `OHAbility_WebviewEngineLifecycleResponse` |
| `engine-initialized` | `OHAbility_WebviewEngineLifecycleEvent` | `OHAbility_WebviewEngineLifecycleResponse` |
| `native-controller-attached` | `OHAbility_NativeWebviewControllerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `native-controller-removed` | `OHAbility_NativeWebviewControllerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `native-event` | `OHAbility_NativeWebviewEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `native-key-event` | `OHAbility_NativeWebviewKeyEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `controller-attached` | `OHAbility_WebviewControllerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `controller-removed` | `OHAbility_WebviewControllerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `navigation-request` | `OHAbility_WebviewNavigationRequest` | `OHAbility_WebviewNavigationResponse` |
| `new-window-request` | `OHAbility_WebviewNewWindowRequest` | `OHAbility_WebviewNewWindowResponse` |
| `drag-enter` | `OHAbility_WebviewDragEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `drag-over` | `OHAbility_WebviewDragEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `drag-leave` | `OHAbility_WebviewDragEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `drag-drop` | `OHAbility_WebviewDropEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `pointer-down` | `OHAbility_WebviewPointerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `page-begin` | `OHAbility_WebviewPageEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `page-end` | `OHAbility_WebviewPageEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `load-error` | `OHAbility_WebviewLoadErrorEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `download-start` | `OHAbility_WebviewDownloadStartRequest` | `OHAbility_WebviewDownloadStartResponse` |
| `download-end` | `OHAbility_WebviewDownloadEndEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `title-change` | `OHAbility_WebviewTitleChangeEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `print-state` | `OHAbility_WebviewPrintStateEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `https-intercept` | `OHAbility_WebviewHttpsInterceptRequest` | `OHAbility_WebviewHttpsInterceptResponse` |
| `audio-state-changed` | `OHAbility_WebviewAudioStateEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `window-exit` | `OHAbility_WebviewControllerEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `render-exited` | `OHAbility_WebviewRenderExitedEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `permission-request` | `OHAbility_WebviewPermissionRequestEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `http-auth-request` | `OHAbility_WebviewHttpAuthRequestEvent` | `OHAbility_WebviewEventAcknowledgement` |
| `ssl-error` | `OHAbility_WebviewSslErrorEvent` | `OHAbility_WebviewEventAcknowledgement` |

## window

ID: `ohos.window`. Execution: `AsyncBridge`. Header: `oh_ability_window.h`.

| Action | Native request | Native response | Default timeout |
|---|---|---|---|
| `create-os-window` | `OHAbility_WindowCreateRequest` | `OHAbility_WindowCreateResponse` | host default |
| `destroy-window` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `focus` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `get-avoid-area` | `OHAbility_AvoidAreaRequest` | `OHAbility_AvoidAreaResponse` | host default |
| `get-geometry-on-display` | `OHAbility_WindowIdRequest` | `OHAbility_WindowDisplayGeometry` | host default |
| `get-real-window-id` | `OHAbility_WindowIdRequest` | `OHAbility_RealWindowIdResponse` | host default |
| `get-title-button-rect` | `OHAbility_WindowIdRequest` | `OHAbility_WindowTitleButtonRectResponse` | host default |
| `get-window-stack` | `OHAbility_WindowStackRequest` | `OHAbility_WindowStackResponse` | host default |
| `is-maximized` | `OHAbility_WindowIdRequest` | `OHAbility_WindowStateResponse` | host default |
| `is-minimized` | `OHAbility_WindowIdRequest` | `OHAbility_WindowStateResponse` | host default |
| `maximize` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `minimize` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `move-to` | `OHAbility_WindowMoveRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `recover` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `request-user-attention` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `resize` | `OHAbility_WindowResizeRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `restore` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-background-color` | `OHAbility_WindowColorRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-blur` | `OHAbility_WindowBlurRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-bounds-on-display` | `OHAbility_WindowDisplayBoundsRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-cursor-icon` | `OHAbility_CursorIconRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-cursor-visible` | `OHAbility_CursorVisibleRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-custom-cursor` | `OHAbility_CustomCursorRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-decoration-flags` | `OHAbility_DecorationFlagsRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-decorations` | `OHAbility_WindowDecorationsRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-draggable` | `OHAbility_WindowDraggableRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-focusable` | `OHAbility_WindowFocusableRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-fullscreen` | `OHAbility_WindowFullscreenRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-ime-position` | `OHAbility_ImePositionRequest` | `OHAbility_ImePositionResponse` | host default |
| `set-input-region` | `OHAbility_WindowInputRegionRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-keep-screen-on` | `OHAbility_WindowKeepScreenOnRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-limits` | `OHAbility_WindowLimitsRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-privacy-mode` | `OHAbility_WindowPrivacyRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-shadow` | `OHAbility_WindowShadowRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-status-bar` | `OHAbility_WindowStatusBarRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-title` | `OHAbility_WindowTitleRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-topmost` | `OHAbility_WindowTopmostRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-touchable` | `OHAbility_WindowTouchableRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `set-window-icon` | `OHAbility_WindowIconRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `show` | `OHAbility_WindowIdRequest` | `OHAbility_WindowAcknowledgement` | host default |
| `show-prompt` | `OHAbility_WindowPromptRequest` | `OHAbility_WindowPromptResponse` | 300s |
| `show-prompt-choice` | `OHAbility_WindowPromptChoiceRequest` | `OHAbility_WindowPromptChoiceResponse` | 300s |

| Reverse event | Native request | Native response |
|---|---|---|
| `move-requested` | `OHAbility_WindowMoveRequested` | `OHAbility_WindowMoveResponse` |
| `close-requested` | `OHAbility_WindowCloseRequested` | `OHAbility_WindowCloseResponse` |
