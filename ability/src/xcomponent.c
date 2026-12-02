/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * `render` export + XComponent mount: creates the native XComponent node
 * through the ArkUI native node API, registers surface/input callbacks before
 * mounting (so the initial OnSurfaceCreated cannot be missed), and converts
 * callbacks into app events.
 *
 * A module owns one main component and independently owned sub-window components. Bridge bindings
 * belong to the Ability session; render owners guard synchronous detach and never replace the
 * session transport.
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

static int oh_find_mount_by_component(OH_NativeXComponent *component, uint32_t *out_window_id) {
    int found = 0;
    if (component == NULL)
        return 0;
    oh_state_lock();
    if (g_oh_state.mounted_component == component) {
        *out_window_id = 0;
        found = 1;
    } else {
        for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
            if (g_oh_state.sub_mounts[i].in_use &&
                g_oh_state.sub_mounts[i].component == component) {
                *out_window_id = g_oh_state.sub_mounts[i].window_id;
                found = 1;
                break;
            }
        }
    }
    oh_state_unlock();
    return found;
}

/* These callbacks and render/dispose run on the UI thread. Keep surface state
 * under the mutex for readers acquiring windows from renderer threads. */
static void oh_update_surface(uint32_t window_id, OHNativeWindow *window,
                              const OHAbility_Rect *rect) {
    oh_state_lock();
    if (window_id == 0) {
        g_oh_state.native_window = window;
        if (rect)
            g_oh_state.content_rect = *rect;
    } else {
        OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
        if (mount) {
            mount->native_window = window;
            if (rect)
                mount->content_rect = *rect;
        }
    }
    oh_state_unlock();
}

/* ------------------------------------------------------------------ */
/* Surface callbacks                                                   */
/* ------------------------------------------------------------------ */

static void oh_on_surface_created(OH_NativeXComponent *component, void *window) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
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

    oh_update_surface(window_id, (OHNativeWindow *)window, &rect);

    OHABILITY_LOG(LOG_INFO, "surface created: %dx%d at (%d,%d)", rect.width, rect.height, rect.left,
                  rect.top);

    if (window_id == 0) {
        oh_app_maybe_start();
#ifdef OH_ABILITY_ENABLE_IME
        oh_ime_attach();
#endif
    }

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_CREATED;
    event.data.surface.width = (uint32_t)rect.width;
    event.data.surface.height = (uint32_t)rect.height;
    event.data.surface.offset_x = rect.left;
    event.data.surface.offset_y = rect.top;
    event.window_id = window_id;
    oh_state_lock();
    void (*surface_created)(uint32_t, const OHAbility_Event *, void *) =
        g_oh_state.host_callbacks.surface_created;
    void *hooks_data = g_oh_state.host_callbacks_data;
    oh_state_unlock();
    if (surface_created != NULL) {
        surface_created(window_id, &event, hooks_data);
    } else {
        oh_event_post(&event);
    }
}

static void oh_on_surface_changed(OH_NativeXComponent *component, void *window) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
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

    oh_update_surface(window_id, (OHNativeWindow *)window, &rect);

    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_CHANGED;
    event.data.surface.width = (uint32_t)rect.width;
    event.data.surface.height = (uint32_t)rect.height;
    event.data.surface.offset_x = rect.left;
    event.data.surface.offset_y = rect.top;
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_surface_destroyed(OH_NativeXComponent *component, void *window) {
    (void)window;
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
        return;
    }

#ifdef OH_ABILITY_ENABLE_IME
    if (window_id == 0)
        oh_ime_detach();
#endif

    oh_update_surface(window_id, NULL, NULL);

    OHABILITY_LOG(LOG_INFO, "surface destroyed");
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_SURFACE_DESTROYED;
    event.window_id = window_id;
    oh_event_post(&event);
}

/* ------------------------------------------------------------------ */
/* Input callbacks                                                     */
/* ------------------------------------------------------------------ */

