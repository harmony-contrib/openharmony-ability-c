/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_FILE_URI_H
#define OH_ABILITY_FILE_URI_H
#ifdef __cplusplus
extern "C" {
#endif
/* API 12+. Convert with the system's bundle-aware file URI rules. A successful
 * conversion does not grant access or guarantee existence. Outputs are malloc
 * owned and must be freed by the caller. Native error codes are preserved. */
int OHAbility_FileUri_FromPath(const char *path, unsigned int length, char **uri);
int OHAbility_FileUri_ToPath(const char *uri, unsigned int length, char **path);
#ifdef __cplusplus
}
#endif
#endif
