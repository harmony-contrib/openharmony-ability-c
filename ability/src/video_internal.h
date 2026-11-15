#ifndef OH_ABILITY_VIDEO_INTERNAL_H
#define OH_ABILITY_VIDEO_INTERNAL_H
#include "oh_ability_video.h"
#include <native_image/native_image.h>
#include <pthread.h>
#include <stdatomic.h>
struct OHAbility_VideoNativeFrame {
    atomic_uint refs;
    pthread_mutex_t access_lock;
    OHAbility_Video *owner;
    OHNativeWindowBuffer *window_buffer;
    int width, height, transform;
};
int oh_video_native_color(OHAbility_VideoNativeFrame *frame, int *matrix, int *transfer);
#endif
