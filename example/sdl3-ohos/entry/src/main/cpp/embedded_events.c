/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Dispatch copied framework input through SDL internals, including its real input state. */
#include "SDL_internal.h"
#include "embedded.h"
#include "events/SDL_events_c.h"
#include "events/SDL_keyboard_c.h"
#include "events/SDL_mouse_c.h"
#include "events/SDL_touch_c.h"
#include "events/SDL_windowevents_c.h"

static bool foreground = true;
void embedded_event_reset(void) { foreground = true; }

extern SDL_Scancode SDL_OpenHarmonyEmbeddedMapKeycode(int keycode);

void embedded_event(SDL_Window *window, const OHAbility_Event *event) {
    switch (event->kind) {
    case OH_ABILITY_EVENT_SURFACE_CHANGED:
        if (window)
            SDL_SendWindowEvent(window, SDL_EVENT_WINDOW_RESIZED, event->data.surface.width,
                                event->data.surface.height);
        break;
    case OH_ABILITY_EVENT_INPUT_TOUCH: {
        if (!window)
            break;
        const OHAbility_TouchEvent *touch = &event->data.input_touch.touch;
        SDL_TouchID device = (SDL_TouchID)((uint64_t)(uint32_t)touch->device_id + 1);
        SDL_AddTouch(device, SDL_TOUCH_DEVICE_DIRECT, "Ability XComponent");
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        for (uint32_t i = 0; i < touch->num_points && i < OH_ABILITY_MAX_TOUCH_POINTS; i++) {
            const OHAbility_TouchPoint *p = &touch->points[i];
            if (touch->changed_type != OH_ABILITY_TOUCH_MOVE && p->id != touch->changed_id)
                continue;
            SDL_FingerID finger = (SDL_FingerID)((uint64_t)(uint32_t)p->id + 1);
            float x = w ? p->x / w : 0, y = h ? p->y / h : 0;
            if (touch->changed_type == OH_ABILITY_TOUCH_MOVE)
                SDL_SendTouchMotion(p->time_stamp, device, finger, window, x, y, p->force);
            else if (touch->changed_type == OH_ABILITY_TOUCH_DOWN ||
                     touch->changed_type == OH_ABILITY_TOUCH_UP ||
                     touch->changed_type == OH_ABILITY_TOUCH_CANCEL) {
                SDL_EventType type =
                    touch->changed_type == OH_ABILITY_TOUCH_DOWN ? SDL_EVENT_FINGER_DOWN
                    : touch->changed_type == OH_ABILITY_TOUCH_UP ? SDL_EVENT_FINGER_UP
                                                                 : SDL_EVENT_FINGER_CANCELED;
                SDL_SendTouch(p->time_stamp, device, finger, window, type, x, y, p->force);
            }
        }
        break;
    }
    case OH_ABILITY_EVENT_INPUT_KEY: {
        const OHAbility_KeyEvent *key = &event->data.input_key.key;
        SDL_SendKeyboardKey(key->time_stamp, SDL_DEFAULT_KEYBOARD_ID, key->code,
                            SDL_OpenHarmonyEmbeddedMapKeycode(key->code),
                            key->action == OH_ABILITY_KEY_ACTION_DOWN);
        break;
    }
    case OH_ABILITY_EVENT_INPUT_MOUSE: {
        if (!window)
            break;
        const OHAbility_MouseEvent *mouse = &event->data.input_mouse.mouse;
        SDL_SendMouseMotion(mouse->timestamp, window, SDL_DEFAULT_MOUSE_ID, false, mouse->x,
                            mouse->y);
        const Uint8 buttons[] = {SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT, SDL_BUTTON_MIDDLE,
                                 SDL_BUTTON_X1, SDL_BUTTON_X2};
        if (mouse->action == OH_ABILITY_MOUSE_PRESS || mouse->action == OH_ABILITY_MOUSE_RELEASE)
            for (unsigned i = 0; i < SDL_arraysize(buttons); i++)
                if ((unsigned)mouse->button & (1u << i))
                    SDL_SendMouseButton(mouse->timestamp, window, SDL_DEFAULT_MOUSE_ID, buttons[i],
                                        mouse->action == OH_ABILITY_MOUSE_PRESS);
        break;
    }
    case OH_ABILITY_EVENT_INPUT_HOVER:
        SDL_SetMouseFocus(event->data.input_hover.entered ? window : NULL);
        break;
    case OH_ABILITY_EVENT_INPUT_AXIS:
        if (window)
            SDL_SendMouseWheel(event->data.input_axis.timestamp, window, SDL_DEFAULT_MOUSE_ID,
                               -(float)event->data.input_axis.horizontal / 45.0f,
                               -(float)event->data.input_axis.vertical / 45.0f,
                               SDL_MOUSEWHEEL_NORMAL);
        break;
    case OH_ABILITY_EVENT_WINDOW_FOCUS_CHANGE:
        SDL_SetKeyboardFocus(event->data.window_focus.focused ? window : NULL);
        break;
    case OH_ABILITY_EVENT_GAINED_FOCUS:
        SDL_SetKeyboardFocus(window);
        break;
    case OH_ABILITY_EVENT_LOST_FOCUS:
        SDL_SetKeyboardFocus(NULL);
        break;
    case OH_ABILITY_EVENT_START:
    case OH_ABILITY_EVENT_RESUME:
        if (foreground)
            break;
        foreground = true;
        SDL_OnApplicationWillEnterForeground();
        SDL_OnApplicationDidEnterForeground();
        break;
    case OH_ABILITY_EVENT_STOP:
    case OH_ABILITY_EVENT_PAUSE:
        if (!foreground)
            break;
        foreground = false;
        SDL_OnApplicationWillEnterBackground();
        SDL_OnApplicationDidEnterBackground();
        break;
    case OH_ABILITY_EVENT_CONFIG_CHANGED:
        SDL_SetSystemTheme(event->data.config_changed.configuration.color_mode ==
                                   OH_ABILITY_COLOR_MODE_DARK
                               ? SDL_SYSTEM_THEME_DARK
                               : SDL_SYSTEM_THEME_LIGHT);
        break;
    case OH_ABILITY_EVENT_LOW_MEMORY:
        SDL_OnApplicationDidReceiveMemoryWarning();
        break;
    default:
        break;
    }
}
