/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * IME support: a native text editor proxy with an owned surrounding-text
 * snapshot. Text mutations are serialized through the application event queue.
 * The OHOS headers use char16_t without including <uchar.h>, so it is included
 * here first (SDL does the same).
 */
#include <uchar.h>

#include "oh_state.h"

#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#include <inputmethod/inputmethod_attach_options_capi.h>
#include <inputmethod/inputmethod_controller_capi.h>
#include <inputmethod/inputmethod_cursor_info_capi.h>
#include <inputmethod/inputmethod_inputmethod_proxy_capi.h>
#include <inputmethod/inputmethod_text_config_capi.h>
#include <inputmethod/inputmethod_text_editor_proxy_capi.h>
#include <inputmethod/inputmethod_types_capi.h>

static InputMethod_TextEditorProxy *g_text_editor_proxy;
static InputMethod_InputMethodProxy *g_ime_proxy;
static pthread_mutex_t ime_lock = PTHREAD_MUTEX_INITIALIZER;
static OHAbility_TextInputState ime_state;
static char16_t *ime_text;
static uint32_t ime_window_id;
static atomic_int keyboard_active;
static int ime_focused = 1;
static void apply_text_input(void);
static uint32_t attached_window_id;
void oh_ime_set_window_id(uint32_t id) {
    pthread_mutex_lock(&ime_lock);
    ime_window_id = id;
    pthread_mutex_unlock(&ime_lock);
}
static InputMethod_TextInputType input_type(void) {
    return ime_state.secure
               ? IME_TEXT_INPUT_TYPE_NEW_PASSWORD
               : (ime_state.multiline ? IME_TEXT_INPUT_TYPE_MULTILINE : IME_TEXT_INPUT_TYPE_TEXT);
}
static void get_text_config(InputMethod_TextEditorProxy *proxy, InputMethod_TextConfig *config) {
    (void)proxy;
    pthread_mutex_lock(&ime_lock);
    OH_TextConfig_SetInputType(config, input_type());
    OH_TextConfig_SetEnterKeyType(config, IME_ENTER_KEY_NEWLINE);
    OH_TextConfig_SetPreviewTextSupport(config, true);
    OH_TextConfig_SetSelection(config, ime_state.selection_start, ime_state.selection_end);
    if (ime_window_id)
        OH_TextConfig_SetWindowId(config, (int32_t)ime_window_id);
    InputMethod_CursorInfo *cursor = NULL;
    if (OH_TextConfig_GetCursorInfo(config, &cursor) == IME_ERR_OK && cursor)
        OH_CursorInfo_SetRect(cursor, ime_state.caret_x, ime_state.caret_y, ime_state.caret_width,
                              ime_state.caret_height);
    pthread_mutex_unlock(&ime_lock);
}
static void get_left_text(InputMethod_TextEditorProxy *proxy, int32_t number, char16_t text[],
                          size_t *length) {
    (void)proxy;
    if (!length)
        return;
    *length = 0;
    if (!text || number <= 0)
        return;
    pthread_mutex_lock(&ime_lock);
    if (!ime_state.secure) {
        size_t end =
            (size_t)(ime_state.selection_start < ime_state.selection_end ? ime_state.selection_start
                                                                         : ime_state.selection_end);
        size_t start = end > (size_t)number ? end - (size_t)number : 0;
        if (start < end && ime_text[start] >= 0xdc00 && ime_text[start] <= 0xdfff)
            start++;
        *length = end - start;
        if (*length)
            memcpy(text, ime_text + start, *length * sizeof(char16_t));
    }
    pthread_mutex_unlock(&ime_lock);
}
static void get_right_text(InputMethod_TextEditorProxy *proxy, int32_t number, char16_t text[],
                           size_t *length) {
    (void)proxy;
    if (!length)
        return;
    *length = 0;
    if (!text || number <= 0)
        return;
    pthread_mutex_lock(&ime_lock);
    if (!ime_state.secure) {
        size_t start = (size_t)(ime_state.selection_start > ime_state.selection_end
                                    ? ime_state.selection_start
                                    : ime_state.selection_end),
               end = start + (size_t)number;
        if (end > ime_state.length)
            end = ime_state.length;
        if (end > start && ime_text[end - 1] >= 0xd800 && ime_text[end - 1] <= 0xdbff)
            end--;
        *length = end - start;
        if (*length)
            memcpy(text, ime_text + start, *length * sizeof(char16_t));
    }
    pthread_mutex_unlock(&ime_lock);
}
static int32_t get_cursor_index(InputMethod_TextEditorProxy *proxy) {
    (void)proxy;
    pthread_mutex_lock(&ime_lock);
    int32_t v = ime_state.selection_end;
    pthread_mutex_unlock(&ime_lock);
    return v;
}
static void post_edit(OHAbility_EventKind kind, int32_t start, int32_t end, int32_t command) {
    OHAbility_Event e = {.kind = kind};
    e.data.ime_edit.start = start;
    e.data.ime_edit.end = end;
    e.data.ime_edit.command = command;
    oh_event_post(&e);
}
static void delete_forward(InputMethod_TextEditorProxy *p, int32_t length) {
    (void)p;
    post_edit(OH_ABILITY_EVENT_IME_DELETE_FORWARD, 0, length, 0);
}
static void move_cursor(InputMethod_TextEditorProxy *p, InputMethod_Direction d) {
    (void)p;
    post_edit(OH_ABILITY_EVENT_IME_MOVE_CURSOR, 0, 0, (int32_t)d);
}
static void set_selection(InputMethod_TextEditorProxy *p, int32_t start, int32_t end) {
    (void)p;
    post_edit(OH_ABILITY_EVENT_IME_SELECTION, start, end, 0);
}
static void extend_action(InputMethod_TextEditorProxy *p, InputMethod_ExtendAction action) {
    (void)p;
    post_edit(OH_ABILITY_EVENT_IME_EDIT_COMMAND, 0, 0, (int32_t)action);
}
static int32_t private_command(InputMethod_TextEditorProxy *p,
                               InputMethod_PrivateCommand *commands[], size_t n) {
    (void)p;
    (void)commands;
    (void)n;
    return IME_ERR_OK;
}

