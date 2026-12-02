/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "contract_internal.h"
#include <stdlib.h>

typedef struct {
    const OC_Type *request_type;
    const OC_Type *response_type;
    void *request;
    OC_Completion completion;
    void *userdata;
    void *sync_out;
    int status;
} OC_Call;
static int build(napi_env env, napi_value *out, void *data) {
    OC_Call *call = data;
    return oc_encode(env, call->request_type, call->request, out);
}
static void complete(napi_env env, int status, napi_value value, const char *error, void *data) {
    OC_Call *call = data;
    void *out = call->sync_out;
    if (status == 0 && !out)
        out = calloc(1, call->response_type->size);
    if (status == 0 && !out) {
        status = OH_ABILITY_ERROR_BRIDGE;
        error = "Cannot allocate plugin response";
    }
    if (status == 0) {
        status = oc_decode(env, call->response_type, value, out);
        if (status != 0) {
            oc_discard_exception(env);
            error = "Invalid named plugin response";
        }
    }
    call->status = status;
    if (call->completion)
        call->completion(status, status == 0 ? out : NULL, error, call->userdata);
    if (!call->sync_out) {
        oc_destroy(call->response_type, out);
        oc_destroy(call->request_type, call->request);
        free(call);
    }
}
int oc_async(const OHAbility_BridgeMethod *method, const OC_Type *request_type,
             const OC_Type *response_type, const void *request,
             const OHAbility_CallOptions *options, OC_Completion completion, void *userdata,
             uint32_t default_timeout) {
    if (!request || !completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OC_Call *ctx = calloc(1, sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->request = oc_clone(request_type, request);
    if (!ctx->request) {
        free(ctx);
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    ctx->request_type = request_type;
    ctx->response_type = response_type;
    ctx->completion = completion;
    ctx->userdata = userdata;
    OHAbility_BridgeCall call = {.method = *method,
                                 .builder = build,
                                 .builder_data = ctx,
                                 .responder = complete,
                                 .responder_data = ctx,
                                 .timeout_ms = options ? options->timeout_ms : default_timeout};
    int status = OHAbility_CallAsync(&call);
    if (status) {
        oc_destroy(request_type, ctx->request);
        free(ctx);
    }
    return status;
}
napi_value oc_promise(napi_env env, const OHAbility_BridgeMethod *method,
                      const OC_Type *request_type, const void *request,
                      const OHAbility_CallOptions *options, uint32_t default_timeout) {
    if (!env)
        return NULL;
    void *copy = request ? oc_clone(request_type, request) : NULL;
    if (!copy) {
        napi_throw_type_error(env, NULL, "Invalid native plugin request");
        return NULL;
    }
    OC_Call ctx = {.request_type = request_type, .request = copy};
    napi_value result = OHAbility_CallAsyncPromise(env, method, build, &ctx,
                                                   options ? options->timeout_ms : default_timeout);
    oc_destroy(request_type, copy);
    return result;
}
int oc_sync(napi_env env, const OHAbility_BridgeMethod *method, const OC_Type *request_type,
            const OC_Type *response_type, const void *request, void *out) {
    if (!request || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    void *copy = oc_clone(request_type, request);
    if (!copy)
        return OH_ABILITY_ERROR_INVALID_ARG;
    napi_value value = NULL;
    int status = oc_encode(env, request_type, copy, &value);
    oc_destroy(request_type, copy);
    if (status)
        return status;
    value = OHAbility_CallSync(env, method, value);
    if (!value)
        return OH_ABILITY_ERROR_BRIDGE; /* Preserve the original JS exception. */
    return oc_decode(env, response_type, value, out);
}
int oc_worker(const OHAbility_BridgeMethod *method, const OC_Type *request_type,
              const OC_Type *response_type, const void *request, void *out,
              const OHAbility_CallOptions *options) {
    if (!request || !out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    void *copy = oc_clone(request_type, request);
    if (!copy)
        return OH_ABILITY_ERROR_INVALID_ARG;
    OC_Call ctx = {.request_type = request_type,
                   .response_type = response_type,
                   .request = copy,
                   .sync_out = out,
                   .status = OH_ABILITY_ERROR_BRIDGE};
    OHAbility_BridgeCall call = {.method = *method,
                                 .builder = build,
                                 .builder_data = &ctx,
                                 .responder = complete,
                                 .responder_data = &ctx,
                                 .timeout_ms = options ? options->timeout_ms : 0};
    int status = OHAbility_CallSyncFromWorker(&call);
    oc_destroy(request_type, copy);
    return status ? status : ctx.status;
}
