/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_state.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__OHOS__) || defined(OH_ABILITY_NATIVE_TESTS)
#include <arkui/native_interface_accessibility.h>
#endif

#define OH_ACCESS_SLOTS (OHABILITY_MAX_WINDOWS + 1)

typedef struct OHAbility_AccessSlot {
    bool in_use;
    uint32_t window_id;
    char instance_id[32];
    OHAbility_AccessibilityNode *tree;
    size_t tree_count;
    int64_t accessibility_focus;
    int64_t cursor_node;
    int32_t cursor_position;
    bool provider_active;
#ifdef __OHOS__
    ArkUI_AccessibilityProvider *provider;
#endif
} OHAbility_AccessSlot;

static pthread_mutex_t tree_lock = PTHREAD_MUTEX_INITIALIZER;
static OHAbility_AccessSlot slots[OH_ACCESS_SLOTS];

static void init_slot_locked(OHAbility_AccessSlot *slot, uint32_t window_id) {
    memset(slot, 0, sizeof(*slot));
    slot->in_use = true;
    slot->window_id = window_id;
    slot->accessibility_focus = -1;
    slot->cursor_node = -1;
    snprintf(slot->instance_id, sizeof(slot->instance_id), "oh_ability_win_%u", window_id);
}

static OHAbility_AccessSlot *find_slot_locked(uint32_t window_id, bool create) {
    if (window_id == 0) {
        if (!slots[0].in_use)
            init_slot_locked(&slots[0], 0);
        return &slots[0];
    }
    OHAbility_AccessSlot *free_slot = NULL;
    for (size_t i = 1; i < OH_ACCESS_SLOTS; ++i) {
        if (slots[i].in_use && slots[i].window_id == window_id)
            return &slots[i];
        if (!slots[i].in_use && !free_slot)
            free_slot = &slots[i];
    }
    if (!create || !free_slot)
        return NULL;
    init_slot_locked(free_slot, window_id);
    return free_slot;
}

static void maybe_reclaim_slot_locked(OHAbility_AccessSlot *slot) {
    if (slot && slot->window_id != 0 && !slot->provider_active && slot->tree_count == 0)
        slot->in_use = false;
}

static ptrdiff_t find_node(const OHAbility_AccessibilityNode *nodes, size_t count, int64_t id) {
    for (size_t i = 0; i < count; ++i)
        if (nodes[i].id == id)
            return (ptrdiff_t)i;
    return -1;
}

static void free_tree(OHAbility_AccessibilityNode *nodes, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        free((void *)nodes[i].child_ids);
        free((void *)nodes[i].role);
        free((void *)nodes[i].label);
        free((void *)nodes[i].value);
        free((void *)nodes[i].description);
    }
    free(nodes);
}

static int validate_tree(const OHAbility_AccessibilityNode *nodes, size_t count) {
    if ((!nodes && count) || count > 4096)
        return OH_ABILITY_ERROR_INVALID_ARG;
    size_t roots = 0, focused = 0;
    ptrdiff_t parents[4096];
    uint8_t incoming[4096] = {0}, visited[4096] = {0};
    for (size_t i = 0; i < count; ++i) {
        const OHAbility_AccessibilityNode *n = &nodes[i];
        double right = (double)n->x + n->width, bottom = (double)n->y + n->height;
        if (n->id < 0 || n->id > INT32_MAX || n->parent_id < -1 || n->parent_id > INT32_MAX ||
            n->child_count > count || (n->child_count && !n->child_ids) || !isfinite(n->x) ||
            !isfinite(n->y) || !isfinite(n->width) || !isfinite(n->height) || n->width < 0 ||
            n->height < 0 || n->x < INT32_MIN || n->y < INT32_MIN || right > INT32_MAX ||
            bottom > INT32_MAX || find_node(nodes, i, n->id) >= 0)
            return OH_ABILITY_ERROR_INVALID_ARG;
        roots += n->parent_id == -1;
        focused += n->focused;
        parents[i] = find_node(nodes, count, n->parent_id);
        if (n->parent_id != -1 && parents[i] < 0)
            return OH_ABILITY_ERROR_INVALID_ARG;
    }
    if ((count && roots != 1) || focused > 1)
        return OH_ABILITY_ERROR_INVALID_ARG;
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = 0; j < nodes[i].child_count; ++j) {
            ptrdiff_t child = find_node(nodes, count, nodes[i].child_ids[j]);
            if (child < 0 || parents[child] != (ptrdiff_t)i || incoming[child]++)
                return OH_ABILITY_ERROR_INVALID_ARG;
        }
    }
    for (size_t i = 0; i < count; ++i) {
        if (parents[i] >= 0 && !incoming[i])
            return OH_ABILITY_ERROR_INVALID_ARG;
        ptrdiff_t at = (ptrdiff_t)i;
        while (at >= 0 && !visited[at]) {
            visited[at] = 1;
            at = parents[at];
        }
        if (at >= 0 && visited[at] == 1)
            return OH_ABILITY_ERROR_INVALID_ARG;
        at = (ptrdiff_t)i;
        while (at >= 0 && visited[at] == 1) {
            visited[at] = 2;
            at = parents[at];
        }
    }
    return 0;
}

