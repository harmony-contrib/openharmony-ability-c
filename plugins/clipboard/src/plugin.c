/* Generated named-contract facade. */
#include "contract_internal.h"
#include "oh_ability_clipboard.h"
#include <stdlib.h>
#include <string.h>
static const OC_Type oc_ClipboardChangedEvent;
static const OC_Type oc_ClipboardClearRequest;
static const OC_Type oc_ClipboardClearResponse;
static const OC_Type oc_ClipboardReadContentResponse;
static const OC_Type oc_ClipboardReadRecordsResponse;
static const OC_Type oc_ClipboardReadTextRequest;
static const OC_Type oc_ClipboardReadTextResponse;
static const OC_Type oc_ClipboardRecord;
static const OC_Type oc_ClipboardWriteEncodedImageRequest;
static const OC_Type oc_ClipboardWriteHtmlRequest;
static const OC_Type oc_ClipboardWriteHtmlResponse;
static const OC_Type oc_ClipboardWriteImageRequest;
static const OC_Type oc_ClipboardWriteImageResponse;
static const OC_Type oc_ClipboardWriteRecordsRequest;
static const OC_Type oc_ClipboardWriteTextRequest;
static const OC_Type oc_ClipboardWriteTextResponse;
static const OC_Type oc_ClipboardWriteUrisRequest;
static const OC_Type oc_list_VecClipboardRecord = {OC_LIST, sizeof(OHAbility_ClipboardRecordList),
                                                   NULL, 0, &oc_ClipboardRecord};
static const OC_Type oc_ClipboardChangedEvent = {OC_OBJECT, sizeof(OHAbility_ClipboardChangedEvent),
                                                 NULL, 0, NULL};
OHAbility_ClipboardChangedEvent *
OHAbility_ClipboardChangedEvent_Clone(const OHAbility_ClipboardChangedEvent *value) {
    return oc_clone(&oc_ClipboardChangedEvent, value);
}
void OHAbility_ClipboardChangedEvent_Clear(OHAbility_ClipboardChangedEvent *value) {
    oc_clear(&oc_ClipboardChangedEvent, value);
}
void OHAbility_ClipboardChangedEvent_Destroy(OHAbility_ClipboardChangedEvent *value) {
    oc_destroy(&oc_ClipboardChangedEvent, value);
}
static const OC_Type oc_ClipboardClearRequest = {OC_OBJECT, sizeof(OHAbility_ClipboardClearRequest),
                                                 NULL, 0, NULL};
