/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef OH_ABILITY_VIDEO_INTERNAL_H
#define OH_ABILITY_VIDEO_INTERNAL_H
#include "oh_ability_video.h"
#include <native_image/native_image.h>
#include <pthread.h>
#include <stdatomic.h>
typedef struct {
    bool valid, full_range;
    int primaries, transfer, matrix, error;
} OHAbility_VideoSourceColor;
struct OHAbility_VideoNativeFrame {
    atomic_uint refs;
    pthread_mutex_t access_lock;
    OHAbility_Video *owner;
    OHNativeWindowBuffer *window_buffer;
    int width, height, transform;
    OHAbility_VideoSourceColor source_color;
};
int oh_video_native_color(OHAbility_VideoNativeFrame *frame, int *matrix, int *transfer);
#endif
