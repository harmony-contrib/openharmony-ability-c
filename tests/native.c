/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Native state machines run on the host; these NDK doubles only copy the
 * provider's output, so query/action logic remains production code. */
#include "oh_state.h"
#include <arkui/native_interface_accessibility.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct ArkUI_AccessibilityElementInfo {
    int32_t id, parent;
    char role[128], value[128], label[128], description[128];
    int64_t children[16];
    int32_t child_count;
    ArkUI_AccessibleAction actions[32];
    int32_t action_count;
    ArkUI_AccessibleRect rect;
    bool focused, accessibility_focused, focusable, enabled, checked, checkable, selected;
    bool password, editable, scrollable, visible, clickable, long_clickable;
};
struct ArkUI_AccessibilityElementInfoList {
    ArkUI_AccessibilityElementInfo nodes[16];
    size_t count;
};
struct ArkUI_AccessibilityActionArguments {
    const char *key, *value;
};
#define FIELD(name, type, field)                                                                   \
    int32_t OH_ArkUI_AccessibilityElementInfoSet##name(ArkUI_AccessibilityElementInfo *i,          \
                                                       type v) {                                   \
        assert(i);                                                                                 \
        i->field = v;                                                                              \
        return 0;                                                                                  \
    }
FIELD(ElementId, int32_t, id)
FIELD(ParentId, int32_t, parent)
FIELD(Focused, bool, focused)
FIELD(AccessibilityFocused, bool, accessibility_focused)
FIELD(Focusable, bool, focusable)
FIELD(Enabled, bool, enabled)
FIELD(Visible, bool, visible)
FIELD(Checkable, bool, checkable)
FIELD(Checked, bool, checked)
FIELD(Selected, bool, selected)
FIELD(IsPassword, bool, password)
FIELD(Editable, bool, editable)
FIELD(Scrollable, bool, scrollable)
FIELD(Clickable, bool, clickable)
FIELD(LongClickable, bool, long_clickable)
#undef FIELD
#define STRING(name, field)                                                                        \
    int32_t OH_ArkUI_AccessibilityElementInfoSet##name(ArkUI_AccessibilityElementInfo *i,          \
                                                       const char *v) {                            \
        assert(i &&v);                                                                             \
        snprintf(i->field, sizeof(i->field), "%s", v);                                             \
        return 0;                                                                                  \
    }
STRING(ComponentType, role)
STRING(Contents, value)
STRING(AccessibilityText, label)
STRING(AccessibilityDescription, description)
#undef STRING
int32_t OH_ArkUI_AccessibilityElementInfoSetChildNodeIds(ArkUI_AccessibilityElementInfo *i,
                                                         int32_t count, int64_t *ids) {
    assert(count >= 0 && count <= 16);
    i->child_count = count;
    if (count)
        memcpy(i->children, ids, (size_t)count * sizeof(*ids));
    return 0;
}
int32_t OH_ArkUI_AccessibilityElementInfoSetOperationActions(ArkUI_AccessibilityElementInfo *i,
                                                             int32_t count,
                                                             ArkUI_AccessibleAction *actions) {
    assert(count >= 0 && count <= 32);
    i->action_count = count;
    if (count)
        memcpy(i->actions, actions, (size_t)count * sizeof(*actions));
    return 0;
}
int32_t OH_ArkUI_AccessibilityElementInfoSetScreenRect(ArkUI_AccessibilityElementInfo *i,
                                                       ArkUI_AccessibleRect *rect) {
    i->rect = *rect;
    return 0;
}
ArkUI_AccessibilityElementInfo *
OH_ArkUI_AddAndGetAccessibilityElementInfo(ArkUI_AccessibilityElementInfoList *list) {
    assert(list->count < 16);
    return &list->nodes[list->count++];
}
int32_t OH_ArkUI_FindAccessibilityActionArgumentByKey(ArkUI_AccessibilityActionArguments *args,
                                                      const char *key, char **value) {
    if (strcmp(args->key, key))
        return -2;
    *value = (char *)args->value;
    return 0;
}
extern ArkUI_AccessibilityProviderCallbacks *oh_accessibility_test_callbacks(void);
extern ArkUI_AccessibilityProviderCallbacksWithInstance *
oh_accessibility_test_callbacks_with_instance(uint32_t window_id, char *out_instance_id,
                                              size_t cap);
