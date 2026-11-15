#ifndef OH_ABILITY_DISPLAY_LAYOUT_H
#define OH_ABILITY_DISPLAY_LAYOUT_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct OHAbility_DisplayPosition {
    int32_t x, y;
    uint32_t source_mode;
} OHAbility_DisplayPosition;

/* API 20+. Coordinates are physical pixels relative to the primary display.
 * MAIN and EXTEND have actual positions; other source modes report (0, 0), as
 * specified by the platform. The caller owns the result, cleared on failure. */
int OHAbility_DisplayPosition_Get(uint64_t display_id, OHAbility_DisplayPosition *out);

#ifdef __cplusplus
}
#endif
#endif