/* UTF-16 (with surrogate pairs) -> UTF-8. Returns the number of bytes written
 * (excluding the terminator), or 0 when the buffer is too small. */
static size_t utf16_to_utf8(const char16_t *text, size_t length, char *out, size_t out_capacity) {
    size_t written = 0;
    for (size_t i = 0; i < length; i++) {
        uint32_t codepoint = text[i];
        if (codepoint >= 0xD800 && codepoint <= 0xDBFF && i + 1 < length && text[i + 1] >= 0xDC00 &&
            text[i + 1] <= 0xDFFF) {
            codepoint = 0x10000 + ((codepoint - 0xD800) << 10) + (text[++i] - 0xDC00);
        }
        if (codepoint >= 0xd800 && codepoint <= 0xdfff)
            codepoint = 0xfffd;
        size_t needed;
        if (codepoint <= 0x7F) {
            needed = 1;
        } else if (codepoint <= 0x7FF) {
            needed = 2;
        } else if (codepoint <= 0xFFFF) {
            needed = 3;
        } else {
            needed = 4;
        }
        if (written + needed + 1 > out_capacity) {
            return 0;
        }
        if (needed == 1) {
            out[written++] = (char)codepoint;
        } else if (needed == 2) {
            out[written++] = (char)(0xC0 | (codepoint >> 6));
            out[written++] = (char)(0x80 | (codepoint & 0x3F));
        } else if (needed == 3) {
            out[written++] = (char)(0xE0 | (codepoint >> 12));
            out[written++] = (char)(0x80 | ((codepoint >> 6) & 0x3F));
            out[written++] = (char)(0x80 | (codepoint & 0x3F));
        } else {
            out[written++] = (char)(0xF0 | (codepoint >> 18));
            out[written++] = (char)(0x80 | ((codepoint >> 12) & 0x3F));
            out[written++] = (char)(0x80 | ((codepoint >> 6) & 0x3F));
            out[written++] = (char)(0x80 | (codepoint & 0x3F));
        }
    }
    out[written] = '\0';
    return written;
}

static void on_insert_text(InputMethod_TextEditorProxy *proxy, const char16_t *text,
                           size_t length) {
    (void)proxy;
    if (text == NULL) {
        return;
    }
    if (length > 65536)
        return;
    char *buffer = malloc(length * 4 + 1);
    if (!buffer)
        return;
    if (length && utf16_to_utf8(text, length, buffer, length * 4 + 1) == 0) {
        free(buffer);
        return;
    }
    if (!length)
        buffer[0] = 0;
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_IME_TEXT_INPUT};
    event.data.ime_text_input.text_input.text = buffer;
    oh_event_post(&event);
    free(buffer);
}

static void on_send_keyboard_status(InputMethod_TextEditorProxy *proxy,
                                    InputMethod_KeyboardStatus status) {
    (void)proxy;
    if (status == IME_KEYBOARD_STATUS_SHOW || status == IME_KEYBOARD_STATUS_HIDE)
        atomic_store(&keyboard_active, status == IME_KEYBOARD_STATUS_SHOW);
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_IME_STATUS;
    event.data.ime_status.status.status = (OHAbility_ImeStatus)status;
    oh_event_post(&event);
}

