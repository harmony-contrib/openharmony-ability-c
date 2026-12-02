#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
"""Create a marked embedding build from one pinned official SDL source tree."""
import argparse
from pathlib import Path
import shutil

p = argparse.ArgumentParser()
p.add_argument('--source', type=Path, required=True)
p.add_argument('--output', type=Path, required=True)
a = p.parse_args()
if not a.output.exists():
    shutil.copytree(a.source, a.output, ignore=shutil.ignore_patterns('.git'))

def patch(name, changes):
    text = (a.source / name).read_text()
    for before, after in changes:
        if text.count(before) != 1:
            raise SystemExit(f'Pinned SDL source mismatch: {name}: {before[:90]}')
        text = text.replace(before, after, 1)
    (a.output / name).write_text('/* Modified for the ability-c embedded example; see patch_sdl.py. */\n' + text)

patch('src/core/openharmony/SDL_openharmony.c', [
    ('static SDL_DisplayOrientation device_orientation = SDL_ORIENTATION_PORTRAIT;',
     'static SDL_DisplayOrientation device_orientation = SDL_ORIENTATION_PORTRAIT;\n'
     'void SDL_OpenHarmonyEmbeddedDispose(napi_env);\nstatic bool embedded_closing = true;\nstatic Uint64 embedded_generation = 0;\nstatic bool embedded_ime_attached = false;\nstatic bool embedded_saved_cursor = true, embedded_saved_keep_on = false;\nstatic uint32_t embedded_display_listener = UINT32_MAX;'),
    ('SDL_assert(!native_resource_mgr);  // don\'t call this more than once!',
     'if (native_resource_mgr) { if (SDL_WasInit(0)) { napi_throw_error(env, NULL, "SDL host is still running"); return NULL; } SDL_OpenHarmonyEmbeddedDispose(env); }'),
    ('#define expected_argc 5', '#define expected_argc 6'),
    ('        exit(1);\n    }\n    #undef expected_argc',
     '        napi_throw_error(env, NULL, "configureSdl requires six platform objects");\n        return NULL;\n    }\n    #undef expected_argc'),
    ('    TakeOverUIAbility(env, ability);',
     '    /* The enclosing NativeAbility owns all lifecycle methods. */\n'
     '    embedded_closing = false; ++embedded_generation;\n    napi_create_reference(env, argv[5], 1, &window_ref);\n    napi_get_value_bool(env, CallNapiMethod(env, pointer, "isPointerVisibleSync", 0, NULL), &embedded_saved_cursor);\n    napi_value props = CallNapiMethod(env, argv[5], "getWindowProperties", 0, NULL);\n    napi_get_value_bool(env, GetNapiObjField(env, props, "isKeepScreenOn"), &embedded_saved_keep_on);'),
    ('    uint32_t display_change_listener_idx = 0;\n    OH_NativeDisplayManager_RegisterDisplayChangeListener(OnDisplayChangeCallback, &display_change_listener_idx);',
     '    OH_NativeDisplayManager_RegisterDisplayChangeListener(OnDisplayChangeCallback, &embedded_display_listener);'),
    ('void __attribute__((constructor)) SDL_RegisterNativeInterfaces(void)',
     '/* No SDL N-API module or XComponent callback takeover in embedded mode. */\n'
     'static void SDL_RegisterNativeInterfaces(void)'),
    ('    void *callback_userdata;\n} RequestPermissionData;', '    void *callback_userdata;\n    Uint64 generation;\n} RequestPermissionData;'),
    ('    data->callback = cb;', '    data->generation = embedded_generation;\n    data->callback = cb;'),
    ('    userdata->callback(userdata->callback_userdata, userdata->permission, granted);', '    if (!embedded_closing && userdata->generation == embedded_generation) userdata->callback(userdata->callback_userdata, userdata->permission, granted);'),
    ('    SDL_Rect text_input_rect_data;\n} ShowKeyboardData;', '    SDL_Rect text_input_rect_data;\n    Uint64 generation;\n} ShowKeyboardData;'),
    ('    data->input_type = input_type;', '    data->generation = embedded_generation;\n    data->input_type = input_type;'),
    ('    SDL_JS_ENTRY_USERDATA(0, ShowKeyboardData);', '    SDL_JS_ENTRY_USERDATA(0, ShowKeyboardData);\n    if (embedded_closing || userdata->generation != embedded_generation) { SDL_free(userdata); return GetNapiUndefined(env); }\n    embedded_ime_attached = true;'),
    ('static napi_value SDL_JS_HideScreenKeyboardResult(napi_env env, napi_callback_info info)\n{', 'static napi_value SDL_JS_HideScreenKeyboardResult(napi_env env, napi_callback_info info)\n{\n    void *generation = NULL; size_t argc = 0; napi_get_cb_info(env, info, &argc, NULL, NULL, &generation);\n    if (embedded_closing || (Uint64)(uintptr_t)generation != embedded_generation) return GetNapiUndefined(env);'),
    ('CreateNapiFunction(env, NULL, SDL_JS_HideScreenKeyboardResult, userdata)', 'CreateNapiFunction(env, NULL, SDL_JS_HideScreenKeyboardResult, (void *)(uintptr_t)embedded_generation)'),
    ('#endif // SDL_PLATFORM_OPENHARMONY',
     '#include "embedded_core.inc"\n#endif // SDL_PLATFORM_OPENHARMONY'),
])

