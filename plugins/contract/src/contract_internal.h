/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_CONTRACT_INTERNAL_H
#define OH_CONTRACT_INTERNAL_H
#include <oh_ability_contract.h>
#include <stddef.h>
typedef enum {
    OC_BOOL,
    OC_U8,
    OC_U16,
    OC_U32,
    OC_I32,
    OC_I64,
    OC_F64,
    OC_STRING,
    OC_OBJECT,
    OC_LIST,
    OC_MAP,
    OC_LENGTH
} OC_Kind;
typedef struct OC_Type OC_Type;
typedef struct {
    const char *name;
    size_t offset;
    size_t present;
    const OC_Type *type;
} OC_Field;
struct OC_Type {
    OC_Kind kind;
    size_t size;
    const OC_Field *fields;
    size_t count;
    const OC_Type *item;
};
#define OC_REQUIRED SIZE_MAX
extern const OC_Type oc_bool, oc_u8, oc_u16, oc_u32, oc_i32, oc_i64, oc_f64, oc_string;
extern const OC_Type oc_strings, oc_bytes, oc_i32s, oc_i64s, oc_map, oc_length;
void *oc_clone(const OC_Type *type, const void *value);
void oc_destroy(const OC_Type *type, void *value);
void oc_clear(const OC_Type *type, void *value);
int oc_encode(napi_env env, const OC_Type *type, const void *value, napi_value *out);
int oc_decode(napi_env env, const OC_Type *type, napi_value value, void *out);
typedef void (*OC_Completion)(int, const void *, const char *, void *);
int oc_async(const OHAbility_BridgeMethod *, const OC_Type *, const OC_Type *, const void *,
             const OHAbility_CallOptions *, OC_Completion, void *, uint32_t);
napi_value oc_promise(napi_env, const OHAbility_BridgeMethod *, const OC_Type *, const void *,
                      const OHAbility_CallOptions *, uint32_t);
int oc_sync(napi_env, const OHAbility_BridgeMethod *, const OC_Type *, const OC_Type *,
            const void *, void *);
int oc_worker(const OHAbility_BridgeMethod *, const OC_Type *, const OC_Type *, const void *,
              void *, const OHAbility_CallOptions *);
typedef struct {
    napi_env env;
    const OC_Type *type;
    napi_value value;
    int status;
    bool replied;
} OC_Reply;
int oc_reply(const void *response, void *context);
bool oc_named(const char *request_type, const char *response_type, const char *expected_request,
              const char *expected_response);
void oc_discard_exception(napi_env env);
#endif
