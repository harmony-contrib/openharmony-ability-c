/*
 * `render` export + XComponent mount: creates the native XComponent node
 * through the ArkUI native node API, registers surface/input callbacks before
 * mounting (so the initial OnSurfaceCreated cannot be missed), and converts
 * callbacks into app events.
 *
 * A module owns one active component. Bridge bindings belong to the Ability
 * session; render owners guard synchronous detach and never replace the session
 * transport.
 */
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>

/* The only translation unit that includes this header: this SDK's copy declares
 * file-scope const variables (OH_MAX_TOUCH_POINTS_NUMBER,
 * OH_XCOMPONENT_ID_LEN_MAX) that duplicate across TUs when included more than
 * once. */
#include <ace/xcomponent/native_interface_xcomponent.h>

static ArkUI_NativeNodeAPI_1 *oh_node_api(void) {
    static ArkUI_NativeNodeAPI_1 *api;
    if (api == NULL) {
        OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, api);
    }
    return api;
}

static int oh_is_current_mount(OH_NativeXComponent *component) {
    oh_state_lock();
    int current = g_oh_state.mounted_component == component;
    oh_state_unlock();
    return current;
}

/* ------------------------------------------------------------------ */
/* Surface callbacks                                                   */
/* ------------------------------------------------------------------ */

static void oh_on_surface_created(OH_NativeXComponent *component, void *window) {
    if (!oh_is_current_mount(component)) {
        return;
    }

    uint64_t width = 0;
    uint64_t height = 0;
    double offset_x = 0;
    double offset_y = 0;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    OH_NativeXComponent_GetXComponentOffset(component, window, &offset_x, &offset_y);
    OHAbility_Rect rect = {
        .left = (int32_t)offset_x,
        .top = (int32_t)offset_y,
        .width = (int32_t)width,
        .height = (int32_t)height,
    };

    oh_state_lock();
    g_oh_state.native_window = (OHNativeWindow *)window;
    g_oh_state.content_rect = rect;
    oh_state_unlock();

    OHABILITY_LOG(LOG_INFO, "surface created: %dx%d at (%d,%d)", rect.width, rect.height, rect.left,
                  rect.top);

    oh_app_maybe_start();
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_attach();
#endif

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_CREATED;
    event.data.surface.width = (uint32_t)rect.width;
    event.data.surface.height = (uint32_t)rect.height;
    event.data.surface.offset_x = rect.left;
    event.data.surface.offset_y = rect.top;
    oh_event_post(&event);
}

static void oh_on_surface_changed(OH_NativeXComponent *component, void *window) {
    if (!oh_is_current_mount(component)) {
        return;
    }

    uint64_t width = 0;
    uint64_t height = 0;
    double offset_x = 0;
    double offset_y = 0;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    OH_NativeXComponent_GetXComponentOffset(component, window, &offset_x, &offset_y);
    OHAbility_Rect rect = {
        .left = (int32_t)offset_x,
        .top = (int32_t)offset_y,
        .width = (int32_t)width,
        .height = (int32_t)height,
    };

    oh_state_lock();
    g_oh_state.content_rect = rect;
    oh_state_unlock();

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_CHANGED;
    event.data.surface.width = (uint32_t)rect.width;
    event.data.surface.height = (uint32_t)rect.height;
    event.data.surface.offset_x = rect.left;
    event.data.surface.offset_y = rect.top;
    oh_event_post(&event);
}

static void oh_on_surface_destroyed(OH_NativeXComponent *component, void *window) {
    (void)window;
    if (!oh_is_current_mount(component)) {
        return;
    }

#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_detach();
#endif

    oh_state_lock();
    g_oh_state.native_window = NULL;
    oh_state_unlock();

    OHABILITY_LOG(LOG_INFO, "surface destroyed");
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_DESTROYED;
    oh_event_post(&event);
}

/* ------------------------------------------------------------------ */
/* Input callbacks                                                     */
/* ------------------------------------------------------------------ */