static void on_delete_backward(InputMethod_TextEditorProxy *proxy, int32_t length) {
    (void)proxy;
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_IME_BACKSPACE;
    event.data.ime_backspace.backspace.length = length;
    oh_event_post(&event);
}

static void on_send_enter_key(InputMethod_TextEditorProxy *proxy, InputMethod_EnterKeyType key) {
    (void)proxy;
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_IME_ENTER;
    event.data.ime_enter.enter.key = (int32_t)key;
    oh_event_post(&event);
}

static int32_t set_preview(InputMethod_TextEditorProxy *p, const char16_t text[], size_t length,
                           int32_t start, int32_t end) {
    (void)p;
    if (!text || length > 65536)
        return IME_ERR_PARAMCHECK;
    char *buffer = malloc(length * 4 + 1);
    if (!buffer)
        return IME_ERR_IMCLIENT;
    if (length && utf16_to_utf8(text, length, buffer, length * 4 + 1) == 0) {
        free(buffer);
        return IME_ERR_PARAMCHECK;
    }
    if (!length)
        buffer[0] = 0;
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_IME_PREEDIT};
    event.data.ime_edit.text = buffer;
    event.data.ime_edit.start = start;
    event.data.ime_edit.end = end;
    int rc = oh_event_post(&event);
    free(buffer);
    return rc == OH_ABILITY_ERROR_OK ? IME_ERR_OK : IME_ERR_IMCLIENT;
}
static void finish_preview(InputMethod_TextEditorProxy *p) {
    (void)p;
    post_edit(OH_ABILITY_EVENT_IME_FINISH_PREEDIT, 0, 0, 0);
}
void oh_ime_attach(void) {
    if (g_ime_proxy != NULL) {
        return;
    }
    if (g_text_editor_proxy == NULL) {
        g_text_editor_proxy = OH_TextEditorProxy_Create();
        if (g_text_editor_proxy == NULL) {
            OHABILITY_LOG(LOG_ERROR, "IME: failed to create text editor proxy");
            return;
        }
        OH_TextEditorProxy_SetGetTextConfigFunc(g_text_editor_proxy, get_text_config);
        OH_TextEditorProxy_SetDeleteForwardFunc(g_text_editor_proxy, delete_forward);
        OH_TextEditorProxy_SetMoveCursorFunc(g_text_editor_proxy, move_cursor);
        OH_TextEditorProxy_SetHandleSetSelectionFunc(g_text_editor_proxy, set_selection);
        OH_TextEditorProxy_SetHandleExtendActionFunc(g_text_editor_proxy, extend_action);
        OH_TextEditorProxy_SetGetLeftTextOfCursorFunc(g_text_editor_proxy, get_left_text);
        OH_TextEditorProxy_SetGetRightTextOfCursorFunc(g_text_editor_proxy, get_right_text);
        OH_TextEditorProxy_SetGetTextIndexAtCursorFunc(g_text_editor_proxy, get_cursor_index);
        OH_TextEditorProxy_SetReceivePrivateCommandFunc(g_text_editor_proxy, private_command);
        OH_TextEditorProxy_SetSetPreviewTextFunc(g_text_editor_proxy, set_preview);
        OH_TextEditorProxy_SetFinishTextPreviewFunc(g_text_editor_proxy, finish_preview);
        OH_TextEditorProxy_SetInsertTextFunc(g_text_editor_proxy, on_insert_text);
        OH_TextEditorProxy_SetSendKeyboardStatusFunc(g_text_editor_proxy, on_send_keyboard_status);
        OH_TextEditorProxy_SetDeleteBackwardFunc(g_text_editor_proxy, on_delete_backward);
        OH_TextEditorProxy_SetSendEnterKeyFunc(g_text_editor_proxy, on_send_enter_key);
    }

    InputMethod_AttachOptions *options = OH_AttachOptions_Create(false);
    if (options == NULL) {
        OHABILITY_LOG(LOG_ERROR, "IME: failed to create attach options");
        return;
    }
    InputMethod_ErrorCode code =
        OH_InputMethodController_Attach(g_text_editor_proxy, options, &g_ime_proxy);
    OH_AttachOptions_Destroy(options);
    if (code != IME_ERR_OK) {
        OHABILITY_LOG(LOG_ERROR, "IME: attach failed with %d", (int)code);
        g_ime_proxy = NULL;
    } else {
        attached_window_id = ime_window_id;
        OHABILITY_LOG(LOG_INFO, "IME: attached");
    }
}

/* Main-thread focus ownership follows the XComponent, not merely its
 * containing window. A detached client's pointer must never be reused after
 * ArkUI or another editor acquired the input method during surface rebuild. */
