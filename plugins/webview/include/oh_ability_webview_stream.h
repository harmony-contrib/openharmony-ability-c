/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_WEBVIEW_STREAM_H
#define OH_ABILITY_WEBVIEW_STREAM_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct OHAbility_WebHeader {
    const char *name, *value;
} OHAbility_WebHeader;
/* Callback inputs are borrowed only until return. Request bodies are copied,
 * limited to 64 MiB total across at most 32 active requests. on_request returns nonzero to accept.
 * on_stop can run on any ArkWeb thread and is also delivered when the consumer finishes/fails. */
typedef struct OHAbility_WebStreamCallbacks {
    int (*on_request)(uint64_t token, const char *url, const char *method,
                      const OHAbility_WebHeader *headers, size_t header_count, const uint8_t *body,
                      size_t body_length, void *userdata);
    void (*on_stop)(uint64_t token, void *userdata);
    void *userdata;
} OHAbility_WebStreamCallbacks;
/* Bind before creating the controller. Bindings/userdata have module lifetime.
 * Functions below are thread safe; expired tokens deterministically fail. */
int OHAbility_Webview_BindStream(const char *id, const char *scheme,
                                 const OHAbility_WebStreamCallbacks *callbacks);
/* Duplex requests are delivered as soon as their headers arrive. ReadUpload must
 * run outside on_request (on a worker), and pulls at most one 64 KiB chunk ahead.
 * There is no fixed total upload size or request-count limit. Resources are
 * bounded per active reader; allocation failure is reported by the platform.
 * CloseUpload discards unread upload bytes without canceling the response. */
typedef struct OHAbility_WebDuplexCallbacks {
    int (*on_request)(uint64_t token, const char *url, const char *method,
                      const OHAbility_WebHeader *headers, size_t header_count, void *userdata);
    void (*on_stop)(uint64_t token, void *userdata);
    void *userdata;
} OHAbility_WebDuplexCallbacks;
int OHAbility_Webview_BindDuplex(const char *id, const char *scheme,
                                 const OHAbility_WebDuplexCallbacks *callbacks);
/* Blocking read, thread safe; zero bytes means EOF. Stop/Fail wakes readers. */
int OHAbility_WebStream_ReadUpload(uint64_t token, uint8_t *data, size_t capacity, size_t *read);
void OHAbility_WebStream_CloseUpload(uint64_t token);
int OHAbility_WebStream_Respond(uint64_t token, int status, const OHAbility_WebHeader *headers,
                                size_t count);
/* Sends one chunk, <=64 KiB. No application-level full-response buffering.
 * ArkWeb controls downstream buffering; this is not a socket drain guarantee. */
int OHAbility_WebStream_Write(uint64_t token, const uint8_t *data, size_t length);
int OHAbility_WebStream_Finish(uint64_t token);
int OHAbility_WebStream_Fail(uint64_t token);
void OHAbility_WebStream_CancelAll(void);
#ifdef __cplusplus
}
#endif
#endif