static void oh_on_touch_event(OH_NativeXComponent *component, void *window) {
    if (!oh_is_current_mount(component)) {
        return;
    }

    OH_NativeXComponent_TouchEvent touch;
    memset(&touch, 0, sizeof(touch));
    if (OH_NativeXComponent_GetTouchEvent(component, window, &touch) != 0) {
        return;
    }

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_INPUT_TOUCH;
    OHAbility_TouchEvent *out = &event.data.input_touch.touch;
    out->device_id = touch.deviceId;
    out->changed_id = touch.id;
    out->changed_type = (OHAbility_TouchType)touch.type;

    if (touch.numPoints > 0) {
        uint32_t count = touch.numPoints < OH_ABILITY_MAX_TOUCH_POINTS
                             ? touch.numPoints
                             : OH_ABILITY_MAX_TOUCH_POINTS;
        for (uint32_t i = 0; i < count; i++) {
            const OH_NativeXComponent_TouchPoint *point = &touch.touchPoints[i];
            out->points[i].id = point->id;
            out->points[i].screen_x = point->screenX;
            out->points[i].screen_y = point->screenY;
            out->points[i].x = point->x;
            out->points[i].y = point->y;
            out->points[i].type = (OHAbility_TouchType)point->type;
            out->points[i].size = point->size;
            out->points[i].force = point->force;
            out->points[i].time_stamp = point->timeStamp;
        }
        out->num_points = count;
    } else {
        /* Single-point fallback: the top-level fields of the event. */
        out->num_points = 1;
        out->points[0].id = touch.id;
        out->points[0].screen_x = touch.screenX;
        out->points[0].screen_y = touch.screenY;
        out->points[0].x = touch.x;
        out->points[0].y = touch.y;
        out->points[0].type = (OHAbility_TouchType)touch.type;
        out->points[0].size = touch.size;
        out->points[0].force = touch.force;
        out->points[0].time_stamp = touch.timeStamp;
    }
    oh_event_post(&event);
}

static void oh_on_key_event(OH_NativeXComponent *component, void *window) {
    (void)window;
    if (!oh_is_current_mount(component)) {
        return;
    }

    OH_NativeXComponent_KeyEvent *key = NULL;
    if (OH_NativeXComponent_GetKeyEvent(component, &key) != 0 || key == NULL) {
        return;
    }

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_INPUT_KEY;
    OH_NativeXComponent_KeyAction action = OH_NATIVEXCOMPONENT_KEY_ACTION_DOWN;
    OH_NativeXComponent_KeyCode code = KEY_UNKNOWN;
    OH_NativeXComponent_GetKeyEventAction(key, &action);
    OH_NativeXComponent_GetKeyEventCode(key, &code);
    OH_NativeXComponent_GetKeyEventDeviceId(key, &event.data.input_key.key.device_id);
    OH_NativeXComponent_GetKeyEventTimestamp(key, (int64_t *)&event.data.input_key.key.time_stamp);
    event.data.input_key.key.action = (OHAbility_KeyAction)action;
    event.data.input_key.key.code = (int32_t)code;
    oh_event_post(&event);
}

static void oh_on_mouse_event(OH_NativeXComponent *component, void *window) {
    if (!oh_is_current_mount(component)) {
        return;
    }

    OH_NativeXComponent_MouseEvent mouse;
    memset(&mouse, 0, sizeof(mouse));
    if (OH_NativeXComponent_GetMouseEvent(component, window, &mouse) != 0) {
        return;
    }

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_INPUT_MOUSE;
    event.data.input_mouse.mouse.x = mouse.x;
    event.data.input_mouse.mouse.y = mouse.y;
    event.data.input_mouse.mouse.screen_x = mouse.screenX;
    event.data.input_mouse.mouse.screen_y = mouse.screenY;
    event.data.input_mouse.mouse.timestamp = mouse.timestamp;
    event.data.input_mouse.mouse.action = (OHAbility_MouseAction)mouse.action;
    event.data.input_mouse.mouse.button = (OHAbility_MouseButton)mouse.button;
    oh_event_post(&event);
}

