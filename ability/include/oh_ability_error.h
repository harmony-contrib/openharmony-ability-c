/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_ERROR_H
#define OH_ABILITY_ERROR_H

/* Error codes returned by OHAbility_* functions. */
typedef enum OHAbility_Error {
    OH_ABILITY_ERROR_OK = 0,
    OH_ABILITY_ERROR_INVALID_ARG = -1,
    OH_ABILITY_ERROR_NOT_READY = -2,
    OH_ABILITY_ERROR_DUPLICATE = -3,
    OH_ABILITY_ERROR_NOT_FOUND = -4,
    OH_ABILITY_ERROR_BRIDGE = -5,
    OH_ABILITY_ERROR_TIMEOUT = -6,
    OH_ABILITY_ERROR_CANCELLED = -7,
    OH_ABILITY_ERROR_QUEUE_FULL = -9,
    OH_ABILITY_ERROR_MAIN_THREAD = -8, /* thread-affine API called from the wrong thread */
    OH_ABILITY_ERROR_UNSUPPORTED = -10,
    OH_ABILITY_ERROR_NO_MEMORY = -11,
} OHAbility_Error;

#endif