static void oh_on_touch_event(OH_NativeXComponent *component, void *window) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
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
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_key_event(OH_NativeXComponent *component, void *window) {
    (void)window;
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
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
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_mouse_event(OH_NativeXComponent *component, void *window) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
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
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_hover_event(OH_NativeXComponent *component, bool is_hover) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
        return;
    }
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_INPUT_HOVER;
    event.data.input_hover.entered = is_hover;
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_axis_event(OH_NativeXComponent *component, ArkUI_UIInputEvent *input,
                             ArkUI_UIInputEvent_Type type) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id) || type != ARKUI_UIINPUTEVENT_TYPE_AXIS)
        return;
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_INPUT_AXIS};
    event.data.input_axis.timestamp = OH_ArkUI_UIInputEvent_GetEventTime(input);
    event.data.input_axis.source = OH_ArkUI_UIInputEvent_GetSourceType(input);
    event.data.input_axis.tool = OH_ArkUI_UIInputEvent_GetToolType(input);
    event.data.input_axis.x = OH_ArkUI_PointerEvent_GetX(input);
    event.data.input_axis.y = OH_ArkUI_PointerEvent_GetY(input);
    event.data.input_axis.vertical = OH_ArkUI_AxisEvent_GetVerticalAxisValue(input);
    event.data.input_axis.horizontal = OH_ArkUI_AxisEvent_GetHorizontalAxisValue(input);
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_component_focus(OH_NativeXComponent *component, void *window) {
    (void)window;
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id))
        return;
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_set_window_id(window_id);
    oh_ime_set_focus(1);
#endif
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_GAINED_FOCUS};
    event.window_id = window_id;
    oh_event_post(&event);
}
static void oh_on_component_blur(OH_NativeXComponent *component, void *window) {
    (void)window;
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id))
        return;
#ifdef OH_ABILITY_ENABLE_IME
    oh_ime_set_focus(0);
#endif
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_LOST_FOCUS};
    event.window_id = window_id;
    oh_event_post(&event);
}

