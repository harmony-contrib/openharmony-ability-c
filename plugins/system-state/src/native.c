/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_system_proxy.h"
#include <math.h>
#include <multimedia/image_framework/image/pixelmap_native.h>
#include <multimodalinput/oh_input_manager.h>
#include <network/netmanager/net_connection.h>
#include <oh_ability_error.h>
#include <stdlib.h>
#include <string.h>

int OHAbility_SystemProxy_Get(OHAbility_SystemProxy *out) {
    if (!out)
        return 401;
    memset(out, 0, sizeof(*out));
    NetConn_HttpProxy *value = calloc(1, sizeof(*value));
    if (!value)
        return -1;
    int rc = OH_NetConn_GetDefaultHttpProxy(value);
    if (rc)
        goto done;
    if (value->exclusionListSize < 0 || value->exclusionListSize > 256 ||
        !memchr(value->host, 0, sizeof(value->host))) {
        rc = -1;
        goto done;
    }
    size_t length = strlen(value->host);
    if (length >= sizeof(out->host)) {
        rc = -1;
        goto done;
    }
    memcpy(out->host, value->host, length + 1);
    out->port = value->port;
    for (int32_t i = 0; i < value->exclusionListSize; i++) {
        if (!memchr(value->exclusionList[i], 0, sizeof(value->exclusionList[i]))) {
            rc = -1;
            goto done;
        }
        length = strlen(value->exclusionList[i]);
        if (length >= sizeof(out->exclusions[i])) {
            rc = -1;
            goto done;
        }
        memcpy(out->exclusions[i], value->exclusionList[i], length + 1);
    }
    out->exclusion_count = value->exclusionListSize;
    rc = OH_NetConn_GetPacUrl(out->pac_url);
done:
    free(value);
    if (rc)
        memset(out, 0, sizeof(*out));
    return rc;
}

int OHAbility_SystemPointer_Get(OHAbility_PointerLocation *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    memset(out, 0, sizeof(*out));
    int rc = OH_Input_GetPointerLocation(&out->display_id, &out->x, &out->y);
    if (rc || !isfinite(out->x) || !isfinite(out->y)) {
        memset(out, 0, sizeof(*out));
        return OH_ABILITY_ERROR_NOT_READY;
    }
    return 0;
}
