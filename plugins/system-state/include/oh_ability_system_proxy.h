/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_SYSTEM_PROXY_H
#define OH_ABILITY_SYSTEM_PROXY_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* API 15+. Owned output, no native handles or allocated strings. PAC is
 * returned explicitly so callers cannot silently bypass an unevaluated policy.
 * The SDK's OH_NetConn_GetPacUrl ABI requires a 1024-byte buffer; see
 * communication_netmanager_base/interfaces/kits/c/netconnclient/src/net_connection.cpp. */
typedef struct OHAbility_SystemProxy {
    char host[256];
    uint16_t port;
    int32_t exclusion_count;
    char exclusions[256][256];
    char pac_url[1024];
} OHAbility_SystemProxy;
typedef struct OHAbility_PointerLocation {
    int32_t display_id;
    double x, y;
} OHAbility_PointerLocation;
/* API20+, focused app and connected mouse required. Does not synthesize stale coordinates. */
int OHAbility_SystemPointer_Get(OHAbility_PointerLocation *out);
int OHAbility_SystemProxy_Get(OHAbility_SystemProxy *out);
#ifdef __cplusplus
}
#endif
#endif
