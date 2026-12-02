/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_ACCESSIBILITY_PROVIDER_H
#define OH_ABILITY_ACCESSIBILITY_PROVIDER_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct OHAbility_AccessibilityNode {
    int64_t id;
    int64_t parent_id;
    const int64_t *child_ids;
    size_t child_count;
    const char *role, *label, *value, *description;
    float x, y, width, height;
    bool focused, focusable, disabled, checked, has_checked, selected;
    bool password, editable, scrollable;
    uint32_t actions;
} OHAbility_AccessibilityNode;
/* Any thread; atomically replaces a deep copy for window_id (0 = main window,
 * positive = sub-window). NULL,0 clears that window's tree.
 * At most 4096 nodes per window. One root (parent_id=-1), unique nonnegative
 * IDs, consistent parent/child edges. IDs must fit int32_t because the NDK
 * element setters accept int32_t. Bounds are screen pixels; actions is the
 * ArkUI native action bit mask. Snapshot order supplies forward/backward
 * traversal order. */
int OHAbility_UpdateAccessibilityTree(uint32_t window_id,
                                      const OHAbility_AccessibilityNode *nodes,
                                      size_t count);
#ifdef __cplusplus
}
#endif
#endif
