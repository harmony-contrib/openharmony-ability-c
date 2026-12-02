/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "contract_internal.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define OC_LIMIT (64u * 1024u * 1024u)
#define OC_DEPTH 128u
#define OC_PRIMITIVE(name, tag, ctype) const OC_Type name = {tag, sizeof(ctype), NULL, 0, NULL}
OC_PRIMITIVE(oc_bool, OC_BOOL, bool);
OC_PRIMITIVE(oc_u8, OC_U8, uint8_t);
OC_PRIMITIVE(oc_u16, OC_U16, uint16_t);
OC_PRIMITIVE(oc_u32, OC_U32, uint32_t);
OC_PRIMITIVE(oc_i32, OC_I32, int32_t);
OC_PRIMITIVE(oc_i64, OC_I64, int64_t);
OC_PRIMITIVE(oc_f64, OC_F64, double);
OC_PRIMITIVE(oc_string, OC_STRING, const char *);
OC_PRIMITIVE(oc_map, OC_MAP, OHAbility_StringMap);
OC_PRIMITIVE(oc_length, OC_LENGTH, OHAbility_Length);
const OC_Type oc_strings = {OC_LIST, sizeof(OHAbility_StringList), NULL, 0, &oc_string};
const OC_Type oc_bytes = {OC_LIST, sizeof(OHAbility_ByteList), NULL, 0, &oc_u8};
const OC_Type oc_i32s = {OC_LIST, sizeof(OHAbility_Int32List), NULL, 0, &oc_i32};
const OC_Type oc_i64s = {OC_LIST, sizeof(OHAbility_Int64List), NULL, 0, &oc_i64};
/* Access array storage via memcpy: generated typed pointers must not violate C aliasing. */
typedef struct {
    const void *data;
    size_t length;
} OC_List;
typedef struct {
    size_t allocated;
    unsigned depth;
} OC_Budget;
static void *allocate(OC_Budget *budget, size_t count, size_t size) {
    if (size && count > (OC_LIMIT - budget->allocated) / size)
        return NULL;
    size_t bytes = count * size;
    if (bytes == 0)
        return NULL;
    void *out = calloc(1, bytes);
    if (out)
        budget->allocated += bytes;
    return out;
}
static char *copy_string(OC_Budget *budget, const char *value) {
    if (!value)
        return NULL;
    size_t length = strnlen(value, OC_LIMIT);
    if (length == OC_LIMIT)
        return NULL;
    char *out = allocate(budget, length + 1, 1);
    if (out)
        memcpy(out, value, length + 1);
    return out;
}
static int clone_value(const OC_Type *type, const void *src, void *out, OC_Budget *budget) {
    if (!src || ++budget->depth > OC_DEPTH)
        return OH_ABILITY_ERROR_INVALID_ARG;
    int status = OH_ABILITY_ERROR_OK;
    if (type->kind == OC_STRING) {
        const char *text;
        memcpy(&text, src, sizeof(text));
        char *copy = copy_string(budget, text);
        if (!copy)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else
            memcpy(out, &copy, sizeof(copy));
    } else if (type->kind == OC_OBJECT) {
        for (size_t i = 0; i < type->count && status == 0; ++i) {
            const OC_Field *f = &type->fields[i];
            if (f->present != OC_REQUIRED) {
                bool present;
                memcpy(&present, (const char *)src + f->present, sizeof(present));
                memcpy((char *)out + f->present, &present, sizeof(present));
                if (!present)
                    continue;
            }
            status = clone_value(f->type, (const char *)src + f->offset, (char *)out + f->offset,
                                 budget);
        }
    } else if (type->kind == OC_LIST) {
        OC_List input, list = {0};
        memcpy(&input, src, sizeof(input));
        if (input.length && !input.data)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else if (input.length) {
            list.data = allocate(budget, input.length, type->item->size);
            if (!list.data)
                status = OH_ABILITY_ERROR_INVALID_ARG;
            else {
                list.length = input.length;
                memcpy(out, &list, sizeof(list));
                for (size_t i = 0; i < list.length && status == 0; ++i)
                    status =
                        clone_value(type->item, (const char *)input.data + i * type->item->size,
                                    (char *)list.data + i * type->item->size, budget);
            }
        }
    } else if (type->kind == OC_MAP) {
        const OHAbility_StringMap *input = src;
        OHAbility_StringMap *map = out;
        if (input->length && !input->data)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else if (input->length) {
            OHAbility_StringEntry *entries = allocate(budget, input->length, sizeof(*entries));
            if (!entries)
                status = OH_ABILITY_ERROR_INVALID_ARG;
            else {
                map->data = entries;
                map->length = input->length;
                for (size_t i = 0; i < input->length && status == 0; ++i) {
                    entries[i].key = copy_string(budget, input->data[i].key);
                    entries[i].value = copy_string(budget, input->data[i].value);
                    if (!entries[i].key || !entries[i].value)
                        status = OH_ABILITY_ERROR_INVALID_ARG;
                }
            }
        }
    } else if (type->kind == OC_LENGTH) {
        const OHAbility_Length *input = src;
        OHAbility_Length *length = out;
        length->kind = input->kind;
        length->number = input->number;
        if (input->kind == OH_ABILITY_LENGTH_STRING) {
            length->text = copy_string(budget, input->text);
            if (!length->text)
                status = OH_ABILITY_ERROR_INVALID_ARG;
        } else if (input->kind != OH_ABILITY_LENGTH_NUMBER || !isfinite(input->number))
            status = OH_ABILITY_ERROR_INVALID_ARG;
    } else {
        memcpy(out, src, type->size);
        if (type->kind == OC_F64 && !isfinite(*(const double *)src))
            status = OH_ABILITY_ERROR_INVALID_ARG;
        if (type->kind == OC_I64 && (*(const int64_t *)src < -9007199254740991LL ||
                                     *(const int64_t *)src > 9007199254740991LL))
            status = OH_ABILITY_ERROR_INVALID_ARG;
    }
    --budget->depth;
    return status;
}
void oc_clear(const OC_Type *type, void *value) {
    if (!value)
        return;
    if (type->kind == OC_STRING) {
        const char *text;
        memcpy(&text, value, sizeof(text));
        free((void *)text);
    } else if (type->kind == OC_OBJECT) {
        for (size_t i = 0; i < type->count; ++i) {
            const OC_Field *f = &type->fields[i];
            if (f->present != OC_REQUIRED) {
                bool present;
                memcpy(&present, (char *)value + f->present, sizeof(present));
                if (!present)
                    continue;
            }
            oc_clear(f->type, (char *)value + f->offset);
        }
    } else if (type->kind == OC_LIST) {
        OC_List list;
        memcpy(&list, value, sizeof(list));
        for (size_t i = 0; i < list.length; ++i)
            oc_clear(type->item, (char *)list.data + i * type->item->size);
        free((void *)list.data);
    } else if (type->kind == OC_MAP) {
        OHAbility_StringMap *map = value;
        for (size_t i = 0; i < map->length; ++i) {
            free((void *)map->data[i].key);
            free((void *)map->data[i].value);
        }
        free((void *)map->data);
    } else if (type->kind == OC_LENGTH)
        free((void *)((OHAbility_Length *)value)->text);
    memset(value, 0, type->size);
}
void *oc_clone(const OC_Type *type, const void *value) {
    OC_Budget budget = {0};
    void *out = allocate(&budget, 1, type->size);
    if (!out)
        return NULL;
    if (clone_value(type, value, out, &budget) != 0) {
        oc_destroy(type, out);
        return NULL;
    }
    return out;
}
void oc_destroy(const OC_Type *type, void *value) {
    if (value) {
        oc_clear(type, value);
        free(value);
    }
}
static bool missing(napi_env env, napi_value value) {
    napi_valuetype tag;
    return !value || napi_typeof(env, value, &tag) != napi_ok || tag == napi_undefined ||
           tag == napi_null;
}
static int string_from_js(napi_env env, napi_value value, char **out, OC_Budget *budget) {
    napi_valuetype tag;
    size_t length = 0, copied = 0;
    if (napi_typeof(env, value, &tag) != napi_ok || tag != napi_string ||
        napi_get_value_string_utf8(env, value, NULL, 0, &length) != napi_ok || length >= OC_LIMIT)
        return OH_ABILITY_ERROR_INVALID_ARG;
    char *text = allocate(budget, length + 1, 1);
    if (!text)
        return OH_ABILITY_ERROR_INVALID_ARG;
    if (napi_get_value_string_utf8(env, value, text, length + 1, &copied) != napi_ok ||
        copied != length || memchr(text, 0, length)) {
        free(text);
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    *out = text;
    return 0;
}
static int decode(napi_env env, const OC_Type *type, napi_value value, void *out,
                  OC_Budget *budget) {
    if (++budget->depth > OC_DEPTH || missing(env, value))
        return OH_ABILITY_ERROR_INVALID_ARG;
    int status = 0;
    napi_valuetype tag;
    if (napi_typeof(env, value, &tag) != napi_ok)
        return OH_ABILITY_ERROR_BRIDGE;
    if (type->kind == OC_STRING)
        status = string_from_js(env, value, out, budget);
    else if (type->kind == OC_BOOL) {
        if (tag != napi_boolean || napi_get_value_bool(env, value, out) != napi_ok)
            status = OH_ABILITY_ERROR_INVALID_ARG;
    } else if (type->kind == OC_OBJECT) {
        bool array = false;
        if (tag != napi_object || napi_is_array(env, value, &array) != napi_ok || array)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        for (size_t i = 0; i < type->count && status == 0; ++i) {
            const OC_Field *f = &type->fields[i];
            napi_value member = NULL;
            if (napi_get_named_property(env, value, f->name, &member) != napi_ok) {
                status = OH_ABILITY_ERROR_BRIDGE;
                break;
            }
            if (f->present != OC_REQUIRED) {
                bool present = !missing(env, member);
                memcpy((char *)out + f->present, &present, sizeof(present));
                if (!present)
                    continue;
            }
            status = decode(env, f->type, member, (char *)out + f->offset, budget);
        }
    } else if (type->kind == OC_LIST) {
        bool array = false;
        uint32_t count = 0;
        OC_List list = {0};
        if (napi_is_array(env, value, &array) != napi_ok || !array ||
            napi_get_array_length(env, value, &count) != napi_ok)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else if (count) {
            list.data = allocate(budget, count, type->item->size);
            if (!list.data)
                status = OH_ABILITY_ERROR_INVALID_ARG;
            else {
                list.length = count;
                memcpy(out, &list, sizeof(list));
                for (uint32_t i = 0; i < count && status == 0; ++i) {
                    napi_value item;
                    if (napi_get_element(env, value, i, &item) != napi_ok) {
                        status = OH_ABILITY_ERROR_BRIDGE;
                        break;
                    }
                    status = decode(env, type->item, item, (char *)list.data + i * type->item->size,
                                    budget);
                }
            }
        }
    } else if (type->kind == OC_MAP) {
        napi_value keys;
        uint32_t count = 0;
        OHAbility_StringMap *map = out;
        if (tag != napi_object ||
            napi_get_all_property_names(env, value, napi_key_own_only,
                                        napi_key_enumerable | napi_key_skip_symbols,
                                        napi_key_numbers_to_strings, &keys) != napi_ok ||
            napi_get_array_length(env, keys, &count) != napi_ok)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else if (count) {
            OHAbility_StringEntry *entries = allocate(budget, count, sizeof(*entries));
            if (!entries)
                status = OH_ABILITY_ERROR_INVALID_ARG;
            else {
                map->data = entries;
                map->length = count;
                for (uint32_t i = 0; i < count && status == 0; ++i) {
                    napi_value key, item;
                    if (napi_get_element(env, keys, i, &key) != napi_ok ||
                        napi_get_property(env, value, key, &item) != napi_ok) {
                        status = OH_ABILITY_ERROR_BRIDGE;
                        break;
                    }
                    status = string_from_js(env, key, (char **)&entries[i].key, budget);
                    if (status == 0)
                        status = string_from_js(env, item, (char **)&entries[i].value, budget);
                }
            }
        }
    } else if (type->kind == OC_LENGTH) {
        OHAbility_Length *length = out;
        if (tag == napi_string) {
            length->kind = OH_ABILITY_LENGTH_STRING;
            status = string_from_js(env, value, (char **)&length->text, budget);
        } else {
            length->kind = OH_ABILITY_LENGTH_NUMBER;
            status = decode(env, &oc_f64, value, &length->number, budget);
        }
    } else {
        double number = 0;
        if (tag != napi_number || napi_get_value_double(env, value, &number) != napi_ok ||
            !isfinite(number))
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else if (type->kind == OC_F64)
            *(double *)out = number;
        else if (floor(number) != number)
            status = OH_ABILITY_ERROR_INVALID_ARG;
        else
            switch (type->kind) {
            case OC_U8:
                if (number < 0 || number > UINT8_MAX)
                    status = -1;
                else
                    *(uint8_t *)out = (uint8_t)number;
                break;
            case OC_U16:
                if (number < 0 || number > UINT16_MAX)
                    status = -1;
                else
                    *(uint16_t *)out = (uint16_t)number;
                break;
            case OC_U32:
                if (number < 0 || number > UINT32_MAX)
                    status = -1;
                else
                    *(uint32_t *)out = (uint32_t)number;
                break;
            case OC_I32:
                if (number < INT32_MIN || number > INT32_MAX)
                    status = -1;
                else
                    *(int32_t *)out = (int32_t)number;
                break;
            case OC_I64:
                if (fabs(number) > 9007199254740991.0)
                    status = -1;
                else
                    *(int64_t *)out = (int64_t)number;
                break;
            default:
                status = OH_ABILITY_ERROR_INVALID_ARG;
                break;
            }
    }
    --budget->depth;
    return status;
}
int oc_decode(napi_env env, const OC_Type *type, napi_value value, void *out) {
    if (!env || !type || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, type->size);
    OC_Budget budget = {0};
    int result = decode(env, type, value, out, &budget);
    if (result)
        oc_clear(type, out);
    return result;
}
static int encode(napi_env env, const OC_Type *type, const void *src, napi_value *out,
                  unsigned depth) {
    if (!src || depth > OC_DEPTH)
        return OH_ABILITY_ERROR_INVALID_ARG;
    napi_status status = napi_ok;
    if (type->kind == OC_STRING) {
        const char *text;
        memcpy(&text, src, sizeof(text));
        if (!text)
            return -1;
        status = napi_create_string_utf8(env, text, NAPI_AUTO_LENGTH, out);
    } else if (type->kind == OC_BOOL)
        status = napi_get_boolean(env, *(const bool *)src, out);
    else if (type->kind == OC_OBJECT) {
        status = napi_create_object(env, out);
        for (size_t i = 0; i < type->count && status == napi_ok; ++i) {
            const OC_Field *f = &type->fields[i];
            if (f->present != OC_REQUIRED) {
                bool present;
                memcpy(&present, (const char *)src + f->present, sizeof(present));
                if (!present)
                    continue;
            }
            napi_value member;
            int result = encode(env, f->type, (const char *)src + f->offset, &member, depth + 1);
            if (result)
                return result;
            status = napi_set_named_property(env, *out, f->name, member);
        }
    } else if (type->kind == OC_LIST) {
        OC_List list;
        memcpy(&list, src, sizeof(list));
        if (list.length > UINT32_MAX || (list.length && !list.data))
            return -1;
        status = napi_create_array_with_length(env, list.length, out);
        for (uint32_t i = 0; i < list.length && status == napi_ok; ++i) {
            napi_value item;
            int result = encode(env, type->item, (const char *)list.data + i * type->item->size,
                                &item, depth + 1);
            if (result)
                return result;
            status = napi_set_element(env, *out, i, item);
        }
    } else if (type->kind == OC_MAP) {
        const OHAbility_StringMap *map = src;
        if (map->length && !map->data)
            return -1;
        status = napi_create_object(env, out);
        for (size_t i = 0; i < map->length && status == napi_ok; ++i) {
            if (!map->data[i].key || !map->data[i].value)
                return -1;
            napi_value item;
            status = napi_create_string_utf8(env, map->data[i].value, NAPI_AUTO_LENGTH, &item);
            if (status != napi_ok)
                break;
            /* Define a data property: a key named __proto__ must never change the prototype. */
            napi_property_descriptor property = {.utf8name = map->data[i].key,
                                                 .value = item,
                                                 .attributes = napi_writable | napi_enumerable |
                                                               napi_configurable};
            status = napi_define_properties(env, *out, 1, &property);
        }
    } else if (type->kind == OC_LENGTH) {
        const OHAbility_Length *length = src;
        if (length->kind == OH_ABILITY_LENGTH_STRING)
            return encode(env, &oc_string, &length->text, out, depth + 1);
        if (length->kind != OH_ABILITY_LENGTH_NUMBER)
            return -1;
        return encode(env, &oc_f64, &length->number, out, depth + 1);
    } else {
        double number;
        switch (type->kind) {
        case OC_U8:
            number = *(const uint8_t *)src;
            break;
        case OC_U16:
            number = *(const uint16_t *)src;
            break;
        case OC_U32:
            number = *(const uint32_t *)src;
            break;
        case OC_I32:
            number = *(const int32_t *)src;
            break;
        case OC_I64:
            number = (double)*(const int64_t *)src;
            if (fabs(number) > 9007199254740991.0)
                return -1;
            break;
        case OC_F64:
            number = *(const double *)src;
            if (!isfinite(number))
                return -1;
            break;
        default:
            return -1;
        }
        status = napi_create_double(env, number, out);
    }
    return status == napi_ok ? 0 : OH_ABILITY_ERROR_BRIDGE;
}
int oc_encode(napi_env env, const OC_Type *type, const void *value, napi_value *out) {
    if (!env || !type || !value || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    return encode(env, type, value, out, 0);
}
void oc_discard_exception(napi_env env) {
    bool pending = false;
    napi_value exception;
    if (env && napi_is_exception_pending(env, &pending) == napi_ok && pending)
        napi_get_and_clear_last_exception(env, &exception);
}
bool oc_named(const char *request, const char *response, const char *expected_request,
              const char *expected_response) {
    return request && response && !strcmp(request, expected_request) &&
           !strcmp(response, expected_response);
}
int oc_reply(const void *response, void *context) {
    OC_Reply *reply = context;
    if (!reply || reply->replied || !response)
        return OH_ABILITY_ERROR_INVALID_ARG;
    reply->replied = true;
    void *copy = oc_clone(reply->type, response);
    if (!copy) {
        reply->status = OH_ABILITY_ERROR_INVALID_ARG;
        return reply->status;
    }
    reply->status = oc_encode(reply->env, reply->type, copy, &reply->value);
    oc_destroy(reply->type, copy);
    return reply->status;
}
