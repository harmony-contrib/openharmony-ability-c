/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_DRAG_H
#define OH_ABILITY_DRAG_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define OH_ABILITY_DRAG_MAX_ITEMS 1024
#define OH_ABILITY_DRAG_MAX_ENTRIES 4096
/* All inputs are borrowed for StartDrag; the framework retains native copies.
 * URIs are newline-separated file:// URIs. Preview is tightly packed RGBA8888.
 * pointer_id identifies the active touch/mouse pointer initiating the drag. */
typedef struct OHAbility_DragEntry {
    const char *type;
    const uint8_t *data;
    size_t length;
    uint32_t item;
} OHAbility_DragEntry;
/* Entries: at most OH_ABILITY_DRAG_MAX_ENTRIES, 16 MiB total, type IDs <=255 bytes.
 * Item indices are below OH_ABILITY_DRAG_MAX_ITEMS.
 * Native events deep-copy entries; item identifies the source UDMF record.
 * Plain text, HTML, single file URIs and hyperlinks use typed UDMF records;
 * other formats (including lossless text/uri-list) use general entries.
 * Structured text/URI entries supersede the corresponding legacy summaries
 * when starting a drag, so alternate formats stay in the same record. */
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
int OHAbility_StartDragWithEntries(uint32_t window_id, const OHAbility_DragData *data,
                                   const OHAbility_DragEntry *entries, size_t count);
#ifdef __cplusplus
}
#endif
#endif