int OHAbility_UpdateAccessibilityTree(uint32_t window_id, const OHAbility_AccessibilityNode *nodes,
                                      size_t count) {
    int rc = validate_tree(nodes, count);
    if (rc)
        return rc;
    OHAbility_AccessibilityNode *copy = count ? calloc(count, sizeof(*copy)) : NULL;
    if (count && !copy)
        return OH_ABILITY_ERROR_BRIDGE;
    for (size_t i = 0; i < count; ++i) {
        copy[i] = nodes[i];
        copy[i].child_ids = NULL;
        copy[i].role = oh_strdup(nodes[i].role);
        copy[i].label = oh_strdup(nodes[i].label);
        copy[i].value = oh_strdup(nodes[i].value);
        copy[i].description = oh_strdup(nodes[i].description);
        if (nodes[i].child_count) {
            int64_t *children = malloc(nodes[i].child_count * sizeof(*children));
            if (children)
                memcpy(children, nodes[i].child_ids, nodes[i].child_count * sizeof(*children));
            copy[i].child_ids = children;
        }
        if (!copy[i].role || !copy[i].label || !copy[i].value || !copy[i].description ||
            (copy[i].child_count && !copy[i].child_ids)) {
            free_tree(copy, i + 1);
            return OH_ABILITY_ERROR_BRIDGE;
        }
    }
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(window_id, count > 0);
    if (!slot) {
        pthread_mutex_unlock(&tree_lock);
        free_tree(copy, count);
        return count > 0 ? OH_ABILITY_ERROR_BRIDGE : 0;
    }
    OHAbility_AccessibilityNode *old = slot->tree;
    size_t old_count = slot->tree_count;
    slot->tree = copy;
    slot->tree_count = count;
    if (find_node(slot->tree, slot->tree_count, slot->accessibility_focus) < 0)
        slot->accessibility_focus = -1;
    maybe_reclaim_slot_locked(slot);
    pthread_mutex_unlock(&tree_lock);
    free_tree(old, old_count);
    return 0;
}

#if defined(__OHOS__) || defined(OH_ABILITY_NATIVE_TESTS)
static OHAbility_AccessSlot *slot_for_instance_locked(const char *instance_id) {
    if (!instance_id)
        return find_slot_locked(0, false);
    const char *prefix = "oh_ability_win_";
    size_t plen = strlen(prefix);
    if (strncmp(instance_id, prefix, plen) != 0)
        return NULL;
    char *end = NULL;
    unsigned long wid = strtoul(instance_id + plen, &end, 10);
    if (!*(instance_id + plen) || !end || *end != '\0' || wid > UINT32_MAX)
        return NULL;
    return find_slot_locked((uint32_t)wid, false);
}

static ptrdiff_t lookup_slot(const OHAbility_AccessSlot *slot, int64_t id) {
    if (!slot || !slot->provider_active)
        return -1;
    if (id == -1) {
        for (size_t i = 0; i < slot->tree_count; ++i)
            if (slot->tree[i].parent_id == -1)
                return (ptrdiff_t)i;
    }
    return find_node(slot->tree, slot->tree_count, id);
}