static void oh_on_frame_callback(OH_NativeXComponent *component, uint64_t timestamp,
                                 uint64_t target_timestamp) {
    uint32_t window_id;
    if (!oh_find_mount_by_component(component, &window_id)) {
        return;
    }
    OHAbility_Event event = {0};
    event.kind = OH_ABILITY_EVENT_WINDOW_REDRAW;
    event.data.window_redraw.interval.time_stamp = (int64_t)timestamp;
    event.data.window_redraw.interval.target_time_stamp = (int64_t)target_timestamp;
    event.window_id = window_id;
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

static napi_value oh_render_window(napi_env env, napi_callback_info info, bool per_window) {
    size_t argc = 4;
    napi_value args[4] = {NULL};
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);
    uint32_t window_id = 0, native_window_id = 0;
    if (argc < (per_window ? 3u : 2u) ||
        (per_window && napi_get_value_uint32(env, args[2], &window_id) != napi_ok)) {
        napi_throw_error(env, "oh_ability/argc",
                         "render requires slot, renderOwner and a valid windowId for renderWindow");
        return NULL;
    }
    size_t native_id_arg = per_window ? 3 : 2;
    if (argc > native_id_arg)
        napi_get_value_uint32(env, args[native_id_arg], &native_window_id);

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
    if (window_id == 0 && mounted) {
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

    if (window_id > 0) {
        oh_state_lock();
        OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
        bool remount = mount && mount->node;
        oh_state_unlock();
        if (remount)
            oh_xc_dispose_window(window_id);
        if (OHAbility_GetMountedNodeFor(window_id) != NULL) {
            free(owner);
            napi_throw_error(env, "oh_ability/render", "sub-window is being detached");
            return NULL;
        }
    }

    oh_state_lock();
    int use_texture = g_oh_state.surface_texture;
    oh_state_unlock();
    ArkUI_NodeType node_type = use_texture ? ARKUI_NODE_XCOMPONENT_TEXTURE : ARKUI_NODE_XCOMPONENT;
    ArkUI_NodeHandle node = node_api->createNode(node_type);
    if (node == NULL) {
        free(owner);
        napi_throw_error(env, "oh_ability/node", "failed to create the XComponent node");
        return NULL;
    }
    if (use_texture) {
        ArkUI_NumberValue transparent_bg[] = {{.u32 = 0x00000000U}};
        ArkUI_AttributeItem bg_item = {.value = transparent_bg, .size = 1};
        (void)node_api->setAttribute(node, NODE_BACKGROUND_COLOR, &bg_item);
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
    /* Reserve only after node creation succeeds. Failed creation must not
     * consume a slot, and an earlier windowRectChange reservation stays intact. */
    OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, true);
    if (window_id > 0 && mount == NULL) {
        oh_state_unlock();
        node_api->disposeNode(node);
        free(owner);
        napi_throw_error(env, "oh_ability/render", "sub-window mount capacity exceeded");
        return NULL;
    }
    if (window_id == 0) {
        g_oh_state.mounted_component = component;
        g_oh_state.mounted_node = node;
        g_oh_state.mounted_slot = slot_handle;
        g_oh_state.render_owner = owner;
        g_oh_state.mount_generation++;
    } else {
        mount->component = component;
        mount->node = node;
        mount->slot = slot_handle;
        mount->render_owner = owner;
        mount->native_window_id = native_window_id;
    }
    oh_state_unlock();

#ifdef __OHOS__
    if (oh_drag_attach(node, node_api) || oh_accessibility_attach(node, window_id)) {
        oh_xc_dispose_window(window_id);
        napi_throw_error(env, "oh_ability/node", "failed to attach native drag/accessibility");
        return NULL;
    }
#endif
    if (OH_ArkUI_NodeContent_AddNode(slot_handle, node) != 0) {
        oh_xc_dispose_window(window_id);
        napi_throw_error(env, "oh_ability/node", "failed to mount the XComponent node");
        return NULL;
    }

    OHABILITY_LOG(LOG_INFO, "render: XComponent mounted into slot");
    napi_value undefined;
    napi_get_undefined(env, &undefined);
    return undefined;
}

napi_value oh_napi_render(napi_env env, napi_callback_info info) {
    return oh_render_window(env, info, false);
}

napi_value oh_napi_render_window(napi_env env, napi_callback_info info) {
    return oh_render_window(env, info, true);
}

static int oh_read_region_double(napi_env env, napi_value obj, const char *key, double *out) {
    napi_value prop = NULL;
    if (napi_get_named_property(env, obj, key, &prop) != napi_ok || prop == NULL)
        return 0;
    double value = 0.0;
    if (napi_get_value_double(env, prop, &value) != napi_ok)
        return 0;
    if (!(value >= -1e7 && value <= 1e7))
        return 0;
    *out = value;
    return 1;
}

napi_value oh_napi_set_surface_response_regions(napi_env env, napi_callback_info info) {
    napi_value undefined = NULL;
    napi_get_undefined(env, &undefined);

    size_t argc = 4;
    napi_value args[4] = {NULL};
    if (napi_get_cb_info(env, info, &argc, args, NULL, NULL) != napi_ok || argc < 4)
        return undefined;

    uint32_t window_id = 0;
    double surface_w = 0.0;
    double surface_h = 0.0;
    if (napi_get_value_uint32(env, args[0], &window_id) != napi_ok ||
        napi_get_value_double(env, args[1], &surface_w) != napi_ok ||
        napi_get_value_double(env, args[2], &surface_h) != napi_ok)
        return undefined;

    ArkUI_NodeHandle node = OHAbility_GetMountedNodeFor(window_id);
    ArkUI_NativeNodeAPI_1 *node_api = oh_node_api();
    if (node == NULL || node_api == NULL)
        return undefined;

    if (!(surface_w > 0.0 && surface_w <= 1e7) || !(surface_h > 0.0 && surface_h <= 1e7)) {
        (void)node_api->resetAttribute(node, NODE_RESPONSE_REGION_LIST);
        (void)node_api->resetAttribute(node, NODE_RESPONSE_REGION);
        return undefined;
    }

    bool is_array = false;
    if (napi_is_array(env, args[3], &is_array) != napi_ok || !is_array)
        return undefined;

    uint32_t len = 0;
    if (napi_get_array_length(env, args[3], &len) != napi_ok)
        return undefined;
    if (len > 256)
        len = 256;

    /* NODE_RESPONSE_REGION_LIST (API 23+): 5 slots per region:
     *   [toolType(i32), x_vp(f32), y_vp(f32), width_pct(f32), height_pct(f32)]
     * Fallback NODE_RESPONSE_REGION (API 12+): 4 slots per region:
     *   [x_vp(f32), y_vp(f32), width_pct(f32), height_pct(f32)] */
    ArkUI_NumberValue values[256 * 5];
    uint32_t count = 0;

    for (uint32_t i = 0; i < len; ++i) {
        napi_value elem = NULL;
        if (napi_get_element(env, args[3], i, &elem) != napi_ok || elem == NULL)
            continue;
        double x = 0.0, y = 0.0, w = 0.0, h = 0.0;
        if (!oh_read_region_double(env, elem, "x", &x) ||
            !oh_read_region_double(env, elem, "y", &y) ||
            !oh_read_region_double(env, elem, "width", &w) ||
            !oh_read_region_double(env, elem, "height", &h))
            continue;
        if (w < 0.0 || h < 0.0)
            continue;
        size_t base = (size_t)count * 5;
        values[base + 0].i32 = ARKUI_RESPONSE_REGIN_SUPPORTED_TOOL_ALL;
        values[base + 1].f32 = (float)x;
        values[base + 2].f32 = (float)y;
        values[base + 3].f32 = (float)((w / surface_w) * 100.0);
        values[base + 4].f32 = (float)((h / surface_h) * 100.0);
        count++;
    }

    if (count == 0) {
        values[0].i32 = ARKUI_RESPONSE_REGIN_SUPPORTED_TOOL_ALL;
        values[1].f32 = 0.0f;
        values[2].f32 = 0.0f;
        values[3].f32 = 0.0f;
        values[4].f32 = 0.0f;
        count = 1;
    }

    ArkUI_AttributeItem item = {.value = values, .size = (int32_t)(count * 5)};
    int32_t rc = node_api->setAttribute(node, NODE_RESPONSE_REGION_LIST, &item);
    if (rc != 0) {
        for (uint32_t i = 0; i < count; ++i) {
            size_t src = (size_t)i * 5;
            size_t dst = (size_t)i * 4;
            values[dst + 0].f32 = values[src + 1].f32;
            values[dst + 1].f32 = values[src + 2].f32;
            values[dst + 2].f32 = values[src + 3].f32;
            values[dst + 3].f32 = values[src + 4].f32;
        }
        item.size = (int32_t)(count * 4);
        rc = node_api->setAttribute(node, NODE_RESPONSE_REGION, &item);
    }
    OHABILITY_LOG(LOG_DEBUG, "setSurfaceResponseRegions(wid=%u, %.1fx%.1f, count=%u) -> rc=%d",
                  window_id, surface_w, surface_h, count, rc);
    return undefined;
}

/* Called synchronously while NodeContent is still alive. Preserve component
 * identity through removal so SurfaceDestroyed carries the correct window ID. */
void oh_xc_dispose_window(uint32_t window_id) {
    static bool disposing[OHABILITY_MAX_WINDOWS + 1]; /* UI thread only */
    oh_state_lock();
    OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
    if (window_id > 0 && mount == NULL) {
        oh_state_unlock();
        return;
    }
    size_t index = mount ? (size_t)(mount - g_oh_state.sub_mounts) + 1 : 0;
    if (disposing[index]) {
        oh_state_unlock();
        return;
    }
    disposing[index] = true;
    ArkUI_NodeHandle node = mount ? mount->node : g_oh_state.mounted_node;
    ArkUI_NodeContentHandle slot = mount ? mount->slot : g_oh_state.mounted_slot;
    OHAbility_HostCallbacks hooks = g_oh_state.host_callbacks;
    void *hooks_data = g_oh_state.host_callbacks_data;
    napi_env env = g_oh_state.env_closing ? NULL : g_oh_state.env;
    oh_state_unlock();
    if (node != NULL) {
        if (hooks.before_render_detach_window != NULL)
            hooks.before_render_detach_window(env, window_id, hooks_data);
        if (window_id == 0 && hooks.before_render_detach != NULL)
            hooks.before_render_detach(env, hooks_data);
#ifdef __OHOS__
        oh_drag_detach(node);
        oh_accessibility_detach(window_id);
#endif
        if (slot != NULL)
            OH_ArkUI_NodeContent_RemoveNode(slot, node);
        oh_node_api()->disposeNode(node);
    }
#ifdef OH_ABILITY_ENABLE_IME
    if (window_id == 0)
        oh_ime_detach();
#endif
    oh_state_lock();
    if (mount) {
        free(mount->render_owner);
        memset(mount, 0, sizeof(*mount));
    } else {
        g_oh_state.mounted_node = NULL;
        g_oh_state.mounted_slot = NULL;
        g_oh_state.mounted_component = NULL;
        g_oh_state.native_window = NULL;
        free(g_oh_state.render_owner);
        g_oh_state.render_owner = NULL;
    }
    disposing[index] = false;
    oh_state_unlock();
}

void oh_xc_dispose(void) {
    for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
        oh_state_lock();
        uint32_t window_id =
            g_oh_state.sub_mounts[i].in_use ? g_oh_state.sub_mounts[i].window_id : 0;
        oh_state_unlock();
        if (window_id)
            oh_xc_dispose_window(window_id);
    }
    oh_xc_dispose_window(0);
}

