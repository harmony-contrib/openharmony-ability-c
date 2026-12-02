/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_CONTRACT_H
#define OH_ABILITY_CONTRACT_H
#include <oh_ability.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Native values only. A zero initializer means all optional fields are absent.
 * Input strings/arrays are borrowed until a call returns; async calls copy them.
 * Result values and error messages are borrowed for the completion callback.
 * Use the generated Clone/Destroy pair to retain a result. Never Destroy an input
 * containing application-owned strings. Callbacks may run with CANCELLED at teardown. */
typedef struct {
    const char *const *data;
    size_t length;
} OHAbility_StringList;
typedef struct {
    const uint8_t *data;
    size_t length;
} OHAbility_ByteList;
typedef struct {
    const int32_t *data;
    size_t length;
} OHAbility_Int32List;
typedef struct {
    const int64_t *data;
    size_t length;
} OHAbility_Int64List;
typedef struct {
    const char *key;
    const char *value;
} OHAbility_StringEntry;
typedef struct {
    const OHAbility_StringEntry *data;
    size_t length;
} OHAbility_StringMap;
typedef enum { OH_ABILITY_LENGTH_NUMBER = 0, OH_ABILITY_LENGTH_STRING = 1 } OHAbility_LengthKind;
typedef struct {
    OHAbility_LengthKind kind;
    double number;
    const char *text;
} OHAbility_Length;
/* NULL options selects the facade default (matching Rust). A timeout_ms of zero
 * explicitly selects the host default. Interactive/snapshot calls have longer defaults. */
typedef struct {
    uint32_t timeout_ms;
} OHAbility_CallOptions;
#ifdef __cplusplus
}
#endif
#endif