static bool descendant_slot(const OHAbility_AccessSlot *slot, size_t index, int64_t root) {
    for (;;) {
        if (slot->tree[index].id == root)
            return true;
        ptrdiff_t parent = find_node(slot->tree, slot->tree_count, slot->tree[index].parent_id);
        if (parent < 0)
            return false;
        index = (size_t)parent;
    }
}

static int32_t utf16_length(const char *value) {
    int32_t count = 0;
    for (const unsigned char *p = (const unsigned char *)value; *p && count < INT32_MAX - 2; ++p)
        if ((*p & 0xc0) != 0x80)
            count += (*p >= 0xf0 && *p <= 0xf4) ? 2 : 1;
    return count;
}

static int fill_info_slot(const OHAbility_AccessSlot *slot, size_t index,
                          ArkUI_AccessibilityElementInfo *info) {
    if (!info)
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_OUT_OF_MEMORY;
    const OHAbility_AccessibilityNode *n = &slot->tree[index];
    ArkUI_AccessibleRect rect = {(int32_t)n->x, (int32_t)n->y, (int32_t)((double)n->x + n->width),
                                 (int32_t)((double)n->y + n->height)};
    ArkUI_AccessibleAction actions[32];
    int32_t action_count = 0;
    for (unsigned i = 0; i < 31; ++i)
        if (n->actions & (UINT32_C(1) << i))
            actions[action_count++] =
                (ArkUI_AccessibleAction){(ArkUI_Accessibility_ActionType)(UINT32_C(1) << i), ""};
    int rc = 0;
#define SET(name, value)                                                                           \
    do {                                                                                           \
        if (OH_ArkUI_AccessibilityElementInfoSet##name(info, value))                               \
            rc = -1;                                                                               \
    } while (0)
    SET(ElementId, (int32_t)n->id);
    SET(ParentId, (int32_t)n->parent_id);
    SET(ComponentType, n->role);
    SET(Contents, n->value);
    SET(AccessibilityText, n->label);
    SET(AccessibilityDescription, n->description);
    SET(ScreenRect, &rect);
    SET(Focused, n->focused);
    SET(AccessibilityFocused, n->id == slot->accessibility_focus);
    SET(Focusable, n->focusable);
    SET(Enabled, !n->disabled);
    SET(Visible, true);
    SET(Checkable, n->has_checked);
    SET(Checked, n->checked);
    SET(Selected, n->selected);
    SET(IsPassword, n->password);
    SET(Editable, n->editable);
    SET(Scrollable, n->scrollable);
    SET(Clickable, !!(n->actions & ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLICK));
    SET(LongClickable, !!(n->actions & ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_LONG_CLICK));
#undef SET
    if (OH_ArkUI_AccessibilityElementInfoSetChildNodeIds(info, (int32_t)n->child_count,
                                                         (int64_t *)n->child_ids) ||
        OH_ArkUI_AccessibilityElementInfoSetOperationActions(info, action_count, actions))
        rc = -1;
    return rc;
}

static int32_t find_by_id_inst(const char *instance_id, int64_t id,
                               ArkUI_AccessibilitySearchMode mode, int32_t request,
                               ArkUI_AccessibilityElementInfoList *list) {
    (void)request;
    if (!list || ((unsigned)mode & ~15u))
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_BAD_PARAMETER;
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t index = lookup_slot(slot, id);
    int rc = -1;
    if (index >= 0) {
        rc = fill_info_slot(slot, (size_t)index, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
        for (size_t i = 0; !rc && i < slot->tree_count; ++i) {
            if (i == (size_t)index)
                continue;
            bool include =
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_PREDECESSORS) &&
                 descendant_slot(slot, (size_t)index, slot->tree[i].id)) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_SIBLINGS) &&
                 slot->tree[i].parent_id == slot->tree[index].parent_id) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_CHILDREN) &&
                 slot->tree[i].parent_id == slot->tree[index].id) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_RECURSIVE_CHILDREN) &&
                 descendant_slot(slot, i, slot->tree[index].id));
            if (include)
                rc = fill_info_slot(slot, i, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
        }
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static int32_t find_by_text_inst(const char *instance_id, int64_t id, const char *text,
                                 int32_t request, ArkUI_AccessibilityElementInfoList *list) {
    (void)request;
    if (!text || !list)
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_BAD_PARAMETER;
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t root = lookup_slot(slot, id);
    int rc = root < 0 ? -1 : 0;
    for (size_t i = 0; root >= 0 && !rc && i < slot->tree_count; ++i)
        if (descendant_slot(slot, i, slot->tree[root].id) &&
            (strstr(slot->tree[i].label, text) ||
             (!slot->tree[i].password && strstr(slot->tree[i].value, text)) ||
             strstr(slot->tree[i].description, text)))
            rc = fill_info_slot(slot, i, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static int32_t find_focused_inst(const char *instance_id, int64_t id,
                                 ArkUI_AccessibilityFocusType type, int32_t request,
                                 ArkUI_AccessibilityElementInfo *info) {
    (void)request;
    if (type != ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_INPUT &&
        type != ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_ACCESSIBILITY)
        return -2;
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t root = lookup_slot(slot, id);
    int rc = -1;
    for (size_t i = 0; root >= 0 && i < slot->tree_count; ++i)
        if ((type == ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_INPUT
                 ? slot->tree[i].focused
                 : slot->tree[i].id == slot->accessibility_focus) &&
            descendant_slot(slot, i, slot->tree[root].id)) {
            rc = fill_info_slot(slot, i, info);
            break;
        }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static int32_t find_next_inst(const char *instance_id, int64_t id,
                              ArkUI_AccessibilityFocusMoveDirection direction, int32_t request,
                              ArkUI_AccessibilityElementInfo *info) {
    (void)request;
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t index = lookup_slot(slot, id), best = -1;
    double best_distance = HUGE_VAL;
    for (size_t i = 0; index >= 0 && i < slot->tree_count; ++i) {
        if (i == (size_t)index || !slot->tree[i].focusable || slot->tree[i].disabled)
            continue;
        double dx = (double)slot->tree[i].x + slot->tree[i].width / 2 - slot->tree[index].x -
                    slot->tree[index].width / 2;
        double dy = (double)slot->tree[i].y + slot->tree[i].height / 2 - slot->tree[index].y -
                    slot->tree[index].height / 2;
        double distance = dx * dx + dy * dy;
        bool eligible = false;
        switch (direction) {
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_FORWARD:
            eligible = i > (size_t)index;
            distance = (double)i - index;
            break;
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_BACKWARD:
            eligible = i < (size_t)index;
            distance = (double)index - i;
            break;
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_UP:
            eligible = dy < 0;
            break;
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_DOWN:
            eligible = dy > 0;
            break;
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_LEFT:
            eligible = dx < 0;
            break;
        case ARKUI_ACCESSIBILITY_NATIVE_DIRECTION_RIGHT:
            eligible = dx > 0;
            break;
        default:
            break;
        }
        if (eligible && distance < best_distance) {
            best = (ptrdiff_t)i;
            best_distance = distance;
        }
    }
    int rc = best < 0 ? -1 : fill_info_slot(slot, (size_t)best, info);
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static const char *action_argument(ArkUI_AccessibilityActionArguments *args, const char *key) {
    char *value = NULL;
    if (args)
        OH_ArkUI_FindAccessibilityActionArgumentByKey(args, key, &value);
    return value ? value : "";
}

static int32_t execute_action_inst(const char *instance_id, int64_t id,
                                   ArkUI_Accessibility_ActionType action,
                                   ArkUI_AccessibilityActionArguments *args, int32_t request) {
    (void)request;
    const char *argument = "";
    char selection[128];
    if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_TEXT)
        argument = action_argument(args, "setText");
    else if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION)
        argument = action_argument(args, "offset");
    else if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SELECT_TEXT) {
        const char *start = action_argument(args, "selectTextBegin");
        const char *end = action_argument(args, "selectTextEnd");
        if (strlen(start) > 32 || strlen(end) > 32)
            return -2;
        snprintf(selection, sizeof(selection), "%s,%s", start, end);
        argument = selection;
    } else if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_NEXT_HTML_ITEM ||
               action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_PREVIOUS_HTML_ITEM)
        argument = action_argument(args, "htmlElement");
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t index = lookup_slot(slot, id);
    bool focus_action = action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS ||
                        action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS;
    int rc = -1;
    uint32_t bit = (uint32_t)action;
    if (index >= 0 && !slot->tree[index].disabled && bit && !(bit & (bit - 1)) &&
        ((slot->tree[index].actions & bit) || (focus_action && slot->tree[index].focusable))) {
        int32_t cursor = 0;
        bool valid = true;
        if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION) {
            char *end;
            long position = strtol(argument, &end, 10);
            valid = *argument && !*end && position >= 0 &&
                    position <= utf16_length(slot->tree[index].value);
            if (valid)
                cursor = (int32_t)position;
        }
        OHAbility_Event event = {
            .kind = OH_ABILITY_EVENT_ACCESSIBILITY_ACTION,
            .window_id = slot->window_id,
        };
        event.data.accessibility_action.node_id = slot->tree[index].id;
        event.data.accessibility_action.action = action;
        event.data.accessibility_action.argument = argument;
        if (valid && !oh_event_post(&event)) {
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS)
                slot->accessibility_focus = slot->tree[index].id;
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS &&
                slot->accessibility_focus == slot->tree[index].id)
                slot->accessibility_focus = -1;
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION) {
                slot->cursor_node = slot->tree[index].id;
                slot->cursor_position = cursor;
            }
            rc = 0;
        }
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static int32_t clear_focus_inst(const char *instance_id) {
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    int rc = 0;
    if (slot && slot->provider_active && slot->accessibility_focus >= 0) {
        OHAbility_Event event = {
            .kind = OH_ABILITY_EVENT_ACCESSIBILITY_ACTION,
            .window_id = slot->window_id,
        };
        event.data.accessibility_action.node_id = slot->accessibility_focus;
        event.data.accessibility_action.action =
            ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS;
        rc = oh_event_post(&event);
        if (!rc)
            slot->accessibility_focus = -1;
    }
    pthread_mutex_unlock(&tree_lock);
    return rc ? -1 : 0;
}

