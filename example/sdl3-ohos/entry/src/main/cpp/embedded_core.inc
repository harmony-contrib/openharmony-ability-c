/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Included only by the patched upstream SDL_openharmony.c. The normal SDL
 * platform services below remain upstream implementations; host ownership differs. */
int SDL_OpenHarmonyEmbeddedRegister(napi_env env, napi_value exports) {
    napi_property_descriptor desc = {
        .utf8name = "configureSdl",
        .method = SDL_JS_ProvideArkTSObjects,
        .attributes = napi_default,
    };
    return napi_define_properties(env, exports, 1, &desc) == napi_ok ? 0 : -1;
}

void SDL_OpenHarmonyEmbeddedDispose(napi_env env) {
    if (env && embedded_ime_attached && ime_controller_ref) {
        napi_value controller = GetNapiRefValue(env, ime_controller_ref);
        napi_value insert[] = {CreateNapiString(env, "insertText"),
                               GetNapiRefValue(env, on_insert_text_ref)};
        napi_value del[] = {CreateNapiString(env, "deleteLeft"),
                            GetNapiRefValue(env, on_delete_left_ref)};
        CallNapiMethod(env, controller, "off", SDL_arraysize(insert), insert);
        CallNapiMethod(env, controller, "off", SDL_arraysize(del), del);
        CallNapiMethod(env, controller, "detach", 0, NULL);
        embedded_ime_attached = false;
    }
    embedded_closing = true;
    ++embedded_generation;
    if (embedded_display_listener != UINT32_MAX) {
        OH_NativeDisplayManager_UnregisterDisplayChangeListener(embedded_display_listener);
        embedded_display_listener = UINT32_MAX;
    }
    napi_threadsafe_function *functions[] = {
        &syslocalechanged_threadsafefn,
        &req_permissions_threadsafefn,
        &open_url_threadsafefn,
        &change_sysbars_threadsafefn,
        &change_screensaver_threadsafefn,
        &show_screenkeyboard_threadsafefn,
        &hide_screenkeyboard_threadsafefn,
        &change_mouseptr_threadsafefn,
    };
    for (size_t i = 0; i < SDL_arraysize(functions); i++) {
        if (*functions[i]) {
            napi_release_threadsafe_function(*functions[i], napi_tsfn_abort);
            *functions[i] = NULL;
        }
    }
    napi_ref *references[] = {&ability_object_ref, &atmanager_ref, &window_ref,
                              &ime_controller_ref, &pointer_ref,   &on_insert_text_ref,
                              &on_delete_left_ref, &i18nsystem_ref};
    for (size_t i = 0; i < SDL_arraysize(references); i++) {
        if (*references[i]) {
            if (env) napi_delete_reference(env, *references[i]);
            *references[i] = NULL;
        }
    }
    if (native_resource_mgr) {
        OH_ResourceManager_ReleaseNativeResourceManager(native_resource_mgr);
        native_resource_mgr = NULL;
    }
    SDL_free(system_locale);
    system_locale = NULL;
}

void SDL_OpenHarmonyEmbeddedConfiguration(napi_env env) {
    if (!embedded_closing && UpdateSystemLocale(env))
        SDL_SendLocaleChangedEvent();
}

int SDL_OpenHarmonyEmbeddedServiceState(napi_env env, bool *visible, bool *keep_on) {
    if (embedded_closing)
        return -1;
    napi_value pointer = GetNapiRefValue(env, pointer_ref);
    napi_value window = GetNapiRefValue(env, window_ref);
    napi_value properties = CallNapiMethod(env, window, "getWindowProperties", 0, NULL);
    napi_value cursor = CallNapiMethod(env, pointer, "isPointerVisibleSync", 0, NULL);
    if (!properties || !cursor)
        return -1;
    return napi_get_value_bool(env, cursor, visible) == napi_ok &&
                   napi_get_value_bool(env, GetNapiObjField(env, properties, "isKeepScreenOn"),
                                       keep_on) == napi_ok
               ? 0
               : -1;
}

static void embedded_reset_requests(napi_env env);

/* Called while the host window is alive, after SDL's queued requests are no longer needed. */
void SDL_OpenHarmonyEmbeddedRestoreServices(napi_env env) {
    if (!env || embedded_closing || !pointer_ref || !window_ref)
        return;
    embedded_reset_requests(env);
    napi_value cursor[] = {GetNapiBoolean(env, embedded_saved_cursor)};
    CallNapiMethod(env, GetNapiRefValue(env, pointer_ref), "setPointerVisibleSync", 1, cursor);
    napi_value screen[] = {GetNapiBoolean(env, embedded_saved_keep_on),
                           CreateNapiFunction(env, NULL, SDL_JS_ChangeScreenSaverResult, NULL)};
    CallNapiMethod(env, GetNapiRefValue(env, window_ref), "setWindowKeepScreenOn", 2, screen);
}

static void embedded_reset_requests(napi_env env) {
    ++embedded_generation;
    struct Service {
        napi_threadsafe_function *function;
        const char *name;
        napi_threadsafe_function_call_js call;
    } services[] = {
        {&syslocalechanged_threadsafefn, "SDL_SystemLocaleChanged", CallJSSystemLocaleChanged},
        {&req_permissions_threadsafefn, "SDL_RequestOpenHarmonyPermission",
         CallJSRequestPermissions},
        {&open_url_threadsafefn, "SDL_OpenHarmonyOpenURL", CallJSOpenURL},
        {&change_sysbars_threadsafefn, "SDL_OpenHarmonyChangeSystemBars", CallJSChangeSysBars},
        {&change_screensaver_threadsafefn, "SDL_OpenHarmonyChangeScreenSaver",
         CallJSChangeScreenSaver},
        {&show_screenkeyboard_threadsafefn, "SDL_OpenHarmonyShowScreenKeyboard",
         CallJSShowScreenKeyboard},
        {&hide_screenkeyboard_threadsafefn, "SDL_OpenHarmonyHideScreenKeyboard",
         CallJSHideScreenKeyboard},
        {&change_mouseptr_threadsafefn, "SDL_OpenHarmonyChangeMousePointer",
         CallJSChangeMousePointer},
    };
    for (size_t i = 0; i < SDL_arraysize(services); i++) {
        if (*services[i].function)
            napi_release_threadsafe_function(*services[i].function, napi_tsfn_abort);
        *services[i].function =
            CreateNapiThreadsafeFunction(env, services[i].name, services[i].call);
    }
    if (env && embedded_ime_attached && ime_controller_ref) {
        napi_value controller = GetNapiRefValue(env, ime_controller_ref);
        napi_value insert[] = {CreateNapiString(env, "insertText"),
                               GetNapiRefValue(env, on_insert_text_ref)};
        napi_value del[] = {CreateNapiString(env, "deleteLeft"),
                            GetNapiRefValue(env, on_delete_left_ref)};
        CallNapiMethod(env, controller, "off", SDL_arraysize(insert), insert);
        CallNapiMethod(env, controller, "off", SDL_arraysize(del), del);
        CallNapiMethod(env, controller, "detach", 0, NULL);
        embedded_ime_attached = false;
    }
}

bool SDL_OpenHarmonyEmbeddedIsConfigured(void) { return !embedded_closing; }
