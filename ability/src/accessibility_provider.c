#include "oh_state.h"
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#if defined(__OHOS__) || defined(OH_ABILITY_NATIVE_TESTS)
#include <arkui/native_interface_accessibility.h>
#endif

static pthread_mutex_t tree_lock = PTHREAD_MUTEX_INITIALIZER;
static OHAbility_AccessibilityNode *tree;
static size_t tree_count;
static int64_t accessibility_focus = -1;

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

int OHAbility_UpdateAccessibilityTree(const OHAbility_AccessibilityNode *nodes, size_t count) {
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
    OHAbility_AccessibilityNode *old = tree;
    size_t old_count = tree_count;
    tree = copy;
    tree_count = count;
    if (find_node(tree, tree_count, accessibility_focus) < 0)
        accessibility_focus = -1;
    pthread_mutex_unlock(&tree_lock);
    free_tree(old, old_count);
    return 0;
}

#if defined(__OHOS__) || defined(OH_ABILITY_NATIVE_TESTS)
static int64_t cursor_node = -1;
static int32_t cursor_position;
static bool provider_active;
#ifdef __OHOS__
static ArkUI_AccessibilityProvider *provider;
#endif
static ptrdiff_t lookup(int64_t id) {
    if (!provider_active)
        return -1;
    if (id == -1) {
        for (size_t i = 0; i < tree_count; ++i)
            if (tree[i].parent_id == -1)
                return (ptrdiff_t)i;
    }
    return find_node(tree, tree_count, id);
}
static bool descendant(size_t index, int64_t root) {
    for (;;) {
        if (tree[index].id == root)
            return true;
        ptrdiff_t parent = find_node(tree, tree_count, tree[index].parent_id);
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
static int fill_info(size_t index, ArkUI_AccessibilityElementInfo *info) {
    if (!info)
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_OUT_OF_MEMORY;
    const OHAbility_AccessibilityNode *n = &tree[index];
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
    SET(AccessibilityFocused, n->id == accessibility_focus);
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
static int32_t find_by_id(int64_t id, ArkUI_AccessibilitySearchMode mode, int32_t request,
                          ArkUI_AccessibilityElementInfoList *list) {
    (void)request;
    if (!list || ((unsigned)mode & ~15u))
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_BAD_PARAMETER;
    pthread_mutex_lock(&tree_lock);
    ptrdiff_t index = lookup(id);
    int rc = -1;
    if (index >= 0) {
        rc = fill_info((size_t)index, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
        for (size_t i = 0; !rc && i < tree_count; ++i) {
            if (i == (size_t)index)
                continue;
            bool include =
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_PREDECESSORS) &&
                 descendant((size_t)index, tree[i].id)) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_SIBLINGS) &&
                 tree[i].parent_id == tree[index].parent_id) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_CHILDREN) &&
                 tree[i].parent_id == tree[index].id) ||
                ((mode & ARKUI_ACCESSIBILITY_NATIVE_SEARCH_MODE_PREFETCH_RECURSIVE_CHILDREN) &&
                 descendant(i, tree[index].id));
            if (include)
                rc = fill_info(i, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
        }
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static int32_t find_by_text(int64_t id, const char *text, int32_t request,
                            ArkUI_AccessibilityElementInfoList *list) {
    (void)request;
    if (!text || !list)
        return ARKUI_ACCESSIBILITY_NATIVE_RESULT_BAD_PARAMETER;
    pthread_mutex_lock(&tree_lock);
    ptrdiff_t root = lookup(id);
    int rc = root < 0 ? -1 : 0;
    for (size_t i = 0; root >= 0 && !rc && i < tree_count; ++i)
        if (descendant(i, tree[root].id) &&
            (strstr(tree[i].label, text) || (!tree[i].password && strstr(tree[i].value, text)) ||
             strstr(tree[i].description, text)))
            rc = fill_info(i, OH_ArkUI_AddAndGetAccessibilityElementInfo(list));
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static int32_t find_focused(int64_t id, ArkUI_AccessibilityFocusType type, int32_t request,
                            ArkUI_AccessibilityElementInfo *info) {
    (void)request;
    if (type != ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_INPUT &&
        type != ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_ACCESSIBILITY)
        return -2;
    pthread_mutex_lock(&tree_lock);
    ptrdiff_t root = lookup(id);
    int rc = -1;
    for (size_t i = 0; root >= 0 && i < tree_count; ++i)
        if ((type == ARKUI_ACCESSIBILITY_NATIVE_FOCUS_TYPE_INPUT
                 ? tree[i].focused
                 : tree[i].id == accessibility_focus) &&
            descendant(i, tree[root].id)) {
            rc = fill_info(i, info);
            break;
        }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static int32_t find_next(int64_t id, ArkUI_AccessibilityFocusMoveDirection direction,
                         int32_t request, ArkUI_AccessibilityElementInfo *info) {
    (void)request;
    pthread_mutex_lock(&tree_lock);
    ptrdiff_t index = lookup(id), best = -1;
    double best_distance = HUGE_VAL;
    for (size_t i = 0; index >= 0 && i < tree_count; ++i) {
        if (i == (size_t)index || !tree[i].focusable || tree[i].disabled)
            continue;
        double dx = (double)tree[i].x + tree[i].width / 2 - tree[index].x - tree[index].width / 2;
        double dy = (double)tree[i].y + tree[i].height / 2 - tree[index].y - tree[index].height / 2;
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
    int rc = best < 0 ? -1 : fill_info((size_t)best, info);
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static const char *action_argument(ArkUI_AccessibilityActionArguments *args, const char *key) {
    char *value = NULL;
    if (args)
        OH_ArkUI_FindAccessibilityActionArgumentByKey(args, key, &value);
    return value ? value : "";
}
static int32_t execute_action(int64_t id, ArkUI_Accessibility_ActionType action,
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
    ptrdiff_t index = lookup(id);
    bool focus_action = action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS ||
                        action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS;
    int rc = -1;
    uint32_t bit = (uint32_t)action;
    if (index >= 0 && !tree[index].disabled && bit && !(bit & (bit - 1)) &&
        ((tree[index].actions & bit) || (focus_action && tree[index].focusable))) {
        int32_t cursor = 0;
        bool valid = true;
        if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION) {
            char *end;
            long position = strtol(argument, &end, 10);
            valid =
                *argument && !*end && position >= 0 && position <= utf16_length(tree[index].value);
            if (valid)
                cursor = (int32_t)position;
        }
        OHAbility_Event event = {.kind = OH_ABILITY_EVENT_ACCESSIBILITY_ACTION};
        event.data.accessibility_action.node_id = tree[index].id;
        event.data.accessibility_action.action = action;
        event.data.accessibility_action.argument = argument;
        if (valid && !oh_event_post(&event)) {
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_GAIN_ACCESSIBILITY_FOCUS)
                accessibility_focus = tree[index].id;
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS &&
                accessibility_focus == tree[index].id)
                accessibility_focus = -1;
            if (action == ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_SET_CURSOR_POSITION) {
                cursor_node = tree[index].id;
                cursor_position = cursor;
            }
            rc = 0;
        }
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static int32_t clear_focus(void) {
    pthread_mutex_lock(&tree_lock);
    int rc = 0;
    if (accessibility_focus >= 0) {
        OHAbility_Event event = {.kind = OH_ABILITY_EVENT_ACCESSIBILITY_ACTION};
        event.data.accessibility_action.node_id = accessibility_focus;
        event.data.accessibility_action.action =
            ARKUI_ACCESSIBILITY_NATIVE_ACTION_TYPE_CLEAR_ACCESSIBILITY_FOCUS;
        rc = oh_event_post(&event);
        if (!rc)
            accessibility_focus = -1;
    }
    pthread_mutex_unlock(&tree_lock);
    return rc ? -1 : 0;
}
static int32_t get_cursor(int64_t id, int32_t request, int32_t *position) {
    (void)request;
    if (!position)
        return -2;
    pthread_mutex_lock(&tree_lock);
    ptrdiff_t index = lookup(id);
    int rc = -1;
    if (index >= 0 && tree[index].editable) {
        int32_t length = utf16_length(tree[index].value);
        *position =
            tree[index].id == cursor_node && cursor_position <= length ? cursor_position : length;
        rc = 0;
    }
    pthread_mutex_unlock(&tree_lock);
    return rc;
}
static ArkUI_AccessibilityProviderCallbacks callbacks = {
    .findAccessibilityNodeInfosById = find_by_id,
    .findAccessibilityNodeInfosByText = find_by_text,
    .findFocusedAccessibilityNode = find_focused,
    .findNextFocusAccessibilityNode = find_next,
    .executeAccessibilityAction = execute_action,
    .clearFocusedFocusAccessibilityNode = clear_focus,
    .getAccessibilityNodeCursorPosition = get_cursor,
};
#ifdef OH_ABILITY_NATIVE_TESTS
ArkUI_AccessibilityProviderCallbacks *oh_accessibility_test_callbacks(void) {
    provider_active = true;
    return &callbacks;
}
#endif
#ifdef __OHOS__
int oh_accessibility_attach(ArkUI_NodeHandle node) {
    /* API 23 accepts CUSTOM nodes only. Our mounted XComponent uses the API 13
     * provider accessor in xcomponent.c (the sole owner of its NDK header). */
    provider = NULL;
    if (__builtin_available(ohos 23.0.0, *)) {
        if (OH_ArkUI_NativeModule_GetNativeAccessibilityProvider(&node, &provider))
            provider = NULL;
    }
    if (!provider) {
        if (oh_xc_accessibility_provider(&provider) || !provider)
            return OH_ABILITY_ERROR_NOT_READY;
    }
    pthread_mutex_lock(&tree_lock);
    provider_active = true;
    pthread_mutex_unlock(&tree_lock);
    if (OH_ArkUI_AccessibilityProviderRegisterCallback(provider, &callbacks)) {
        oh_accessibility_detach();
        return OH_ABILITY_ERROR_BRIDGE;
    }
    return 0;
}
void oh_accessibility_detach(void) {
    pthread_mutex_lock(&tree_lock);
    provider_active = false;
    accessibility_focus = cursor_node = -1;
    pthread_mutex_unlock(&tree_lock);
    /* The provider is borrowed from the node and dies with it. All callback
     * storage is static; late queries see provider_active=false. */
    provider = NULL;
    OHAbility_UpdateAccessibilityTree(NULL, 0);
}
#endif
#endif
