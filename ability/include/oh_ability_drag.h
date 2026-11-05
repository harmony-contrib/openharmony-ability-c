#ifndef OH_ABILITY_DRAG_H
#define OH_ABILITY_DRAG_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* All inputs are borrowed for StartDrag; the framework retains native copies.
 * URIs are newline-separated file:// URIs. Preview is tightly packed RGBA8888.
 * pointer_id identifies the active touch/mouse pointer initiating the drag. */
typedef struct OHAbility_DragData {
    const char *text;
    const char *uris_newline;
    int32_t pointer_id;
    const uint8_t *preview_rgba;
    uint32_t preview_width, preview_height;
    float preview_touch_x, preview_touch_y;
} OHAbility_DragData;
/* Main thread, with a mounted node. Operation: 0 = copy, 1 = move. */
int OHAbility_SetDropEnabled(bool enabled);
int OHAbility_SetDropOperation(int32_t operation);
int OHAbility_StartDrag(const OHAbility_DragData *data);
#ifdef __cplusplus
}
#endif
#endif
