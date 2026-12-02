/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* Test-only decoder lease, used by video_shader.py with ANGLE. Texture import
 * is a 2D stand-in; the real upload implementation and GL state handling run.
 * This fixture is not evidence for an OHOS decoder allocator or external OES. */
#include "oh_ability_video.h"
#include <EGL/egl.h>
#include <assert.h>

static OHAbility_VideoGLFrameInfo frame_info;
static int live;
void test_video_frame(const OHAbility_VideoGLFrameInfo *info) {
    assert(!live);
    frame_info = *info;
}
int test_video_live(void) { return live; }
int OHAbility_VideoNativeFrameImportGL(OHAbility_VideoNativeFrame *frame,
                                       OHAbility_VideoGLFrame **out) {
    assert(frame && out && !live);
    *out = NULL;
    if (eglGetCurrentContext() == EGL_NO_CONTEXT)
        return OH_ABILITY_ERROR_NOT_READY;
    live++;
    *out = (OHAbility_VideoGLFrame *)&frame_info;
    return 0;
}
int OHAbility_VideoGLFrameGetInfo(const OHAbility_VideoGLFrame *frame,
                                  OHAbility_VideoGLFrameInfo *out) {
    assert(frame == (OHAbility_VideoGLFrame *)&frame_info && live == 1);
    *out = frame_info;
    return 0;
}
int OHAbility_VideoGLFrameRelease(OHAbility_VideoGLFrame *frame) {
    assert(frame == (OHAbility_VideoGLFrame *)&frame_info && live == 1);
    live--;
    return 0;
}