static void oh_on_hover_event(OH_NativeXComponent *component, bool is_hover) {
    if (!oh_is_current_mount(component)) {
        return;
    }
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_INPUT_HOVER;
    event.data.input_hover.entered = is_hover;
    oh_event_post(&event);
}

static void oh_on_axis_event(OH_NativeXComponent *component, ArkUI_UIInputEvent *input,
                             ArkUI_UIInputEvent_Type type) {
    if (!oh_is_current_mount(component) || type != ARKUI_UIINPUTEVENT_TYPE_AXIS)
        return;
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_INPUT_AXIS};
    event.data.input_axis.timestamp = OH_ArkUI_UIInputEvent_GetEventTime(input);
    event.data.input_axis.source = OH_ArkUI_UIInputEvent_GetSourceType(input);
    event.data.input_axis.tool = OH_ArkUI_UIInputEvent_GetToolType(input);
    event.data.input_axis.x = OH_ArkUI_PointerEvent_GetX(input);
    event.data.input_axis.y = OH_ArkUI_PointerEvent_GetY(input);
    event.data.input_axis.vertical = OH_ArkUI_AxisEvent_GetVerticalAxisValue(input);
    event.data.input_axis.horizontal = OH_ArkUI_AxisEvent_GetHorizontalAxisValue(input);
    oh_event_post(&event);
}

static void oh_on_component_focus(OH_NativeXComponent *component, void *window) {
    (void)window;
    if (!oh_is_current_mount(component))
        return;
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_set_focus(1);
#endif
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_GAINED_FOCUS};
    oh_event_post(&event);
}
static void oh_on_component_blur(OH_NativeXComponent *component, void *window) {
    (void)window;
    if (!oh_is_current_mount(component))
        return;
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_set_focus(0);
#endif
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_LOST_FOCUS};
    oh_event_post(&event);
}

static void oh_on_frame_callback(OH_NativeXComponent *component, uint64_t timestamp,
                                 uint64_t target_timestamp) {
    if (!oh_is_current_mount(component)) {
        return;
    }
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_WINDOW_REDRAW;
    event.data.window_redraw.interval.time_stamp = (int64_t)timestamp;
    event.data.window_redraw.interval.target_time_stamp = (int64_t)target_timestamp;
    oh_event_post(&event);
}

/* ------------------------------------------------------------------ */
/* Registration + frame rate                                           */
/* ------------------------------------------------------------------ */

static void oh_xc_register_callbacks(OH_NativeXComponent *component) {
    static OH_NativeXComponent_Callback callbacks = {
        .OnSurfaceCreated = oh_on_surface_created,
        .OnSurfaceChanged = oh_on_surface_changed,
        .OnSurfaceDestroyed = oh_on_surface_destroyed,
        .DispatchTouchEvent = oh_on_touch_event,
    };
    static OH_NativeXComponent_MouseEvent_Callback mouse_callbacks = {
        .DispatchMouseEvent = oh_on_mouse_event,
        .DispatchHoverEvent = oh_on_hover_event,
    };
    OH_NativeXComponent_RegisterCallback(component, &callbacks);
    OH_NativeXComponent_RegisterKeyEventCallback(component, oh_on_key_event);
    OH_NativeXComponent_RegisterFocusEventCallback(component, oh_on_component_focus);
    OH_NativeXComponent_RegisterBlurEventCallback(component, oh_on_component_blur);
    OH_NativeXComponent_RegisterMouseEventCallback(component, &mouse_callbacks);
    oh_state_lock();
    bool event_driven = g_oh_state.event_driven;
    oh_state_unlock();
    if (!event_driven) {
        OH_NativeXComponent_RegisterOnFrameCallback(component, oh_on_frame_callback);
    }
    OH_NativeXComponent_RegisterUIInputEventCallback(component, oh_on_axis_event,
                                                     ARKUI_UIINPUTEVENT_TYPE_AXIS);
}

