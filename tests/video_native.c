/* Host NDK double: executes the real facade, including all failure cleanup.
 * Does not claim to exercise the OS media service or graphics allocator. */
#include "oh_ability_video.h"
#include <assert.h>
#include <fcntl.h>
#include <multimedia/player_framework/avplayer.h>
#include <multimedia/player_framework/native_avbuffer.h>
#include <multimedia/player_framework/native_avformat.h>
#include <native_buffer/native_buffer.h>
#include <native_image/native_image.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct OH_AVBuffer {
    uint8_t bytes[32];
};
struct OH_AVPlayer {
    AVPlayerState state;
    OH_AVDataSourceExt source;
    void *source_user;
    OH_AVPlayerOnInfoCallback info;
    OH_AVPlayerOnErrorCallback error;
    void *user;
    int fd;
};
struct NativeWindow {
    int refs;
};
struct OH_NativeImage {
    OHNativeWindow *window;
    OH_OnFrameAvailableListener listener;
    int frames;
};
struct OH_NativeBuffer {
    uint8_t bytes[8];
};
struct NativeWindowBuffer {
    BufferHandle handle;
    OH_NativeBuffer native;
};
static int calls, fail_at, live, wakes, last_source_fd = -1;
const char *OH_PLAYER_BUFFERING_TYPE = "buffering_type";
static bool fails(void) { return ++calls == fail_at; }
static void *allocate(size_t size) {
    void *p = calloc(1, size);
    assert(p);
    live++;
    return p;
}
static void destroy(void *p) {
    if (p) {
        live--;
        free(p);
    }
}
static void wake(uintptr_t id) {
    assert(id == 42);
    wakes++;
}
OH_AVPlayer *OH_AVPlayer_Create(void) {
    if (fails())
        return NULL;
    OH_AVPlayer *p = allocate(sizeof(*p));
    p->fd = -1;
    return p;
}
OH_NativeImage *OH_ConsumerSurface_Create(void) {
    return fails() ? NULL : allocate(sizeof(OH_NativeImage));
}
int32_t OH_ConsumerSurface_SetDefaultUsage(OH_NativeImage *i, uint64_t u) {
    assert(i && u);
    return fails() ? 4 : 0;
}
OHNativeWindow *OH_NativeImage_AcquireNativeWindow(OH_NativeImage *i) {
    if (fails())
        return NULL;
    i->window = allocate(sizeof(*i->window));
    i->window->refs = 2;
    return i->window;
}
int32_t OH_NativeImage_SetOnFrameAvailableListener(OH_NativeImage *i,
                                                   OH_OnFrameAvailableListener listener) {
    if (fails())
        return 4;
    i->listener = listener;
    return 0;
}
int32_t OH_NativeImage_UnsetOnFrameAvailableListener(OH_NativeImage *i) {
    memset(&i->listener, 0, sizeof(i->listener));
    return 0;
}
void OH_NativeWindow_DestroyNativeWindow(OHNativeWindow *w) {
    if (!--w->refs)
        destroy(w);
}
void OH_NativeImage_Destroy(OH_NativeImage **i) {
    if ((*i)->window)
        OH_NativeWindow_DestroyNativeWindow((*i)->window);
    destroy(*i);
    *i = NULL;
}
OH_AVErrCode OH_AVPlayer_SetOnInfoCallback(OH_AVPlayer *p, OH_AVPlayerOnInfoCallback cb, void *u) {
    if (fails())
        return AV_ERR_IO;
    p->info = cb;
    p->user = u;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetOnErrorCallback(OH_AVPlayer *p, OH_AVPlayerOnErrorCallback cb,
                                            void *u) {
    if (fails())
        return AV_ERR_IO;
    p->error = cb;
    p->user = u;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetDataSource(OH_AVPlayer *p, OH_AVDataSourceExt *s, void *u) {
    if (fails())
        return AV_ERR_IO;
    p->source = *s;
    p->source_user = u;
    p->state = AV_INITIALIZED;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetFDSource(OH_AVPlayer *p, int32_t fd, int64_t offset, int64_t size) {
    assert(offset == 0 && size > 0 && fcntl(fd, F_GETFD) >= 0);
    p->fd = fd;
    last_source_fd = fd;
    p->state = AV_INITIALIZED;
    return fails() ? AV_ERR_IO : AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetURLSource(OH_AVPlayer *p, const char *url) {
    assert(url && *url);
    p->state = AV_INITIALIZED;
    return fails() ? AV_ERR_IO : AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetVideoSurface(OH_AVPlayer *p, OHNativeWindow *w) {
    assert(p->state == AV_INITIALIZED && w);
    return fails() ? AV_ERR_IO : AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_Prepare(OH_AVPlayer *p) {
    if (fails())
        return AV_ERR_IO;
    p->state = AV_PREPARED;
    if (p->info)
        p->info(p, AV_INFO_TYPE_STATE_CHANGE, NULL, p->user);
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_ReleaseSync(OH_AVPlayer *p) {
    int before = wakes;
    if (p->source.readAt) {
        OH_AVBuffer buffer;
        assert(p->source.readAt(&buffer, 4, 0, p->source_user) == 4);
        assert(memcmp(buffer.bytes, "test", 4) == 0);
        assert(p->source.readAt(&buffer, 4, p->source.size, p->source_user) == -1);
    }
    if (p->fd >= 0)
        assert(fcntl(p->fd, F_GETFD) >= 0);
    if (p->info)
        p->info(p, AV_INFO_TYPE_STATE_CHANGE, NULL, p->user);
    assert(wakes == before);
    destroy(p);
    return AV_ERR_OK;
}
int32_t OH_AVBuffer_GetCapacity(OH_AVBuffer *p) {
    (void)p;
    return 32;
}
uint8_t *OH_AVBuffer_GetAddr(OH_AVBuffer *p) { return p->bytes; }
bool OH_AVFormat_GetIntValue(OH_AVFormat *f, const char *key, int32_t *out) {
    (void)f;
    (void)key;
    (void)out;
    return false;
}
OH_AVErrCode OH_AVPlayer_GetState(OH_AVPlayer *p, AVPlayerState *s) {
    *s = p->state;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_GetVideoWidth(OH_AVPlayer *p, int32_t *v) {
    (void)p;
    *v = 2;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_GetVideoHeight(OH_AVPlayer *p, int32_t *v) {
    (void)p;
    *v = 1;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_GetDuration(OH_AVPlayer *p, int32_t *v) {
    (void)p;
    *v = 1000;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_GetCurrentTime(OH_AVPlayer *p, int32_t *v) {
    (void)p;
    *v = 250;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_Play(OH_AVPlayer *p) {
    p->state = AV_PLAYING;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_Pause(OH_AVPlayer *p) {
    p->state = AV_PAUSED;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_Seek(OH_AVPlayer *p, int32_t ms, AVPlayerSeekMode mode) {
    (void)p;
    assert(ms == 123 && mode == AV_SEEK_CLOSEST);
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetLooping(OH_AVPlayer *p, bool loop) {
    (void)p;
    (void)loop;
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetPlaybackRate(OH_AVPlayer *p, float rate) {
    (void)p;
    assert(rate == 2);
    return AV_ERR_OK;
}
OH_AVErrCode OH_AVPlayer_SetVolume(OH_AVPlayer *p, float a, float b) {
    (void)p;
    assert(a == b && a == .5f);
    return AV_ERR_OK;
}
int32_t OH_NativeImage_AcquireNativeWindowBuffer(OH_NativeImage *i, OHNativeWindowBuffer **out,
                                                 int *fence) {
    if (i->frames++)
        return 40601000;
    *out = allocate(sizeof(**out));
    (*out)->handle.size = 8;
    const uint8_t pixels[] = {255, 0, 0, 255, 0, 0, 255, 255};
    memcpy((*out)->native.bytes, pixels, 8);
    *fence = -1;
    return 0;
}
int32_t OH_NativeImage_ReleaseNativeWindowBuffer(OH_NativeImage *i, OHNativeWindowBuffer *b,
                                                 int fence) {
    (void)i;
    assert(fence == -1);
    destroy(b);
    return 0;
}
int32_t OH_NativeWindow_NativeObjectUnreference(void *p) {
    destroy(p);
    return 0;
}
int32_t OH_NativeBuffer_FromNativeWindowBuffer(OHNativeWindowBuffer *w, OH_NativeBuffer **out) {
    *out = &w->native;
    return 0;
}
BufferHandle *OH_NativeWindow_GetBufferHandleFromNative(OHNativeWindowBuffer *b) {
    return &b->handle;
}
void OH_NativeBuffer_GetConfig(OH_NativeBuffer *b, OH_NativeBuffer_Config *out) {
    (void)b;
    *out = (OH_NativeBuffer_Config){
        .width = 2, .height = 1, .stride = 8, .format = NATIVEBUFFER_PIXEL_FMT_RGBA_8888};
}
int32_t OH_NativeBuffer_GetColorSpace(OH_NativeBuffer *b, OH_NativeBuffer_ColorSpace *out) {
    (void)b;
    *out = OH_COLORSPACE_SRGB_FULL;
    return 0;
}
int32_t OH_NativeBuffer_MapPlanes(OH_NativeBuffer *b, void **out, OH_NativeBuffer_Planes *planes) {
    *out = b->bytes;
    *planes = (OH_NativeBuffer_Planes){.planeCount = 1, .planes = {{0, 8, 4}}};
    return 0;
}
int32_t OH_NativeBuffer_Map(OH_NativeBuffer *b, void **out) {
    *out = b->bytes;
    return 0;
}
int32_t OH_NativeBuffer_Unmap(OH_NativeBuffer *b) {
    (void)b;
    return 0;
}
int32_t OH_NativeWindow_NativeWindowHandleOpt(OHNativeWindow *w, int code, ...) {
    (void)w;
    assert(code == GET_TRANSFORM);
    va_list args;
    va_start(args, code);
    *va_arg(args, int32_t *) = 0;
    va_end(args);
    return 0;
}
int main(void) {
    OHAbility_VideoSource source = {.data = (const uint8_t *)"test-data", .length = 9};
    for (fail_at = 1; fail_at <= 10; fail_at++) {
        calls = 0;
        OHAbility_Video *video = NULL;
        int rc = OHAbility_VideoOpen(&source, wake, 42, &video);
        if (rc == 0)
            OHAbility_VideoClose(video);
        else
            assert(video == NULL);
        assert(live == 0);
    }
    fail_at = 0;
    OHAbility_Video *v = NULL;
    assert(OHAbility_VideoOpen(&source, wake, 42, &v) == 0);
    OHAbility_VideoStatus state;
    assert(OHAbility_VideoGetStatus(v, &state) == 0 && state.state == 1 && state.width == 2 &&
           state.duration_ms == 1000);
    assert(OHAbility_VideoPlay(v, true) == 0 && OHAbility_VideoPlay(v, false) == 0);
    assert(OHAbility_VideoSetRate(v, 2) == 0 && OHAbility_VideoSetRate(v, 100) == -1);
    assert(OHAbility_VideoSetVolume(v, .5) == 0 && OHAbility_VideoSetVolume(v, -1) == -1);
    assert(OHAbility_VideoSeek(v, 123) == 0 && OHAbility_VideoSeek(v, -1) == -1);
    OHAbility_VideoFrame f;
    assert(OHAbility_VideoReadFrame(v, &f) == 0 && f.rgba[0] == 255 && f.rgba[6] == 255);
    free(f.rgba);
    assert(OHAbility_VideoReadFrame(v, &f) == 1 && f.rgba == NULL);
    OHAbility_VideoClose(v);
    assert(live == 0);
    // A renderer lease keeps the consumer/buffer alive after player teardown.
    assert(OHAbility_VideoOpen(&source, wake, 42, &v) == 0);
    OHAbility_VideoNativeFrame *native = NULL;
    assert(OHAbility_VideoAcquireFrame(v, &native) == 0 && native);
    OHAbility_VideoNativeFrameRetain(native);
    OHAbility_VideoClose(v);
    assert(live > 0);
    int32_t width, height;
    assert(OHAbility_VideoNativeFrameSize(native, &width, &height) == 0 && width == 2 &&
           height == 1);
    assert(OHAbility_VideoNativeFrameCopyRGBA(native, &f) == 0 && f.rgba[0] == 255);
    free(f.rgba);
    OHAbility_VideoNativeFrameRelease(native);
    assert(live > 0);
    OHAbility_VideoNativeFrameRelease(native);
    assert(live == 0);
    char path[] = "/tmp/oh-video-native-XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0 && write(fd, "test", 4) == 4);
    close(fd);
    source = (OHAbility_VideoSource){.path = path};
    assert(OHAbility_VideoOpen(&source, wake, 42, &v) == 0);
    OHAbility_VideoClose(v);
    assert(live == 0 && fcntl(last_source_fd, F_GETFD) == -1);
    unlink(path);
    assert(OHAbility_VideoOpen(&source, wake, 42, &v) == OH_ABILITY_ERROR_NOT_FOUND);
    assert(v == NULL && live == 0);
    source = (OHAbility_VideoSource){.url = "https://example.invalid/video.mp4"};
    assert(OHAbility_VideoOpen(&source, wake, 42, &v) == 0);
    OHAbility_VideoClose(v);
    assert(live == 0);
    puts("video NDK double: partial-open cleanup, source lifetime, callback suppression, controls "
         "and frame ownership passed");
}
