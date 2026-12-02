/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_CLIPBOARD_NATIVE_H
#define OH_ABILITY_CLIPBOARD_NATIVE_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
/* API 13+ native clipboard (mode 2 requires API 14+). No N-API value, ArkTS
 * bridge route or clipboard HAR is required. Open owns its snapshot/builder;
 * Close releases it. Native error codes are returned unchanged. Read copies
 * bytes into malloc storage, which the caller frees; Type strings are borrowed
 * until Close. Mode 0 reads, 1 writes, and 2 lists types without authorizing a
 * clipboard content read. Keep Observe's callback/userdata alive through
 * Unobserve; callbacks may run on native service threads and must only enqueue
 * application work. */
typedef struct OHAbility_ClipboardNative OHAbility_ClipboardNative;
OHAbility_ClipboardNative *OHAbility_ClipboardNative_Open(int write, int *status);
void OHAbility_ClipboardNative_Close(OHAbility_ClipboardNative *);
int OHAbility_ClipboardNative_RecordCount(OHAbility_ClipboardNative *);
int OHAbility_ClipboardNative_AddRecord(OHAbility_ClipboardNative *);
const char *OHAbility_ClipboardNative_Type(OHAbility_ClipboardNative *, int, int);
int OHAbility_ClipboardNative_TypeCount(OHAbility_ClipboardNative *, int);
int OHAbility_ClipboardNative_Read(OHAbility_ClipboardNative *, int, const char *, unsigned char **,
                                   unsigned int *);
int OHAbility_ClipboardNative_Add(OHAbility_ClipboardNative *, const char *, const unsigned char *,
                                  unsigned int);
int OHAbility_ClipboardNative_Commit(OHAbility_ClipboardNative *);
typedef struct OHAbility_ClipboardNativeObserver OHAbility_ClipboardNativeObserver;
OHAbility_ClipboardNativeObserver *OHAbility_ClipboardNative_Observe(void (*changed)(void *),
                                                                     void *, int *);
void OHAbility_ClipboardNative_Unobserve(OHAbility_ClipboardNativeObserver *);
#ifdef __cplusplus
}
#endif
#endif
