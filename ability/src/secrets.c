/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_state.h"
#include <stdlib.h>
#include <string.h>
#ifdef __OHOS__
#include <asset/asset_api.h>
#endif

static pthread_mutex_t secret_lock = PTHREAD_MUTEX_INITIALIZER;

/* Length prefix makes pairs such as (a:b,c) and (a,b:c) distinct. */
static int secret_key(const char *service, const char *account, uint8_t key[256], size_t *len) {
    if (!service || !*service || !account || !*account)
        return OH_ABILITY_ERROR_INVALID_ARG;
    size_t a = strlen(service), b = strlen(account);
    if (a > 254 || b > 254 || a + b > 255)
        return OH_ABILITY_ERROR_INVALID_ARG;
    key[0] = (uint8_t)a;
    memcpy(key + 1, service, a);
    memcpy(key + 1 + a, account, b);
    *len = a + b + 1;
    return 0;
}

static void secret_erase(uint8_t *data, size_t len) {
    volatile uint8_t *p = data;
    while (len--)
        *p++ = 0;
}

#ifdef __OHOS__
static int asset_status(int status) {
    switch (status) {
    case ASSET_SUCCESS:
        return 0;
    case ASSET_NOT_FOUND:
        return OH_ABILITY_ERROR_NOT_FOUND;
    case ASSET_INVALID_ARGUMENT:
        return OH_ABILITY_ERROR_INVALID_ARG;
    case ASSET_SERVICE_UNAVAILABLE:
        return OH_ABILITY_ERROR_NOT_READY;
    default:
        return OH_ABILITY_ERROR_BRIDGE;
    }
}
static Asset_Attr bytes_attr(Asset_Tag tag, const uint8_t *data, size_t len) {
    return (Asset_Attr){.tag = tag, .value.blob = {.size = (uint32_t)len, .data = (uint8_t *)data}};
}
#else
typedef struct SecretEntry {
    struct SecretEntry *next;
    uint8_t key[256];
    size_t key_len, len;
    uint8_t *data;
} SecretEntry;
static SecretEntry *secrets;
static SecretEntry **secret_find(const uint8_t *key, size_t len) {
    SecretEntry **p = &secrets;
    while (*p && ((*p)->key_len != len || memcmp((*p)->key, key, len)))
        p = &(*p)->next;
    return p;
}
#endif

int OHAbility_SecretSet(const char *service, const char *account, const uint8_t *data, size_t len) {
    uint8_t key[256];
    size_t key_len;
    int rc = secret_key(service, account, key, &key_len);
    if (rc || !data || !len || len > 1024)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&secret_lock);
#ifdef __OHOS__
    Asset_Attr attrs[] = {
        bytes_attr(ASSET_TAG_ALIAS, key, key_len),
        bytes_attr(ASSET_TAG_SECRET, data, len),
        {.tag = ASSET_TAG_ACCESSIBILITY, .value.u32 = ASSET_ACCESSIBILITY_DEVICE_UNLOCKED},
        {.tag = ASSET_TAG_SYNC_TYPE, .value.u32 = ASSET_SYNC_TYPE_NEVER},
    };
    rc = OH_Asset_Add(attrs, sizeof(attrs) / sizeof(attrs[0]));
    if (rc == ASSET_DUPLICATED)
        rc = OH_Asset_Update(attrs, 1, attrs + 1, 1);
    rc = asset_status(rc);
#else
    SecretEntry **slot = secret_find(key, key_len);
    uint8_t *copy = malloc(len);
    SecretEntry *entry = *slot ? *slot : calloc(1, sizeof(*entry));
    if (!copy || !entry) {
        free(copy);
        if (!*slot)
            free(entry);
        rc = OH_ABILITY_ERROR_BRIDGE;
    } else {
        memcpy(copy, data, len);
        secret_erase(entry->data, entry->len);
        free(entry->data);
        entry->data = copy;
        entry->len = len;
        memcpy(entry->key, key, key_len);
        entry->key_len = key_len;
        *slot = entry;
    }
#endif
    pthread_mutex_unlock(&secret_lock);
    secret_erase(key, key_len);
    return rc;
}

int OHAbility_SecretGet(const char *service, const char *account, uint8_t **out_data,
                        size_t *out_len) {
    if (!out_data || !out_len)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out_data = NULL;
    *out_len = 0;
    uint8_t key[256];
    size_t key_len;
    int rc = secret_key(service, account, key, &key_len);
    if (rc)
        return rc;
    pthread_mutex_lock(&secret_lock);
#ifdef __OHOS__
    Asset_Attr query[] = {bytes_attr(ASSET_TAG_ALIAS, key, key_len),
                          {.tag = ASSET_TAG_RETURN_TYPE, .value.u32 = ASSET_RETURN_ALL}};
    Asset_ResultSet results = {0};
    rc = asset_status(OH_Asset_Query(query, 2, &results));
    if (!rc) {
        Asset_Attr *secret =
            results.count ? OH_Asset_ParseAttr(&results.results[0], ASSET_TAG_SECRET) : NULL;
        if (!secret || !secret->value.blob.data || !secret->value.blob.size)
            rc = OH_ABILITY_ERROR_BRIDGE;
        else {
            *out_data = malloc(secret->value.blob.size);
            if (!*out_data)
                rc = OH_ABILITY_ERROR_BRIDGE;
            else {
                *out_len = secret->value.blob.size;
                memcpy(*out_data, secret->value.blob.data, *out_len);
            }
            secret_erase(secret->value.blob.data, secret->value.blob.size);
            OH_Asset_FreeBlob(&secret->value.blob);
            secret->value.blob = (Asset_Blob){0};
        }
    }
    OH_Asset_FreeResultSet(&results);
#else
    SecretEntry *entry = *secret_find(key, key_len);
    if (!entry)
        rc = OH_ABILITY_ERROR_NOT_FOUND;
    else {
        *out_data = malloc(entry->len);
        if (!*out_data)
            rc = OH_ABILITY_ERROR_BRIDGE;
        else {
            memcpy(*out_data, entry->data, entry->len);
            *out_len = entry->len;
        }
    }
#endif
    pthread_mutex_unlock(&secret_lock);
    secret_erase(key, key_len);
    return rc;
}

int OHAbility_SecretDelete(const char *service, const char *account) {
    uint8_t key[256];
    size_t key_len;
    int rc = secret_key(service, account, key, &key_len);
    if (rc)
        return rc;
    pthread_mutex_lock(&secret_lock);
#ifdef __OHOS__
    Asset_Attr query = bytes_attr(ASSET_TAG_ALIAS, key, key_len);
    rc = asset_status(OH_Asset_Remove(&query, 1));
#else
    SecretEntry **slot = secret_find(key, key_len), *entry = *slot;
    if (!entry)
        rc = OH_ABILITY_ERROR_NOT_FOUND;
    else {
        *slot = entry->next;
        secret_erase(entry->data, entry->len);
        free(entry->data);
        secret_erase(entry->key, entry->key_len);
        free(entry);
    }
#endif
    pthread_mutex_unlock(&secret_lock);
    secret_erase(key, key_len);
    return rc;
}