extern void oh_accessibility_test_detach(uint32_t window_id);
extern OHAbility_AudioStream *oh_audio_test_open(int32_t, int32_t);
extern void oh_audio_test_read(OHAbility_AudioStream *, void *, size_t);
extern void oh_device_test_set_battery(double level, bool charging, bool low_power);
extern void oh_device_test_last_haptic(char *kind_out, size_t cap, int32_t *duration_out,
                                       int32_t *usage_out);
extern void oh_device_test_last_nav_bar(uint32_t *window_id_out, bool *enabled_out,
                                        bool *animated_out);
extern void oh_set_test_device_type(const char *type);

static void drain(void) {
    OHAbility_Event event;
    while (oh_event_try_pop_batch(&event, 1))
        OHAbility_FreeEvent(&event);
}
static void test_events(void) {
    for (int kind = OH_ABILITY_EVENT_DRAG_ENTER; kind <= OH_ABILITY_EVENT_DRAG_END; ++kind) {
        char text[] = "drag text", uris[] = "file:///a\nfile:///b";
        uint8_t bytes[] = {0, 255, 1};
        char type[] = "application/x-ability-test";
        OHAbility_DragEntry entry = {type, bytes, sizeof(bytes), 7};
        OHAbility_Event event = {.kind = (OHAbility_EventKind)kind};
        event.data.drag.entries = &entry;
        event.data.drag.entry_count = 1;
        event.data.drag.text = text;
        event.data.drag.uris_newline = uris;
        event.data.drag.x = 17.5f;
        event.data.drag.local_x = 7.5f;
        event.data.drag.local_y = 9.5f;
        event.data.drag.global_x = -3740.5f;
        event.data.drag.global_y = 280.5f;
        event.data.drag.position_flags = 3;
        event.data.drag.operation = 1;
        assert(!OHAbility_PostEvent(&event));
        text[0] = uris[0] = type[0] = 'X';
        bytes[0] = 9;
        assert(oh_event_try_pop_batch(&event, 1) == 1);
        assert(event.data.drag.local_x == 7.5f && event.data.drag.local_y == 9.5f);
        assert(event.data.drag.global_x == -3740.5f && event.data.drag.global_y == 280.5f);
        assert(event.data.drag.position_flags == 3);
        assert(!strcmp(event.data.drag.text, "drag text"));
        assert(!strcmp(event.data.drag.uris_newline, "file:///a\nfile:///b"));
        assert(event.data.drag.entry_count == 1 && event.data.drag.entries[0].item == 7);
        assert(!strcmp(event.data.drag.entries[0].type, "application/x-ability-test"));
        assert(event.data.drag.entries[0].length == 3 && event.data.drag.entries[0].data[0] == 0 &&
               event.data.drag.entries[0].data[1] == 255);
        assert(event.data.drag.x == 17.5f && event.data.drag.operation == 1);
        OHAbility_FreeEvent(&event);
        OHAbility_FreeEvent(&event);
    }
    char argument[] = "argument";
    OHAbility_Event event = {.kind = OH_ABILITY_EVENT_ACCESSIBILITY_ACTION};
    event.data.accessibility_action.node_id = INT64_MAX;
    event.data.accessibility_action.argument = argument;
    assert(!OHAbility_PostEvent(&event));
    argument[0] = 'X';
    assert(oh_event_try_pop_batch(&event, 1) == 1);
    assert(event.data.accessibility_action.node_id == INT64_MAX);
    assert(!strcmp(event.data.accessibility_action.argument, "argument"));
    OHAbility_FreeEvent(&event);
}
static void test_window_accessors(void) {
    extern int oh_test_window_references;
    int objects[6] = {0};
    OHAbility_Rect rect;
    assert(OHAbility_GetMountedNodeFor(0) == OHAbility_GetMountedNode());
    assert(OHAbility_AcquireNativeWindowFor(0) == NULL);
    assert(OHAbility_GetMountedNodeFor(77) == NULL);
    assert(OHAbility_AcquireNativeWindowFor(77) == NULL);
    assert(OHAbility_GetContentRectFor(77, &rect) == OH_ABILITY_ERROR_NOT_FOUND);
    assert(OHAbility_GetWindowRectFor(77, &rect) == OH_ABILITY_ERROR_NOT_FOUND);
    for (uint32_t id = 0; id < 2; ++id) {
        assert(OHAbility_GetContentRectFor(id, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
        assert(OHAbility_GetWindowRectFor(id, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    }
    oh_state_lock();
    g_oh_state.mounted_node = (void *)&objects[0];
    g_oh_state.native_window = (void *)&objects[1];
    g_oh_state.content_rect = (OHAbility_Rect){.left = 1, .top = 2, .width = 640, .height = 480};
    g_oh_state.window_rect = (OHAbility_Rect){.left = 3, .top = 4, .width = 800, .height = 600};
    OHAbility_WindowMount *mount = oh_window_mount_locked(77, true);
    assert(mount);
    mount->node = (void *)&objects[2];
    mount->native_window = (void *)&objects[3];
    mount->content_rect = (OHAbility_Rect){.left = 5, .top = 6, .width = 320, .height = 240};
    mount->window_rect = (OHAbility_Rect){.left = 7, .top = 8, .width = 400, .height = 300};
    mount = oh_window_mount_locked(88, true);
    assert(mount);
    mount->node = (void *)&objects[4];
    mount->native_window = (void *)&objects[5];
    mount->content_rect.width = 123;
    mount->window_rect.width = 456;
    oh_state_unlock();
    uint32_t found_id = 999;
    assert(!oh_find_mount_by_node(NULL, &found_id));
    assert(found_id == 999);
    assert(!oh_find_mount_by_node((void *)&found_id, &found_id));
    assert(!oh_find_mount_by_node((void *)&objects[0], NULL));
    const uint32_t ids[] = {0, 77, 88};
    for (size_t i = 0; i < 3; ++i) {
        assert(oh_find_mount_by_node((void *)&objects[i * 2], &found_id));
        assert(found_id == ids[i]);
        assert(OHAbility_GetMountedNodeFor(ids[i]) == (void *)&objects[i * 2]);
        OHNativeWindow *window = OHAbility_AcquireNativeWindowFor(ids[i]);
        assert(window == (void *)&objects[i * 2 + 1]);
        assert(oh_test_window_references == 1);
        OHAbility_ReleaseNativeWindow(window);
        assert(oh_test_window_references == 0);
    }
    assert(OHAbility_GetContentRectFor(0, &rect) == 0);
    assert(rect.left == 1 && rect.top == 2 && rect.width == 640 && rect.height == 480);
    assert(OHAbility_GetWindowRectFor(0, &rect) == 0);
    assert(rect.left == 3 && rect.top == 4 && rect.width == 800 && rect.height == 600);
    assert(OHAbility_GetContentRectFor(77, &rect) == 0);
    assert(rect.left == 5 && rect.top == 6 && rect.width == 320 && rect.height == 240);
    assert(OHAbility_GetWindowRectFor(77, &rect) == 0);
    assert(rect.left == 7 && rect.top == 8 && rect.width == 400 && rect.height == 300);
    assert(OHAbility_GetContentRectFor(88, &rect) == 0 && rect.width == 123);
    assert(OHAbility_GetWindowRectFor(88, &rect) == 0 && rect.width == 456);
    /* Removing a sub-window leaves main and sibling handles intact. */
    oh_xc_dispose_window(77);
    assert(!oh_find_mount_by_node((void *)&objects[2], &found_id));
    assert(OHAbility_GetMountedNodeFor(77) == NULL);
    assert(OHAbility_AcquireNativeWindowFor(77) == NULL);
    assert(OHAbility_GetWindowRectFor(77, &rect) == OH_ABILITY_ERROR_NOT_FOUND);
    assert(OHAbility_GetMountedNodeFor(0) == (void *)&objects[0]);
    assert(OHAbility_GetMountedNodeFor(88) == (void *)&objects[4]);
    oh_xc_dispose();
    assert(OHAbility_GetMountedNodeFor(0) == NULL);
    assert(OHAbility_GetMountedNodeFor(88) == NULL);
    oh_state_lock();
    memset(&g_oh_state.content_rect, 0, sizeof(g_oh_state.content_rect));
    memset(&g_oh_state.window_rect, 0, sizeof(g_oh_state.window_rect));
    oh_state_unlock();
    OHAbility_SubWindowOptions options = {0};
    uint32_t id = 99;
    assert(OHAbility_CreateSubWindow(NULL, &id) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_CreateSubWindow(&options, NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_CreateSubWindow(&options, &id) == OH_ABILITY_ERROR_NOT_READY);
    assert(id == 99);
}

static void *secret_worker(void *arg) {
    char account[32];
    snprintf(account, sizeof(account), "worker-%zu", (size_t)arg);
    for (size_t i = 0; i < 100; ++i) {
        uint8_t bytes[] = {0, 0xff, (uint8_t)i};
        assert(!OHAbility_SecretSet("service", account, bytes, sizeof(bytes)));
        uint8_t *copy = NULL;
        size_t size = 0;
        assert(!OHAbility_SecretGet("service", account, &copy, &size));
        assert(size == sizeof(bytes) && !memcmp(copy, bytes, size));
        free(copy);
        assert(!OHAbility_SecretDelete("service", account));
    }
    return NULL;
}
static void test_secrets(void) {
    uint8_t bytes[] = {0, 1, 0xff, 0};
    uint8_t *copy = NULL;
    size_t size = 0;
    assert(OHAbility_SecretSet(NULL, "a", bytes, 4) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_SecretSet("s", "a", NULL, 4) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_SecretSet("s", "a", bytes, 0) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_SecretGet("s", "missing", &copy, &size) == OH_ABILITY_ERROR_NOT_FOUND);
    assert(!copy && !size);
    assert(!OHAbility_SecretSet("a:b", "c", bytes, 4));
    assert(!OHAbility_SecretSet("a", "b:c", bytes + 1, 2));
    assert(!OHAbility_SecretGet("a:b", "c", &copy, &size));
    assert(size == 4 && !memcmp(bytes, copy, 4));
    assert(!OHAbility_SecretSet("a:b", "c", bytes + 1, 2));
    assert(size == 4 && !memcmp(bytes, copy, 4));
    free(copy);
    assert(!OHAbility_SecretDelete("a:b", "c"));
    assert(OHAbility_SecretDelete("a:b", "c") == OH_ABILITY_ERROR_NOT_FOUND);
    assert(!OHAbility_SecretGet("a", "b:c", &copy, &size));
    assert(size == 2 && !memcmp(copy, bytes + 1, 2));
    free(copy);
    assert(!OHAbility_SecretDelete("a", "b:c"));
    pthread_t threads[4];
    for (size_t i = 0; i < 4; ++i)
        assert(!pthread_create(&threads[i], NULL, secret_worker, (void *)i));
    for (size_t i = 0; i < 4; ++i)
        pthread_join(threads[i], NULL);
}
static void *tree_worker(void *arg) {
    (void)arg;
    OHAbility_AccessibilityNode root = {.id = 0, .parent_id = -1, .label = "concurrent"};
    for (size_t i = 0; i < 300; ++i)
        assert(!OHAbility_UpdateAccessibilityTree(0, &root, 1));
    return NULL;
}
static void test_accessibility(void) {
    ArkUI_AccessibilityProviderCallbacks *cb = oh_accessibility_test_callbacks();
    int64_t children[] = {1, 2};
    char label[] = "editable";
    OHAbility_AccessibilityNode nodes[] = {
        {.id = 0, .parent_id = -1, .child_ids = children, .child_count = 2, .label = "root"},
        {.id = 1,
         .parent_id = 0,
         .label = label,
         .value = "a😀b",
         .role = "text",
         .focused = true,
         .focusable = true,
         .editable = true,
         .x = 10,
         .y = 20,
         .width = 30,
         .height = 40,
         .actions = ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_TEXT |
                    ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION},
        {.id = 2,
         .parent_id = 0,
         .label = "button",
         .focusable = true,
         .x = 80,
         .y = 20,
         .has_checked = true,
         .checked = true,
         .actions = ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLICK},
    };
    assert(!OHAbility_UpdateAccessibilityTree(0, nodes, 3));
    label[0] = 'X';
    children[0] = 77;
    ArkUI_AccessibilityElementInfoList list = {0};
    assert(!cb->findAccessibilityNodeInfosById(
        -1, ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_RECURSIVE_CHILDREN, 0, &list));
    assert(list.count == 3 && list.nodes[0].children[0] == 1);
    assert(!strcmp(list.nodes[1].label, "editable") && list.nodes[2].checked);
    assert(list.nodes[1].rect.rightBottomX == 40 && list.nodes[1].rect.rightBottomY == 60);
    assert(OHAbility_UpdateAccessibilityTree(0, nodes, 3) == OH_ABILITY_ERROR_INVALID_ARG);
    children[0] = 1;
    nodes[2].id = 1;
    assert(OHAbility_UpdateAccessibilityTree(0, nodes, 3) == OH_ABILITY_ERROR_INVALID_ARG);
    nodes[2].id = 2;
    nodes[1].width = NAN;
    assert(OHAbility_UpdateAccessibilityTree(0, nodes, 3) == OH_ABILITY_ERROR_INVALID_ARG);
    nodes[1].width = 30;
    list.count = 0;
    assert(!cb->findAccessibilityNodeInfosByText(0, "editable", 0, &list));
    assert(list.count == 1);
    ArkUI_AccessibilityElementInfo info = {0};
    assert(!cb->findFocusedAccessibilityNode(0, ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_INPUT, 0,
                                             &info) &&
           info.id == 1);
    assert(!cb->findNextFocusAccessibilityNode(1, ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_RIGHT, 0,
                                               &info) &&
           info.id == 2);
    assert(!cb->findNextFocusAccessibilityNode(2, ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_BACKWARD, 0,
                                               &info) &&
           info.id == 1);
    int32_t cursor;
    assert(!cb->getAccessibilityNodeCursorPosition(1, 0, &cursor) && cursor == 4);
    ArkUI_AccessibilityActionArguments args = {"offset", "2"};
    assert(!cb->executeAccessibilityAction(
        1, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION, &args, 0));
    assert(!cb->getAccessibilityNodeCursorPosition(1, 0, &cursor) && cursor == 2);
    drain();
    char text[] = "new text";
    args = (ArkUI_AccessibilityActionArguments){"setText", text};
    assert(!cb->executeAccessibilityAction(1, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_TEXT,
                                           &args, 0));
    text[0] = 'X';
    OHAbility_Event event;
    assert(oh_event_try_pop_batch(&event, 1) == 1);
    assert(event.data.accessibility_action.node_id == 1 &&
           !strcmp(event.data.accessibility_action.argument, "new text"));
    OHAbility_FreeEvent(&event);
    assert(
        cb->executeAccessibilityAction(1, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLICK, NULL, 0));
    assert(!cb->executeAccessibilityAction(
        2, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS, NULL, 0));
    assert(!cb->findFocusedAccessibilityNode(0, ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_ACCESSIBILITY,
                                             0, &info) &&
           info.id == 2);
    assert(!cb->clearFocusedFocusAccessibilityNode());
    assert(cb->findFocusedAccessibilityNode(0, ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_ACCESSIBILITY,
                                            0, &info));
    drain();
    event = (OHAbility_Event){.kind = OH_ABILITY_EVENT_USER};
    for (size_t i = 0; i < OHABILITY_QUEUE_CAPACITY; ++i)
        assert(!OHAbility_PostEvent(&event));
    assert(cb->executeAccessibilityAction(
        2, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS, NULL, 0));
    assert(cb->findFocusedAccessibilityNode(0, ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_ACCESSIBILITY,
                                            0, &info));
    drain();
    pthread_t worker;
    assert(!pthread_create(&worker, NULL, tree_worker, NULL));
    for (size_t i = 0; i < 300; ++i) {
        list.count = 0;
        assert(!cb->findAccessibilityNodeInfosById(0, 0, 0, &list));
        assert(list.count == 1 && list.nodes[0].id == 0);
    }
    pthread_join(worker, NULL);
    /* Multi-window isolation: window 0 and sub-window 7 maintain independent trees and actions. */
    char main_inst[32] = {0}, sub_inst[32] = {0};
    ArkUI_AccessibilityProviderCallbacksWithInstance *inst_cb =
        oh_accessibility_test_callbacks_with_instance(0, main_inst, sizeof(main_inst));
    assert(inst_cb && oh_accessibility_test_callbacks_with_instance(7, sub_inst, sizeof(sub_inst)));
    assert(strcmp(main_inst, sub_inst) != 0);
    int64_t sub_children[] = {10};
    OHAbility_AccessibilityNode sub_nodes[] = {
        {.id = 0, .parent_id = -1, .child_ids = sub_children, .child_count = 1, .label = "subroot"},
        {.id = 10,
         .parent_id = 0,
         .label = "subbutton",
         .focusable = true,
         .actions = ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLICK},
    };
    assert(!OHAbility_UpdateAccessibilityTree(7, sub_nodes, 2));
    list.count = 0;
    assert(!inst_cb->findAccessibilityNodeInfosById(
        sub_inst, -1, ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_CHILDREN, 0, &list));
    assert(list.count == 2 && !strcmp(list.nodes[1].label, "subbutton"));
    list.count = 0;
    assert(!inst_cb->findAccessibilityNodeInfosById(main_inst, 0, 0, 0, &list));
    assert(list.count == 1 && !strcmp(list.nodes[0].label, "concurrent"));
    drain();
    assert(!inst_cb->executeAccessibilityAction(
        sub_inst, 10, ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLICK, NULL, 0));
    assert(oh_event_try_pop_batch(&event, 1) == 1);
    assert(event.kind == OH_ABILITY_EVENT_ACCESSIBILITY_ACTION && event.window_id == 7 &&
           event.data.accessibility_action.node_id == 10);
    OHAbility_FreeEvent(&event);
    oh_accessibility_test_detach(7);
    list.count = 0;
    assert(inst_cb->findAccessibilityNodeInfosById(sub_inst, -1, 0, 0, &list));
    list.count = 0;
    assert(!inst_cb->findAccessibilityNodeInfosById(main_inst, 0, 0, 0, &list));
    assert(list.count == 1 && !strcmp(list.nodes[0].label, "concurrent"));
    assert(!OHAbility_UpdateAccessibilityTree(0, NULL, 0));
    assert(cb->findAccessibilityNodeInfosById(-1, 0, 0, &list));
}
static int16_t sample(const uint8_t *bytes) {
    return (int16_t)((uint16_t)bytes[0] | (uint16_t)bytes[1] << 8);
}
static void test_audio(void) {
    OHAbility_AudioStream *s = (void *)1;
    assert(OHAbility_AudioStreamOpen(0, 2, &s) == OH_ABILITY_ERROR_INVALID_ARG && !s);
    assert(OHAbility_AudioStreamOpen(48000, 2, &s) == OH_ABILITY_ERROR_NOT_READY && !s);
    assert(OHAbility_AudioStreamWrite(NULL, NULL, 0) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_AudioPlaySystemSound(-1) == OH_ABILITY_ERROR_INVALID_ARG);
    s = oh_audio_test_open(4, 2);
    assert(s);
    float pcm[] = {-2, 2, NAN, INFINITY, -0.5f, 0.5f, 0.25f, -0.25f};
    assert(!OHAbility_AudioStreamWrite(s, pcm, 4));
    assert(OHAbility_AudioStreamWrite(s, pcm, 1) == OH_ABILITY_ERROR_QUEUE_FULL);
    uint8_t bytes[24];
    oh_audio_test_read(s, bytes, 8);
    assert(sample(bytes) == INT16_MIN && sample(bytes + 2) == INT16_MAX);
    assert(!sample(bytes + 4) && !sample(bytes + 6));
    assert(!OHAbility_AudioStreamWrite(s, pcm, 2)); /* wraps */
    oh_audio_test_read(s, bytes, sizeof(bytes));
    assert(sample(bytes) == -16384 && sample(bytes + 2) == 16384);
    assert(sample(bytes + 4) == 8192 && sample(bytes + 6) == -8192);
    assert(sample(bytes + 8) == INT16_MIN && sample(bytes + 10) == INT16_MAX);
    for (size_t i = 12; i < sizeof(bytes); ++i)
        assert(!bytes[i]);
    OHAbility_AudioStreamClose(s);
    OHAbility_AudioStreamClose(NULL);
}
static void test_device(void) {
    assert(OHAbility_PlayHaptic(NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    assert(OHAbility_GetBatteryStatus(NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    char kind[32] = {0};
    int32_t duration = 0, usage = 0;
    assert(OHAbility_PlayHaptic("selection") == OH_ABILITY_ERROR_OK);
    oh_device_test_last_haptic(kind, sizeof(kind), &duration, &usage);
    assert(strcmp(kind, "selection") == 0 && duration == 10 && usage == 5);
    assert(OHAbility_PlayHaptic("error") == OH_ABILITY_ERROR_OK);
    oh_device_test_last_haptic(kind, sizeof(kind), &duration, &usage);
    assert(strcmp(kind, "error") == 0 && duration == 50 && usage == 7);

    oh_device_test_set_battery(0.72, true, false);
    OHAbility_BatteryStatus bat = {0};
    assert(OHAbility_GetBatteryStatus(&bat) == OH_ABILITY_ERROR_OK);
    assert(bat.level > 0.71 && bat.level < 0.73 && bat.charging && !bat.low_power);

    assert(OHAbility_SetNavigationBarEnabled(0, false, true) == OH_ABILITY_ERROR_OK);
    uint32_t nav_win = 99;
    bool nav_en = true, nav_anim = false;
    oh_device_test_last_nav_bar(&nav_win, &nav_en, &nav_anim);
    assert(nav_win == 0 && !nav_en && nav_anim);

    oh_set_test_device_type("2in1");
    assert(strcmp(OHAbility_GetDeviceType(), "2in1") == 0 && OHAbility_IsDesktopDevice());
    oh_set_test_device_type("phone");
    assert(strcmp(OHAbility_GetDeviceType(), "phone") == 0 && !OHAbility_IsDesktopDevice());
    oh_set_test_device_type("default");
}
void oh_test_native(void) {
    assert(!OHAbility_GetMountedNode());
    test_events();
    test_window_accessors();
    test_secrets();
    test_accessibility();
    test_audio();
    test_device();
    assert(OHAbility_StartDrag(NULL) == OH_ABILITY_ERROR_INVALID_ARG);
    OHAbility_DragData drag = {.uris_newline = "https://invalid"};
    assert(OHAbility_StartDrag(&drag) == OH_ABILITY_ERROR_INVALID_ARG);
    drag.uris_newline = "file:///one\nfile:///two";
    assert(OHAbility_StartDrag(&drag) == OH_ABILITY_ERROR_NOT_READY);
    OHAbility_DragData grouped_drag = {0};
    uint8_t text[] = {'a', 0, 'b'};
    OHAbility_DragEntry entry = {"general.plain-text", text, sizeof(text), 0};
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, &entry, 1) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    entry.length = 1;
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, &entry, 1) ==
           OH_ABILITY_ERROR_NOT_READY);
    OHAbility_DragEntry duplicate[] = {entry, entry};
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, duplicate, 2) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    duplicate[1].item = 1;
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, duplicate, 2) ==
           OH_ABILITY_ERROR_NOT_READY);
    entry.type = "general.file-uri";
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, &entry, 1) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    entry.type = "application/x-binary";
    entry.length = sizeof(text);
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, &entry, 1) ==
           OH_ABILITY_ERROR_NOT_READY);
    entry.type = "bad\nformat";
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, &entry, 1) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    OHAbility_DragEntry *many = calloc(OH_ABILITY_DRAG_MAX_ITEMS * 3, sizeof(*many));
    assert(many);
    for (unsigned int i = 0; i < OH_ABILITY_DRAG_MAX_ITEMS; ++i) {
        many[3 * i] = (OHAbility_DragEntry){"text/uri-list", (uint8_t *)"file:///a", 9, i};
        many[3 * i + 1] =
            (OHAbility_DragEntry){"application/x-files", (uint8_t *)"file:///a", 9, i};
        many[3 * i + 2] = (OHAbility_DragEntry){"general.file-uri", (uint8_t *)"file:///a", 9, i};
    }
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, many, OH_ABILITY_DRAG_MAX_ITEMS * 3) ==
           OH_ABILITY_ERROR_NOT_READY);
    many[0].item = OH_ABILITY_DRAG_MAX_ITEMS;
    assert(OHAbility_StartDragWithEntries(0, &grouped_drag, many, 1) ==
           OH_ABILITY_ERROR_INVALID_ARG);
    free(many);
    assert(OHAbility_SetDropOperation(9) == OH_ABILITY_ERROR_INVALID_ARG);
    fprintf(stderr, "C native: event ownership, per-window accessors, concurrent secrets/tree "
                    "snapshots, accessibility "
                    "queries/actions, PCM clipping/wrap/underrun passed\n");
}