napi_value oh_napi_dispose_render(napi_env env, napi_callback_info info) {
    size_t argc = 1;
    napi_value arg = NULL;
    napi_get_cb_info(env, info, &argc, &arg, NULL, NULL);
    char *owner = argc ? oh_napi_get_string(env, arg) : NULL;
    uint32_t windows[OHABILITY_MAX_WINDOWS + 1];
    size_t count = 0;
    oh_state_lock();
    if (owner != NULL) {
        if (g_oh_state.render_owner && strcmp(owner, g_oh_state.render_owner) == 0)
            windows[count++] = 0;
        for (size_t i = 0; i < OHABILITY_MAX_WINDOWS; ++i) {
            OHAbility_WindowMount *mount = &g_oh_state.sub_mounts[i];
            if (mount->in_use && mount->render_owner && strcmp(owner, mount->render_owner) == 0)
                windows[count++] = mount->window_id;
        }
    }
    oh_state_unlock();
    free(owner);
    for (size_t i = 0; i < count; ++i)
        oh_xc_dispose_window(windows[i]);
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
int oh_xc_accessibility_provider(uint32_t window_id, ArkUI_AccessibilityProvider **provider) {
    OH_NativeXComponent *component = NULL;
    oh_state_lock();
    if (window_id == 0) {
        component = g_oh_state.mounted_component;
    } else {
        OHAbility_WindowMount *mount = oh_window_mount_locked(window_id, false);
        if (mount != NULL)
            component = mount->component;
    }
    oh_state_unlock();
    return component ? OH_NativeXComponent_GetNativeAccessibilityProvider(component, provider) : -1;
}
#endif
