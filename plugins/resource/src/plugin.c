/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_resource.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_ResourceManagerReadyResponse;
static const OC_Field fields_ResourceManagerReadyResponse[] = {
    {"accepted", offsetof(OHAbility_ResourceManagerReadyResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ResourceManagerReadyResponse = {
    OC_OBJECT, sizeof(OHAbility_ResourceManagerReadyResponse), fields_ResourceManagerReadyResponse,
    1, NULL};
OHAbility_ResourceManagerReadyResponse *
OHAbility_ResourceManagerReadyResponse_Clone(const OHAbility_ResourceManagerReadyResponse *value) {
    return oc_clone(&oc_ResourceManagerReadyResponse, value);
}
void OHAbility_ResourceManagerReadyResponse_Clear(OHAbility_ResourceManagerReadyResponse *value) {
    oc_clear(&oc_ResourceManagerReadyResponse, value);
}
void OHAbility_ResourceManagerReadyResponse_Destroy(OHAbility_ResourceManagerReadyResponse *value) {
    oc_destroy(&oc_ResourceManagerReadyResponse, value);
}