void oh_ime_set_focus(int focused) {
    ime_focused = focused != 0;
    if (g_ime_proxy) {
        OH_InputMethodController_Detach(g_ime_proxy);
        g_ime_proxy = NULL;
    }
    atomic_store(&keyboard_active, 0);
    if (ime_focused) {
        oh_ime_attach();
        apply_text_input();
    }
}

void oh_ime_detach(void) {
    if (g_ime_proxy != NULL) {
        OH_InputMethodController_Detach(g_ime_proxy);
        g_ime_proxy = NULL;
    }
    if (g_text_editor_proxy != NULL) {
        OH_TextEditorProxy_Destroy(g_text_editor_proxy);
        g_text_editor_proxy = NULL;
    }
    keyboard_active = 0;
    pthread_mutex_lock(&ime_lock);
    free(ime_text);
    ime_text = NULL;
    memset(&ime_state, 0, sizeof(ime_state));
    pthread_mutex_unlock(&ime_lock);
    OHABILITY_LOG(LOG_INFO, "IME: detached");
}

void oh_ime_show_keyboard(void) {
    if (g_ime_proxy != NULL) {
        OH_InputMethodProxy_ShowKeyboard(g_ime_proxy);
    }
}

void oh_ime_hide_keyboard(void) {
    if (g_ime_proxy != NULL) {
        OH_InputMethodProxy_HideKeyboard(g_ime_proxy);
    }
}

static void apply_text_input(void) {
    if (!ime_focused)
        return;
    pthread_mutex_lock(&ime_lock);
    uint32_t id = ime_window_id;
    pthread_mutex_unlock(&ime_lock);
    if (g_ime_proxy && attached_window_id != id) {
        OH_InputMethodController_Detach(g_ime_proxy);
        g_ime_proxy = NULL;
        keyboard_active = 0;
    }
    oh_ime_attach();
    if (!g_ime_proxy)
        return;
    pthread_mutex_lock(&ime_lock);
    OHAbility_TextInputState s = ime_state;
    char16_t *text = malloc((s.length + 1) * sizeof(char16_t));
    if (text) {
        if (s.length)
            memcpy(text, ime_text, s.length * sizeof(char16_t));
        text[s.length] = 0;
    }
    InputMethod_TextInputType type = input_type();
    pthread_mutex_unlock(&ime_lock);
    OH_InputMethodProxy_NotifyConfigurationChange(g_ime_proxy, IME_ENTER_KEY_NEWLINE, type);
    if (text) {
        OH_InputMethodProxy_NotifySelectionChange(g_ime_proxy, text, s.length, s.selection_start,
                                                  s.selection_end);
        free(text);
    }
    InputMethod_CursorInfo *cursor =
        OH_CursorInfo_Create(s.caret_x, s.caret_y, s.caret_width, s.caret_height);
    if (cursor) {
        OH_CursorInfo_SetRect(cursor, s.caret_x, s.caret_y, s.caret_width, s.caret_height);
        OH_InputMethodProxy_NotifyCursorUpdate(g_ime_proxy, cursor);
        OH_CursorInfo_Destroy(cursor);
    }
    if (s.active != keyboard_active) {
        InputMethod_ErrorCode code = s.active ? OH_InputMethodProxy_ShowKeyboard(g_ime_proxy)
                                              : OH_InputMethodProxy_HideKeyboard(g_ime_proxy);
        if (code == IME_ERR_OK)
            keyboard_active = s.active;
        else
            OHABILITY_LOG(LOG_ERROR, "IME: keyboard transition failed: %d window=%u", (int)code,
                          attached_window_id);
    }
}
static void update_text_input(napi_env env, int status, void *data) {
    (void)data;
    if (env && status == OH_ABILITY_ERROR_OK)
        apply_text_input();
}
int OHAbility_UpdateTextInput(const OHAbility_TextInputState *state) {
    if (!state || state->length > 65536 || (state->length && !state->text) ||
        state->selection_start < 0 || state->selection_end < 0 ||
        (size_t)state->selection_start > state->length ||
        (size_t)state->selection_end > state->length)
        return OH_ABILITY_ERROR_INVALID_ARG;
    char16_t *text = malloc((state->length + 1) * sizeof(char16_t));
    if (!text)
        return OH_ABILITY_ERROR_BRIDGE;
    if (state->length)
        memcpy(text, state->text, state->length * sizeof(char16_t));
    text[state->length] = 0;
    pthread_mutex_lock(&ime_lock);
    free(ime_text);
    ime_text = text;
    ime_state = *state;
    ime_state.text = (const uint16_t *)ime_text;
    pthread_mutex_unlock(&ime_lock);
    return OHAbility_WithMainThread(update_text_input, NULL);
}