# Abort callbacks must release their native payloads without touching a dead env.
core = a.output / 'src/core/openharmony/SDL_openharmony.c'
text = core.read_text()
for name, cleanup in {
    'CallJSRequestPermissions': 'RequestPermissionData *p = userdata; SDL_free(p->permission); SDL_free(p);',
    'CallJSOpenURL': 'SDL_free(userdata);',
    'CallJSChangeSysBars': '', 'CallJSChangeScreenSaver': '',
    'CallJSShowScreenKeyboard': 'SDL_free(userdata);',
    'CallJSHideScreenKeyboard': '', 'CallJSChangeMousePointer': '',
    'CallJSSystemLocaleChanged': '',
}.items():
    marker = f'static void {name}(napi_env env, napi_value js_callback, void *context, void *userdata)\n{{'
    if marker not in text:
        raise SystemExit(f'Callback signature changed: {name}')
    text = text.replace(marker, marker + f'\n    if (!env || embedded_closing) {{ {cleanup} return; }}', 1)
core.write_text(text)

patch('src/video/openharmony/SDL_openharmonywindow.c', [
    ('    if (!native_xcomponent || !native_window) {', '    if (!native_window) {'),
    ('    uint64_t w, h;\n    OH_NativeXComponent_GetXComponentSize(native_xcomponent, native_window, &w, &h);',
     '    uint64_t w = window->w, h = window->h;\n'
     '    if (native_xcomponent) OH_NativeXComponent_GetXComponentSize(native_xcomponent, native_window, &w, &h);\n'
     '    else { int ew, eh; SDL_OpenHarmonyEmbeddedGetSize(&ew, &eh); w = ew; h = eh; }'),
    ('#include \"SDL_openharmonywindow.h\"', '#include \"SDL_openharmonywindow.h\"\nextern void SDL_OpenHarmonyEmbeddedGetSize(int *, int *);'),
])
patch('src/video/openharmony/SDL_openharmonyevents.c', [
    ('static SDL_Scancode MapOHKeycodeToSDLScancode(', 'SDL_Scancode SDL_OpenHarmonyEmbeddedMapKeycode('),
    ('const SDL_Scancode scancode = MapOHKeycodeToSDLScancode(keycode);',
     'const SDL_Scancode scancode = SDL_OpenHarmonyEmbeddedMapKeycode(keycode);'),
])
print(f'Prepared official SDL with embedding changes: {a.output}')

patch('src/video/openharmony/SDL_openharmonyvideo.c', [
    ('// !!! FIXME\n#if 0\n    OPENHARMONY_InitTouch();\n    OPENHARMONY_InitMouse();\n#endif', '    OPENHARMONY_InitMouse();'),
    ('SDL_OpenHarmonyChangeScreenSaver(!_this->suspend_screensaver)', 'SDL_OpenHarmonyChangeScreenSaver(_this->suspend_screensaver)'),
    ('static void *native_window = NULL;', 'static void *native_window = NULL;\nstatic int embedded_width, embedded_height;\nvoid SDL_OpenHarmonyEmbeddedSetSurface(void *window, int w, int h) { native_window = window; native_xcomponent = NULL; embedded_width = w; embedded_height = h; }\nvoid SDL_OpenHarmonyEmbeddedGetSize(int *w, int *h) { *w = embedded_width; *h = embedded_height; }'),
])

# The embedding host performs cleanup after dispatch; termination must not quit twice.
patch('src/main/openharmony/SDL_sysmain_callbacks.c', [
    ("    const SDL_AppResult result = (SDL_AppResult) SDL_GetAtomicInt(apprc);\n    SDL_QuitMainCallbacks(result);  // we need to call this directly because we won't be returning from here.",
     '    SDL_CompareAndSwapAtomicInt(apprc, SDL_APP_CONTINUE, SDL_APP_SUCCESS);'),
])

# Upstream currently leaves cursor visibility as a stub. Reuse its ArkTS pointer service.
patch('src/video/openharmony/SDL_openharmonymouse.c', [
    ('return false;\n#if 0', 'return cursor ? SDL_OpenHarmonyShowMousePointer() : SDL_OpenHarmonyHideMousePointer();\n#if 0'),
    ('//!!! FIXME:    SDL_SetDefaultCursor(OPENHARMONY_CreateDefaultCursor());', '    SDL_SetDefaultCursor(SDL_calloc(1, sizeof(SDL_Cursor)));'),
])