static int32_t get_cursor_inst(const char *instance_id, int64_t id, int32_t request,
                               int32_t *position) {
    (void)request;
    if (!position)
        return -2;
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = slot_for_instance_locked(instance_id);
    ptrdiff_t index = lookup_slot(slot, id);
    int rc = -1;
    if (index >= 0 && slot->tree[index].editable) {
        int32_t length = utf16_length(slot->tree[index].value);
        *position = slot->tree[index].id == slot->cursor_node && slot->cursor_position <= length
                        ? slot->cursor_position
                        : length;
        rc = 0;
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}

static ArkUI_AccessibilityProviderCallbacksWithInstance callbacks_with_instance = {
    .findAccessibilityNodeInfosById = find_by_id_inst,
    .findAccessibilityNodeInfosByText = find_by_text_inst,
    .findFocusedAccessibilityNode = find_focused_inst,
    .findNextFocusAccessibilityNode = find_next_inst,
    .executeAccessibilityAction = execute_action_inst,
    .clearFocusedFocusAccessibilityNode = clear_focus_inst,
    .getAccessibilityNodeCursorPosition = get_cursor_inst,
};

static int32_t find_by_id_main(int64_t id, ArkUI_AccessibilitySearchMode mode, int32_t request,
                               ArkUI_AccessibilityElementInfoList *list) {
    return find_by_id_inst(NULL, id, mode, request, list);
}
static int32_t find_by_text_main(int64_t id, const char *text, int32_t request,
                                 ArkUI_AccessibilityElementInfoList *list) {
    return find_by_text_inst(NULL, id, text, request, list);
}
static int32_t find_focused_main(int64_t id, ArkUI_AccessibilityFocusType type, int32_t request,
                                 ArkUI_AccessibilityElementInfo *info) {
    return find_focused_inst(NULL, id, type, request, info);
}
static int32_t find_next_main(int64_t id, ArkUI_AccessibilityFocusMoveDirection direction,
                              int32_t request, ArkUI_AccessibilityElementInfo *info) {
    return find_next_inst(NULL, id, direction, request, info);
}
static int32_t execute_action_main(int64_t id, ArkUI_Accessibility_ActionType action,
                                   ArkUI_AccessibilityActionArguments *args, int32_t request) {
    return execute_action_inst(NULL, id, action, args, request);
}
static int32_t clear_focus_main(void) { return clear_focus_inst(NULL); }
static int32_t get_cursor_main(int64_t id, int32_t request, int32_t *position) {
    return get_cursor_inst(NULL, id, request, position);
}

static ArkUI_AccessibilityProviderCallbacks callbacks_main = {
    .findAccessibilityNodeInfosById = find_by_id_main,
    .findAccessibilityNodeInfosByText = find_by_text_main,
    .findFocusedAccessibilityNode = find_focused_main,
    .findNextFocusAccessibilityNode = find_next_main,
    .executeAccessibilityAction = execute_action_main,
    .clearFocusedFocusAccessibilityNode = clear_focus_main,
    .getAccessibilityNodeCursorPosition = get_cursor_main,
};

#ifdef OH_ABILITY_NATIVE_TESTS
ArkUI_AccessibilityProviderCallbacks *oh_accessibility_test_callbacks(void) {
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(0, true);
    if (slot)
        slot->provider_active = true;
    pthread_mutex_unlock(&tree_lock);
    return &callbacks_main;
}

ArkUI_AccessibilityProviderCallbacksWithInstance *
oh_accessibility_test_callbacks_with_instance(uint32_t window_id, char *out_instance_id,
                                              size_t cap) {
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(window_id, true);
    if (slot) {
        slot->provider_active = true;
        if (out_instance_id && cap > 0)
            snprintf(out_instance_id, cap, "%s", slot->instance_id);
    }
    pthread_mutex_unlock(&tree_lock);
    return slot ? &callbacks_with_instance : NULL;
}

void oh_accessibility_test_detach(uint32_t window_id) {
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(window_id, false);
    if (slot) {
        slot->provider_active = false;
        slot->accessibility_focus = slot->cursor_node = -1;
        maybe_reclaim_slot_locked(slot);
    }
    pthread_mutex_unlock(&tree_lock);
    OHAbility_UpdateAccessibilityTree(window_id, NULL, 0);
}
#endif

#ifdef __OHOS__
int oh_accessibility_attach(ArkUI_NodeHandle node, uint32_t window_id) {
    /* API 23 accepts CUSTOM nodes only. Our mounted XComponent uses the API 13
     * provider accessor in xcomponent.c (the sole owner of its NDK header). */
    ArkUI_AccessibilityProvider *provider = NULL;
    if (__builtin_available(ohos 23.0.0, *)) {
        if (OH_ArkUI_NativeModule_GetNativeAccessibilityProvider(&node, &provider))
            provider = NULL;
    }
    if (!provider) {
        if (oh_xc_accessibility_provider(window_id, &provider) || !provider)
            return OH_ABILITY_ERROR_NOT_READY;
    }
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(window_id, true);
    if (!slot) {
        pthread_mutex_unlock(&tree_lock);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    slot->provider = provider;
    slot->provider_active = true;
    char instance_id[32];
    snprintf(instance_id, sizeof(instance_id), "%s", slot->instance_id);
    pthread_mutex_unlock(&tree_lock);

    int32_t rc = 0;
    if (__builtin_available(ohos 15.0.0, *)) {
        rc = OH_ArkUI_AccessibilityProviderRegisterCallbackWithInstance(instance_id, provider,
                                                                        &callbacks_with_instance);
    } else if (window_id == 0) {
        rc = OH_ArkUI_AccessibilityProviderRegisterCallback(provider, &callbacks_main);
    } else {
        /* API 13-14 has no per-instance callback registration; leave sub-window
         * mounted without an accessibility provider rather than aborting mount. */
        oh_accessibility_detach(window_id);
        return 0;
    }
    if (rc) {
        oh_accessibility_detach(window_id);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    return 0;
}

void oh_accessibility_detach(uint32_t window_id) {
    pthread_mutex_lock(&tree_lock);
    OHAbility_AccessSlot *slot = find_slot_locked(window_id, false);
    if (slot) {
        slot->provider_active = false;
        slot->accessibility_focus = slot->cursor_node = -1;
        /* The provider is borrowed from the node and dies with it. All callback
         * storage is static; late queries see provider_active=false. */
        slot->provider = NULL;
        maybe_reclaim_slot_locked(slot);
    }
    pthread_mutex_unlock(&tree_lock);
    OHAbility_UpdateAccessibilityTree(window_id, NULL, 0);
}
#endif
#endif
