/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_SECRETS_H
#define OH_ABILITY_SECRETS_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stddef.h>
#include <stdint.h>
/* Any thread. Service/account must be nonempty; their combined UTF-8 length
 * is at most 255 bytes. Secrets contain 1..1024 bytes (Asset Kit limits).
 * Get returns an independent allocation: the caller frees it with free().
 * Missing entries return OH_ABILITY_ERROR_NOT_FOUND. Host storage is volatile. */
int OHAbility_SecretSet(const char *service, const char *account, const uint8_t *data, size_t len);
int OHAbility_SecretGet(const char *service, const char *account, uint8_t **out_data,
                        size_t *out_len);
int OHAbility_SecretDelete(const char *service, const char *account);
#ifdef __cplusplus
}
#endif
#endif