void oh_xc_apply_frame_rate(OH_NativeXComponent *component) {
    oh_state_lock();
    int set = g_oh_state.frame_rate_set;
    OH_NativeXComponent_ExpectedRateRange range = {
        .min = g_oh_state.frame_rate_min,
        .max = g_oh_state.frame_rate_max,
        .expected = g_oh_state.frame_rate_preferred,
    };
    oh_state_unlock();
    if (set) {
        OH_NativeXComponent_SetExpectedFrameRateRange(component, &range);
    }
}

OH_NativeXComponent *oh_xc_current_component(void) {
    oh_state_lock();
    OH_NativeXComponent *component = g_oh_state.mounted_component;
    oh_state_unlock();
    return component;
}

/* ------------------------------------------------------------------ */
/* render export                                                       */
/* ------------------------------------------------------------------ */

napi_value oh_napi_render(napi_env env, napi_callback_info info) {
    size_t argc = 2;
    napi_value args[2] = {NULL, NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);
    if (argc < 2) {
        napi_throw_error(env, "oh_ability/argc", "render requires (slot, renderOwner)");
        return NULL;
    }

    napi_value slot = args[0];
    char *owner = oh_napi_get_string(env, args[1]);
    if (owner == NULL || owner[0] == '\0' || !oh_bridge_validate_env(env)) {
        free(owner);
        napi_throw_error(env, "oh_ability/render",
                         "render requires an initialized session and renderOwner");
        return NULL;
    }
    oh_state_lock();
    int mounted = g_oh_state.mounted_node != NULL;
    oh_state_unlock();
    if (mounted) {
        free(owner);
        napi_throw_error(env, "oh_ability/render", "module already has an active component");
        return NULL;
    }

    ArkUI_NativeNodeAPI_1 *node_api = oh_node_api();
    if (node_api == NULL) {
        free(owner);
        napi_throw_error(env, "oh_ability/node", "ArkUI native node API is unavailable");
        return NULL;
    }

    ArkUI_NodeContentHandle slot_handle = NULL;
    if (OH_ArkUI_GetNodeContentFromNapiValue(env, slot, &slot_handle) != 0 || slot_handle == NULL) {
        free(owner);
        napi_throw_error(env, "oh_ability/node", "failed to resolve the NodeContent slot");
        return NULL;
    }

    ArkUI_NodeHandle node = node_api->createNode(ARKUI_NODE_XCOMPONENT);
    if (node == NULL) {
        free(owner);
        napi_throw_error(env, "oh_ability/node", "failed to create the XComponent node");
        return NULL;
    }

    OH_NativeXComponent *component = OH_NativeXComponent_GetNativeXComponent(node);
    if (component == NULL) {
        node_api->disposeNode(node);
        free(owner);
        napi_throw_error(env, "oh_ability/node", "failed to resolve the native XComponent");
        return NULL;
    }

    ArkUI_NumberValue percent[] = {{.f32 = 1.0f}};
    ArkUI_AttributeItem fill = {.value = percent, .size = 1};
    if (node_api->setAttribute(node, NODE_WIDTH_PERCENT, &fill) != 0 ||
        node_api->setAttribute(node, NODE_HEIGHT_PERCENT, &fill) != 0) {
        free(owner);
        node_api->disposeNode(node);
        napi_throw_error(env, "oh_ability/node", "failed to size XComponent");
        return NULL;
    }
    /* Key callbacks receive events only when the native surface can take focus.
     * Acquire focus on touch without stealing it from sibling components at
     * mount. */
    ArkUI_NumberValue enabled[] = {{.i32 = 1}};
    ArkUI_AttributeItem focus = {.value = enabled, .size = 1};
    if (node_api->setAttribute(node, NODE_FOCUSABLE, &focus) != 0 ||
        node_api->setAttribute(node, NODE_FOCUS_ON_TOUCH, &focus) != 0) {
        free(owner);
        node_api->disposeNode(node);
        napi_throw_error(env, "oh_ability/node", "failed to configure XComponent focus");
        return NULL;
    }
    /* Register callbacks BEFORE mounting so the initial surface event cannot be
     * missed. */
    oh_xc_register_callbacks(component);
    oh_xc_apply_frame_rate(component);

    oh_state_lock();
    g_oh_state.mounted_component = component;
    g_oh_state.mounted_node = node;
    g_oh_state.mounted_slot = slot_handle;
    g_oh_state.render_owner = owner;
    g_oh_state.mount_generation++;
    oh_state_unlock();

#ifdef __OHOS__
    if (oh_drag_attach(node, node_api) || oh_accessibility_attach(node)) {
        oh_xc_dispose();
        napi_throw_error(env, "oh_ability/node", "failed to attach native drag/accessibility");
        return NULL;
    }
#endif
    if (OH_ArkUI_NodeContent_AddNode(slot_handle, node) != 0) {
        oh_xc_dispose();
        napi_throw_error(env, "oh_ability/node", "failed to mount the XComponent node");
        return NULL;
    }

    OHABILITY_LOG(LOG_INFO, "render: XComponent mounted into slot");
    napi_value undefined;
    napi_get_undefined(env, &undefined);
    return undefined;
}