OHAbility_ClipboardClearRequest *
OHAbility_ClipboardClearRequest_Clone(const OHAbility_ClipboardClearRequest *value) {
    return oc_clone(&oc_ClipboardClearRequest, value);
}
void OHAbility_ClipboardClearRequest_Clear(OHAbility_ClipboardClearRequest *value) {
    oc_clear(&oc_ClipboardClearRequest, value);
}
void OHAbility_ClipboardClearRequest_Destroy(OHAbility_ClipboardClearRequest *value) {
    oc_destroy(&oc_ClipboardClearRequest, value);
}
static const OC_Field fields_ClipboardClearResponse[] = {
    {"accepted", offsetof(OHAbility_ClipboardClearResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ClipboardClearResponse = {
    OC_OBJECT, sizeof(OHAbility_ClipboardClearResponse), fields_ClipboardClearResponse, 1, NULL};
OHAbility_ClipboardClearResponse *
OHAbility_ClipboardClearResponse_Clone(const OHAbility_ClipboardClearResponse *value) {
    return oc_clone(&oc_ClipboardClearResponse, value);
}
void OHAbility_ClipboardClearResponse_Clear(OHAbility_ClipboardClearResponse *value) {
    oc_clear(&oc_ClipboardClearResponse, value);
}
void OHAbility_ClipboardClearResponse_Destroy(OHAbility_ClipboardClearResponse *value) {
    oc_destroy(&oc_ClipboardClearResponse, value);
}
static const OC_Field fields_ClipboardReadContentResponse[] = {
    {"text", offsetof(OHAbility_ClipboardReadContentResponse, text),
     offsetof(OHAbility_ClipboardReadContentResponse, has_text), &oc_string},
    {"png", offsetof(OHAbility_ClipboardReadContentResponse, png),
     offsetof(OHAbility_ClipboardReadContentResponse, has_png), &oc_bytes},
    {"uris", offsetof(OHAbility_ClipboardReadContentResponse, uris), OC_REQUIRED, &oc_strings},
};
static const OC_Type oc_ClipboardReadContentResponse = {
    OC_OBJECT, sizeof(OHAbility_ClipboardReadContentResponse), fields_ClipboardReadContentResponse,
    3, NULL};
OHAbility_ClipboardReadContentResponse *
OHAbility_ClipboardReadContentResponse_Clone(const OHAbility_ClipboardReadContentResponse *value) {
    return oc_clone(&oc_ClipboardReadContentResponse, value);
}
void OHAbility_ClipboardReadContentResponse_Clear(OHAbility_ClipboardReadContentResponse *value) {
    oc_clear(&oc_ClipboardReadContentResponse, value);
}
void OHAbility_ClipboardReadContentResponse_Destroy(OHAbility_ClipboardReadContentResponse *value) {
    oc_destroy(&oc_ClipboardReadContentResponse, value);
}
static const OC_Field fields_ClipboardReadRecordsResponse[] = {
    {"records", offsetof(OHAbility_ClipboardReadRecordsResponse, records), OC_REQUIRED,
     &oc_list_VecClipboardRecord},
};
static const OC_Type oc_ClipboardReadRecordsResponse = {
    OC_OBJECT, sizeof(OHAbility_ClipboardReadRecordsResponse), fields_ClipboardReadRecordsResponse,
    1, NULL};
OHAbility_ClipboardReadRecordsResponse *
OHAbility_ClipboardReadRecordsResponse_Clone(const OHAbility_ClipboardReadRecordsResponse *value) {
    return oc_clone(&oc_ClipboardReadRecordsResponse, value);
}
void OHAbility_ClipboardReadRecordsResponse_Clear(OHAbility_ClipboardReadRecordsResponse *value) {
    oc_clear(&oc_ClipboardReadRecordsResponse, value);
}
void OHAbility_ClipboardReadRecordsResponse_Destroy(OHAbility_ClipboardReadRecordsResponse *value) {
    oc_destroy(&oc_ClipboardReadRecordsResponse, value);
}
static const OC_Type oc_ClipboardReadTextRequest = {
    OC_OBJECT, sizeof(OHAbility_ClipboardReadTextRequest), NULL, 0, NULL};
OHAbility_ClipboardReadTextRequest *
OHAbility_ClipboardReadTextRequest_Clone(const OHAbility_ClipboardReadTextRequest *value) {
    return oc_clone(&oc_ClipboardReadTextRequest, value);
}
void OHAbility_ClipboardReadTextRequest_Clear(OHAbility_ClipboardReadTextRequest *value) {
    oc_clear(&oc_ClipboardReadTextRequest, value);
}
void OHAbility_ClipboardReadTextRequest_Destroy(OHAbility_ClipboardReadTextRequest *value) {
    oc_destroy(&oc_ClipboardReadTextRequest, value);
}
static const OC_Field fields_ClipboardReadTextResponse[] = {
    {"text", offsetof(OHAbility_ClipboardReadTextResponse, text),
     offsetof(OHAbility_ClipboardReadTextResponse, has_text), &oc_string},
};
static const OC_Type oc_ClipboardReadTextResponse = {OC_OBJECT,
                                                     sizeof(OHAbility_ClipboardReadTextResponse),
                                                     fields_ClipboardReadTextResponse, 1, NULL};
OHAbility_ClipboardReadTextResponse *
OHAbility_ClipboardReadTextResponse_Clone(const OHAbility_ClipboardReadTextResponse *value) {
    return oc_clone(&oc_ClipboardReadTextResponse, value);
}
void OHAbility_ClipboardReadTextResponse_Clear(OHAbility_ClipboardReadTextResponse *value) {
    oc_clear(&oc_ClipboardReadTextResponse, value);
}
void OHAbility_ClipboardReadTextResponse_Destroy(OHAbility_ClipboardReadTextResponse *value) {
    oc_destroy(&oc_ClipboardReadTextResponse, value);
}
static const OC_Field fields_ClipboardRecord[] = {
    {"text", offsetof(OHAbility_ClipboardRecord, text),
     offsetof(OHAbility_ClipboardRecord, has_text), &oc_string},
    {"metadata", offsetof(OHAbility_ClipboardRecord, metadata),
     offsetof(OHAbility_ClipboardRecord, has_metadata), &oc_string},
    {"encodedImage", offsetof(OHAbility_ClipboardRecord, encoded_image),
     offsetof(OHAbility_ClipboardRecord, has_encoded_image), &oc_bytes},
    {"uri", offsetof(OHAbility_ClipboardRecord, uri), offsetof(OHAbility_ClipboardRecord, has_uri),
     &oc_string},
};
static const OC_Type oc_ClipboardRecord = {OC_OBJECT, sizeof(OHAbility_ClipboardRecord),
                                           fields_ClipboardRecord, 4, NULL};
OHAbility_ClipboardRecord *OHAbility_ClipboardRecord_Clone(const OHAbility_ClipboardRecord *value) {
    return oc_clone(&oc_ClipboardRecord, value);
}
void OHAbility_ClipboardRecord_Clear(OHAbility_ClipboardRecord *value) {
    oc_clear(&oc_ClipboardRecord, value);
}
void OHAbility_ClipboardRecord_Destroy(OHAbility_ClipboardRecord *value) {
    oc_destroy(&oc_ClipboardRecord, value);
}
static const OC_Field fields_ClipboardWriteEncodedImageRequest[] = {
    {"bytes", offsetof(OHAbility_ClipboardWriteEncodedImageRequest, bytes), OC_REQUIRED, &oc_bytes},
};
static const OC_Type oc_ClipboardWriteEncodedImageRequest = {
    OC_OBJECT, sizeof(OHAbility_ClipboardWriteEncodedImageRequest),
    fields_ClipboardWriteEncodedImageRequest, 1, NULL};
OHAbility_ClipboardWriteEncodedImageRequest *OHAbility_ClipboardWriteEncodedImageRequest_Clone(
    const OHAbility_ClipboardWriteEncodedImageRequest *value) {
    return oc_clone(&oc_ClipboardWriteEncodedImageRequest, value);
}
void OHAbility_ClipboardWriteEncodedImageRequest_Clear(
    OHAbility_ClipboardWriteEncodedImageRequest *value) {
    oc_clear(&oc_ClipboardWriteEncodedImageRequest, value);
}
void OHAbility_ClipboardWriteEncodedImageRequest_Destroy(
    OHAbility_ClipboardWriteEncodedImageRequest *value) {
    oc_destroy(&oc_ClipboardWriteEncodedImageRequest, value);
}
static const OC_Field fields_ClipboardWriteHtmlRequest[] = {
    {"html", offsetof(OHAbility_ClipboardWriteHtmlRequest, html), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ClipboardWriteHtmlRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_ClipboardWriteHtmlRequest),
                                                     fields_ClipboardWriteHtmlRequest, 1, NULL};
OHAbility_ClipboardWriteHtmlRequest *
OHAbility_ClipboardWriteHtmlRequest_Clone(const OHAbility_ClipboardWriteHtmlRequest *value) {
    return oc_clone(&oc_ClipboardWriteHtmlRequest, value);
}
void OHAbility_ClipboardWriteHtmlRequest_Clear(OHAbility_ClipboardWriteHtmlRequest *value) {
    oc_clear(&oc_ClipboardWriteHtmlRequest, value);
}
void OHAbility_ClipboardWriteHtmlRequest_Destroy(OHAbility_ClipboardWriteHtmlRequest *value) {
    oc_destroy(&oc_ClipboardWriteHtmlRequest, value);
}
static const OC_Field fields_ClipboardWriteHtmlResponse[] = {
    {"accepted", offsetof(OHAbility_ClipboardWriteHtmlResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ClipboardWriteHtmlResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_ClipboardWriteHtmlResponse),
                                                      fields_ClipboardWriteHtmlResponse, 1, NULL};
OHAbility_ClipboardWriteHtmlResponse *
OHAbility_ClipboardWriteHtmlResponse_Clone(const OHAbility_ClipboardWriteHtmlResponse *value) {
    return oc_clone(&oc_ClipboardWriteHtmlResponse, value);
}
void OHAbility_ClipboardWriteHtmlResponse_Clear(OHAbility_ClipboardWriteHtmlResponse *value) {
    oc_clear(&oc_ClipboardWriteHtmlResponse, value);
}
void OHAbility_ClipboardWriteHtmlResponse_Destroy(OHAbility_ClipboardWriteHtmlResponse *value) {
    oc_destroy(&oc_ClipboardWriteHtmlResponse, value);
}
static const OC_Field fields_ClipboardWriteImageRequest[] = {
    {"rgba", offsetof(OHAbility_ClipboardWriteImageRequest, rgba), OC_REQUIRED, &oc_bytes},
    {"width", offsetof(OHAbility_ClipboardWriteImageRequest, width), OC_REQUIRED, &oc_u32},
    {"height", offsetof(OHAbility_ClipboardWriteImageRequest, height), OC_REQUIRED, &oc_u32},
};
static const OC_Type oc_ClipboardWriteImageRequest = {OC_OBJECT,
                                                      sizeof(OHAbility_ClipboardWriteImageRequest),
                                                      fields_ClipboardWriteImageRequest, 3, NULL};
OHAbility_ClipboardWriteImageRequest *
OHAbility_ClipboardWriteImageRequest_Clone(const OHAbility_ClipboardWriteImageRequest *value) {
    return oc_clone(&oc_ClipboardWriteImageRequest, value);
}
void OHAbility_ClipboardWriteImageRequest_Clear(OHAbility_ClipboardWriteImageRequest *value) {
    oc_clear(&oc_ClipboardWriteImageRequest, value);
}
void OHAbility_ClipboardWriteImageRequest_Destroy(OHAbility_ClipboardWriteImageRequest *value) {
    oc_destroy(&oc_ClipboardWriteImageRequest, value);
}
static const OC_Field fields_ClipboardWriteImageResponse[] = {
    {"accepted", offsetof(OHAbility_ClipboardWriteImageResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ClipboardWriteImageResponse = {
    OC_OBJECT, sizeof(OHAbility_ClipboardWriteImageResponse), fields_ClipboardWriteImageResponse, 1,
    NULL};
OHAbility_ClipboardWriteImageResponse *
OHAbility_ClipboardWriteImageResponse_Clone(const OHAbility_ClipboardWriteImageResponse *value) {
    return oc_clone(&oc_ClipboardWriteImageResponse, value);
}
void OHAbility_ClipboardWriteImageResponse_Clear(OHAbility_ClipboardWriteImageResponse *value) {
    oc_clear(&oc_ClipboardWriteImageResponse, value);
}
void OHAbility_ClipboardWriteImageResponse_Destroy(OHAbility_ClipboardWriteImageResponse *value) {
    oc_destroy(&oc_ClipboardWriteImageResponse, value);
}
static const OC_Field fields_ClipboardWriteRecordsRequest[] = {
    {"records", offsetof(OHAbility_ClipboardWriteRecordsRequest, records), OC_REQUIRED,
     &oc_list_VecClipboardRecord},
};
static const OC_Type oc_ClipboardWriteRecordsRequest = {
    OC_OBJECT, sizeof(OHAbility_ClipboardWriteRecordsRequest), fields_ClipboardWriteRecordsRequest,
    1, NULL};
OHAbility_ClipboardWriteRecordsRequest *
OHAbility_ClipboardWriteRecordsRequest_Clone(const OHAbility_ClipboardWriteRecordsRequest *value) {
    return oc_clone(&oc_ClipboardWriteRecordsRequest, value);
}
void OHAbility_ClipboardWriteRecordsRequest_Clear(OHAbility_ClipboardWriteRecordsRequest *value) {
    oc_clear(&oc_ClipboardWriteRecordsRequest, value);
}
void OHAbility_ClipboardWriteRecordsRequest_Destroy(OHAbility_ClipboardWriteRecordsRequest *value) {
    oc_destroy(&oc_ClipboardWriteRecordsRequest, value);
}
static const OC_Field fields_ClipboardWriteTextRequest[] = {
    {"text", offsetof(OHAbility_ClipboardWriteTextRequest, text), OC_REQUIRED, &oc_string},
};
static const OC_Type oc_ClipboardWriteTextRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_ClipboardWriteTextRequest),
                                                     fields_ClipboardWriteTextRequest, 1, NULL};
OHAbility_ClipboardWriteTextRequest *
OHAbility_ClipboardWriteTextRequest_Clone(const OHAbility_ClipboardWriteTextRequest *value) {
    return oc_clone(&oc_ClipboardWriteTextRequest, value);
}
void OHAbility_ClipboardWriteTextRequest_Clear(OHAbility_ClipboardWriteTextRequest *value) {
    oc_clear(&oc_ClipboardWriteTextRequest, value);
}
void OHAbility_ClipboardWriteTextRequest_Destroy(OHAbility_ClipboardWriteTextRequest *value) {
    oc_destroy(&oc_ClipboardWriteTextRequest, value);
}
static const OC_Field fields_ClipboardWriteTextResponse[] = {
    {"accepted", offsetof(OHAbility_ClipboardWriteTextResponse, accepted), OC_REQUIRED, &oc_bool},
};
static const OC_Type oc_ClipboardWriteTextResponse = {OC_OBJECT,
                                                      sizeof(OHAbility_ClipboardWriteTextResponse),
                                                      fields_ClipboardWriteTextResponse, 1, NULL};
OHAbility_ClipboardWriteTextResponse *
OHAbility_ClipboardWriteTextResponse_Clone(const OHAbility_ClipboardWriteTextResponse *value) {
    return oc_clone(&oc_ClipboardWriteTextResponse, value);
}
void OHAbility_ClipboardWriteTextResponse_Clear(OHAbility_ClipboardWriteTextResponse *value) {
    oc_clear(&oc_ClipboardWriteTextResponse, value);
}
void OHAbility_ClipboardWriteTextResponse_Destroy(OHAbility_ClipboardWriteTextResponse *value) {
    oc_destroy(&oc_ClipboardWriteTextResponse, value);
}
static const OC_Field fields_ClipboardWriteUrisRequest[] = {
    {"uris", offsetof(OHAbility_ClipboardWriteUrisRequest, uris), OC_REQUIRED, &oc_strings},
};
static const OC_Type oc_ClipboardWriteUrisRequest = {OC_OBJECT,
                                                     sizeof(OHAbility_ClipboardWriteUrisRequest),
                                                     fields_ClipboardWriteUrisRequest, 1, NULL};
OHAbility_ClipboardWriteUrisRequest *
OHAbility_ClipboardWriteUrisRequest_Clone(const OHAbility_ClipboardWriteUrisRequest *value) {
    return oc_clone(&oc_ClipboardWriteUrisRequest, value);
}
void OHAbility_ClipboardWriteUrisRequest_Clear(OHAbility_ClipboardWriteUrisRequest *value) {
    oc_clear(&oc_ClipboardWriteUrisRequest, value);
}
void OHAbility_ClipboardWriteUrisRequest_Destroy(OHAbility_ClipboardWriteUrisRequest *value) {
    oc_destroy(&oc_ClipboardWriteUrisRequest, value);
}
typedef struct {
    OHAbility_ClipboardClearResponse_Completion fn;
    void *data;
} Completion_ClipboardClearResponse;
static void completed_ClipboardClearResponse(int status, const void *value, const char *error,
                                             void *data) {
    Completion_ClipboardClearResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardReadContentResponse_Completion fn;
    void *data;
} Completion_ClipboardReadContentResponse;
static void completed_ClipboardReadContentResponse(int status, const void *value, const char *error,
                                                   void *data) {
    Completion_ClipboardReadContentResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardReadRecordsResponse_Completion fn;
    void *data;
} Completion_ClipboardReadRecordsResponse;
static void completed_ClipboardReadRecordsResponse(int status, const void *value, const char *error,
                                                   void *data) {
    Completion_ClipboardReadRecordsResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardReadTextResponse_Completion fn;
    void *data;
} Completion_ClipboardReadTextResponse;
static void completed_ClipboardReadTextResponse(int status, const void *value, const char *error,
                                                void *data) {
    Completion_ClipboardReadTextResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardWriteHtmlResponse_Completion fn;
    void *data;
} Completion_ClipboardWriteHtmlResponse;
static void completed_ClipboardWriteHtmlResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_ClipboardWriteHtmlResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardWriteImageResponse_Completion fn;
    void *data;
} Completion_ClipboardWriteImageResponse;
static void completed_ClipboardWriteImageResponse(int status, const void *value, const char *error,
                                                  void *data) {
    Completion_ClipboardWriteImageResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
typedef struct {
    OHAbility_ClipboardWriteTextResponse_Completion fn;
    void *data;
} Completion_ClipboardWriteTextResponse;
static void completed_ClipboardWriteTextResponse(int status, const void *value, const char *error,
                                                 void *data) {
    Completion_ClipboardWriteTextResponse *ctx = data;
    ctx->fn(status, value, error, ctx->data);
    free(ctx);
}
static const OHAbility_BridgeMethod method_Clear = {
    "ohos.clipboard", "clear", "ohos.clipboard.ClearRequest", "ohos.clipboard.ClearResponse"};
int OHAbility_Clipboard_Clear(const OHAbility_ClipboardClearRequest *request,
                              const OHAbility_CallOptions *options,
                              OHAbility_ClipboardClearResponse_Completion completion,
                              void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardClearResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_Clear, &oc_ClipboardClearRequest, &oc_ClipboardClearResponse,
                          request, options, completed_ClipboardClearResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_ClearPromise(napi_env env,
                                            const OHAbility_ClipboardClearRequest *request,
                                            const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_Clear, &oc_ClipboardClearRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ReadContent = {"ohos.clipboard", "read-content",
                                                          "ohos.clipboard.ReadTextRequest",
                                                          "ohos.clipboard.ReadContentResponse"};
int OHAbility_Clipboard_ReadContent(const OHAbility_ClipboardReadTextRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_ClipboardReadContentResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardReadContentResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ReadContent, &oc_ClipboardReadTextRequest,
                          &oc_ClipboardReadContentResponse, request, options,
                          completed_ClipboardReadContentResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_ReadContentPromise(napi_env env,
                                                  const OHAbility_ClipboardReadTextRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ReadContent, &oc_ClipboardReadTextRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ReadRecords = {"ohos.clipboard", "read-records",
                                                          "ohos.clipboard.ReadTextRequest",
                                                          "ohos.clipboard.ReadRecordsResponse"};
int OHAbility_Clipboard_ReadRecords(const OHAbility_ClipboardReadTextRequest *request,
                                    const OHAbility_CallOptions *options,
                                    OHAbility_ClipboardReadRecordsResponse_Completion completion,
                                    void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardReadRecordsResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_ReadRecords, &oc_ClipboardReadTextRequest,
                          &oc_ClipboardReadRecordsResponse, request, options,
                          completed_ClipboardReadRecordsResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_ReadRecordsPromise(napi_env env,
                                                  const OHAbility_ClipboardReadTextRequest *request,
                                                  const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ReadRecords, &oc_ClipboardReadTextRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_ReadText = {"ohos.clipboard", "read-text",
                                                       "ohos.clipboard.ReadTextRequest",
                                                       "ohos.clipboard.ReadTextResponse"};
int OHAbility_Clipboard_ReadText(const OHAbility_ClipboardReadTextRequest *request,
                                 const OHAbility_CallOptions *options,
                                 OHAbility_ClipboardReadTextResponse_Completion completion,
                                 void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardReadTextResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_ReadText, &oc_ClipboardReadTextRequest, &oc_ClipboardReadTextResponse,
                 request, options, completed_ClipboardReadTextResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_ReadTextPromise(napi_env env,
                                               const OHAbility_ClipboardReadTextRequest *request,
                                               const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_ReadText, &oc_ClipboardReadTextRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_WriteEncodedImage = {
    "ohos.clipboard", "write-encoded-image", "ohos.clipboard.WriteEncodedImageRequest",
    "ohos.clipboard.WriteImageResponse"};
int OHAbility_Clipboard_WriteEncodedImage(
    const OHAbility_ClipboardWriteEncodedImageRequest *request,
    const OHAbility_CallOptions *options,
    OHAbility_ClipboardWriteImageResponse_Completion completion, void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteImageResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_WriteEncodedImage, &oc_ClipboardWriteEncodedImageRequest,
                          &oc_ClipboardWriteImageResponse, request, options,
                          completed_ClipboardWriteImageResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_WriteEncodedImagePromise(
    napi_env env, const OHAbility_ClipboardWriteEncodedImageRequest *request,
    const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteEncodedImage, &oc_ClipboardWriteEncodedImageRequest,
                      request, options, 0);
}
static const OHAbility_BridgeMethod method_WriteHtml = {"ohos.clipboard", "write-html",
                                                        "ohos.clipboard.WriteHtmlRequest",
                                                        "ohos.clipboard.WriteHtmlResponse"};
int OHAbility_Clipboard_WriteHtml(const OHAbility_ClipboardWriteHtmlRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_ClipboardWriteHtmlResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteHtmlResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_WriteHtml, &oc_ClipboardWriteHtmlRequest, &oc_ClipboardWriteHtmlResponse,
                 request, options, completed_ClipboardWriteHtmlResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_WriteHtmlPromise(napi_env env,
                                                const OHAbility_ClipboardWriteHtmlRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteHtml, &oc_ClipboardWriteHtmlRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_WriteImage = {"ohos.clipboard", "write-image",
                                                         "ohos.clipboard.WriteImageRequest",
                                                         "ohos.clipboard.WriteImageResponse"};
int OHAbility_Clipboard_WriteImage(const OHAbility_ClipboardWriteImageRequest *request,
                                   const OHAbility_CallOptions *options,
                                   OHAbility_ClipboardWriteImageResponse_Completion completion,
                                   void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteImageResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_WriteImage, &oc_ClipboardWriteImageRequest,
                          &oc_ClipboardWriteImageResponse, request, options,
                          completed_ClipboardWriteImageResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Clipboard_WriteImagePromise(napi_env env,
                                      const OHAbility_ClipboardWriteImageRequest *request,
                                      const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteImage, &oc_ClipboardWriteImageRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_WriteRecords = {"ohos.clipboard", "write-records",
                                                           "ohos.clipboard.WriteRecordsRequest",
                                                           "ohos.clipboard.WriteTextResponse"};
int OHAbility_Clipboard_WriteRecords(const OHAbility_ClipboardWriteRecordsRequest *request,
                                     const OHAbility_CallOptions *options,
                                     OHAbility_ClipboardWriteTextResponse_Completion completion,
                                     void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteTextResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status = oc_async(&method_WriteRecords, &oc_ClipboardWriteRecordsRequest,
                          &oc_ClipboardWriteTextResponse, request, options,
                          completed_ClipboardWriteTextResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value
OHAbility_Clipboard_WriteRecordsPromise(napi_env env,
                                        const OHAbility_ClipboardWriteRecordsRequest *request,
                                        const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteRecords, &oc_ClipboardWriteRecordsRequest, request, options,
                      0);
}
static const OHAbility_BridgeMethod method_WriteText = {"ohos.clipboard", "write-text",
                                                        "ohos.clipboard.WriteTextRequest",
                                                        "ohos.clipboard.WriteTextResponse"};
int OHAbility_Clipboard_WriteText(const OHAbility_ClipboardWriteTextRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_ClipboardWriteTextResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteTextResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_WriteText, &oc_ClipboardWriteTextRequest, &oc_ClipboardWriteTextResponse,
                 request, options, completed_ClipboardWriteTextResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_WriteTextPromise(napi_env env,
                                                const OHAbility_ClipboardWriteTextRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteText, &oc_ClipboardWriteTextRequest, request, options, 0);
}
static const OHAbility_BridgeMethod method_WriteUris = {"ohos.clipboard", "write-uris",
                                                        "ohos.clipboard.WriteUrisRequest",
                                                        "ohos.clipboard.WriteTextResponse"};
int OHAbility_Clipboard_WriteUris(const OHAbility_ClipboardWriteUrisRequest *request,
                                  const OHAbility_CallOptions *options,
                                  OHAbility_ClipboardWriteTextResponse_Completion completion,
                                  void *userdata) {
    if (!completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Completion_ClipboardWriteTextResponse *ctx = malloc(sizeof(*ctx));
    if (!ctx)
        return OH_ABILITY_ERROR_BRIDGE;
    ctx->fn = completion;
    ctx->data = userdata;
    int status =
        oc_async(&method_WriteUris, &oc_ClipboardWriteUrisRequest, &oc_ClipboardWriteTextResponse,
                 request, options, completed_ClipboardWriteTextResponse, ctx, 0);
    if (status)
        free(ctx);
    return status;
}
napi_value OHAbility_Clipboard_WriteUrisPromise(napi_env env,
                                                const OHAbility_ClipboardWriteUrisRequest *request,
                                                const OHAbility_CallOptions *options) {
    return oc_promise(env, &method_WriteUris, &oc_ClipboardWriteUrisRequest, request, options, 0);
}
static int reply_Changed(const bool *response, void *context) {
    return oc_reply(response, context);
}
static OHAbility_Clipboard_Handlers handlers;
static void *handler_data;
static int on_event(napi_env env, const char *event, const char *request_type, napi_value value,
                    const char *response_type, napi_value *out, void *data) {
    (void)data;
    if (!strcmp(event, "changed")) {
        if (!oc_named(request_type, response_type, "ohos.clipboard.ChangedEvent", "std.bool"))
            return OH_ABILITY_ERROR_INVALID_ARG;
        OHAbility_ClipboardChangedEvent request = {0};
        int status = oc_decode(env, &oc_ClipboardChangedEvent, value, &request);
        if (status)
            return status;
        OC_Reply reply = {.env = env, .type = &oc_bool, .status = OH_ABILITY_ERROR_BRIDGE};
        bool dispatch = true;
        if (dispatch && handlers.on_changed)
            handlers.on_changed(&request, reply_Changed, &reply, handler_data);
        else {
            bool response = true;
            oc_reply(&response, &reply);
        }
        oc_clear(&oc_ClipboardChangedEvent, &request);
        if (!reply.replied)
            return OH_ABILITY_ERROR_BRIDGE;
        *out = reply.value;
        return reply.status;
    }
    return OH_ABILITY_ERROR_NOT_FOUND;
}
static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {
    (void)data;
    if (handlers.on_lifecycle)
        handlers.on_lifecycle(event, handler_data);
}
int OHAbility_Clipboard_RegisterPlugin(const OHAbility_Clipboard_Handlers *callbacks,
                                       void *userdata) {
    const OHAbility_Plugin plugin = {
        .execution = OH_ABILITY_PLUGIN_ASYNC,
        .required_contexts = OH_ABILITY_CONTEXT_ABILITY,
        .on_sync_event = on_event,
        .on_lifecycle = lifecycle,
    };
    int status = OHAbility_RegisterPlugin("ohos.clipboard", &plugin, NULL);
    if (status == 0) {
        if (callbacks)
            handlers = *callbacks;
        else
            memset(&handlers, 0, sizeof(handlers));
        handler_data = userdata;
    }
    return status;
}