/* Called synchronously while NodeContent is still alive. Stale owners cannot
 * unmount a new root. */
void oh_xc_dispose(void) {
    oh_state_lock();
    ArkUI_NodeHandle node = g_oh_state.mounted_node;
    ArkUI_NodeContentHandle slot = g_oh_state.mounted_slot;
    OHAbility_HostCallbacks hooks = g_oh_state.host_callbacks;
    void *hooks_data = g_oh_state.host_callbacks_data;
    napi_env env = g_oh_state.env_closing ? NULL : g_oh_state.env;
    oh_state_unlock();
    if (node != NULL) {
        if (hooks.before_render_detach != NULL)
            hooks.before_render_detach(env, hooks_data);
#ifdef __OHOS__
        oh_drag_detach(node);
        oh_accessibility_detach();
#endif
        /* SurfaceDestroyed must run while this component is still current. */
        if (slot != NULL)
            OH_ArkUI_NodeContent_RemoveNode(slot, node);
        oh_node_api()->disposeNode(node);
    }
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_detach();
#endif
    oh_state_lock();
    g_oh_state.mounted_node = NULL;
    g_oh_state.mounted_slot = NULL;
    g_oh_state.mounted_component = NULL;
    g_oh_state.native_window = NULL;
    free(g_oh_state.render_owner);
    g_oh_state.render_owner = NULL;
    oh_state_unlock();
}

napi_value oh_napi_dispose_render(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg = NULL;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    char *owner = argc ? oh_napi_get_string(env, arg) : NULL;
    oh_state_lock();
    int matches = owner != NULL && g_oh_state.render_owner != NULL &&
                  strcmp(owner, g_oh_state.render_owner) == 0;
    oh_state_unlock();
    free(owner);
    if (matches)
        oh_xc_dispose();
    napi_value value;
    napi_get_undefined(env, &value);
    return value;
}

napi_value oh_napi_dispose_all_renders(napi_env env, napi_callback_info info) {
    (void)info;
    oh_xc_dispose();
    napi_value value;
    napi_get_undefined(env, &value);
    return value;
}

#ifdef __OHOS__
int oh_xc_accessibility_provider(ArkUI_AccessibilityProvider **provider) {
    OH_NativeXComponent *component = oh_xc_current_component();
    return component ? OH_NativeXComponent_GetNativeAccessibilityProvider(component, provider) : -1;
}
#endif
