/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "oh_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef __OHOS__
#include <ohaudio/native_audiorenderer.h>
#include <ohaudio/native_audiostreambuilder.h>
#endif

struct OHAbility_AudioStream {
    pthread_mutex_t lock;
    pthread_cond_t drained;
    int16_t *samples;
    size_t capacity, head, count;
    int32_t channels;
    bool closing, failed;
#ifdef __OHOS__
    OH_AudioRenderer *renderer;
#endif
};
#if defined(__OHOS__) || defined(OH_ABILITY_NATIVE_TESTS)
static OHAbility_AudioStream *audio_allocate(int32_t rate, int32_t channels) {
    OHAbility_AudioStream *s = calloc(1, sizeof(*s));
    if (!s)
        return NULL;
    s->capacity = (size_t)rate * (size_t)channels;
    s->channels = channels;
    s->samples = calloc(s->capacity, sizeof(*s->samples));
    if (!s->samples) {
        free(s);
        return NULL;
    }
    if (pthread_mutex_init(&s->lock, NULL)) {
        free(s->samples);
        free(s);
        return NULL;
    }
    if (pthread_cond_init(&s->drained, NULL)) {
        pthread_mutex_destroy(&s->lock);
        free(s->samples);
        free(s);
        return NULL;
    }
    return s;
}
static void audio_consume(OHAbility_AudioStream *s, void *buffer, size_t bytes) {
    memset(buffer, 0, bytes);
    /* The real-time callback never waits for a producer; contention is silence. */
    if (pthread_mutex_trylock(&s->lock))
        return;
    if (!s->closing && !s->failed) {
        size_t count = bytes / (2 * (size_t)s->channels) * (size_t)s->channels;
        if (count > s->count)
            count = s->count;
        uint8_t *out = buffer;
        for (size_t i = 0; i < count; ++i) {
            uint16_t sample = (uint16_t)s->samples[s->head];
            out[2 * i] = (uint8_t)sample;
            out[2 * i + 1] = (uint8_t)(sample >> 8);
            s->head = (s->head + 1) % s->capacity;
        }
        s->count -= count;
        if (!s->count)
            pthread_cond_signal(&s->drained);
    }
    pthread_mutex_unlock(&s->lock);
}
#endif
#ifdef __OHOS__
static int32_t audio_write(OH_AudioRenderer *renderer, void *userdata, void *buffer,
                           int32_t length) {
    (void)renderer;
    if (buffer && length > 0)
        audio_consume(userdata, buffer, (size_t)length);
    return 0;
}
static int32_t audio_error(OH_AudioRenderer *renderer, void *userdata,
                           OH_AudioStream_Result error) {
    (void)renderer;
    (void)error;
    OHAbility_AudioStream *s = userdata;
    pthread_mutex_lock(&s->lock);
    s->failed = true;
    pthread_cond_signal(&s->drained);
    pthread_mutex_unlock(&s->lock);
    return 0;
}
static int audio_open(int32_t rate, int32_t channels, OH_AudioStream_Usage usage,
                      OHAbility_AudioStream **out) {
    OHAbility_AudioStream *s = audio_allocate(rate, channels);
    if (!s)
        return OH_ABILITY_ERROR_BRIDGE;
    OH_AudioStreamBuilder *builder = NULL;
    OH_AudioRenderer_Callbacks callbacks = {.OH_AudioRenderer_OnWriteData = audio_write,
                                            .OH_AudioRenderer_OnError = audio_error};
    int rc = OH_AudioStreamBuilder_Create(&builder, AUDIOSTREAM_TYPE_RENDERER);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetSamplingRate(builder, rate);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetChannelCount(builder, channels);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetSampleFormat(builder, AUDIOSTREAM_SAMPLE_S16LE);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetEncodingType(builder, AUDIOSTREAM_ENCODING_TYPE_RAW);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetRendererInfo(builder, usage);
    if (!rc)
        rc = OH_AudioStreamBuilder_SetRendererCallback(builder, callbacks, s);
    if (!rc)
        rc = OH_AudioStreamBuilder_GenerateRenderer(builder, &s->renderer);
    if (builder)
        OH_AudioStreamBuilder_Destroy(builder);
    if (!rc)
        rc = OH_AudioRenderer_Start(s->renderer);
    if (rc) {
        OHAbility_AudioStreamClose(s);
        return OH_ABILITY_ERROR_NOT_READY;
    }
    *out = s;
    return 0;
}
#endif
int OHAbility_AudioStreamOpen(int32_t rate, int32_t channels, OHAbility_AudioStream **out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    *out = NULL;
    if (rate < 8000 || rate > 192000 || channels < 1 || channels > 2)
        return OH_ABILITY_ERROR_INVALID_ARG;
#ifdef __OHOS__
    return audio_open(rate, channels, AUDIOSTREAM_USAGE_MUSIC, out);
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}
int OHAbility_AudioStreamWrite(OHAbility_AudioStream *s, const float *samples, size_t frames) {
    if (!s || (!samples && frames) || frames > SIZE_MAX / (size_t)s->channels)
        return OH_ABILITY_ERROR_INVALID_ARG;
    size_t count = frames * (size_t)s->channels;
    pthread_mutex_lock(&s->lock);
    int rc = 0;
    if (s->closing || s->failed)
        rc = OH_ABILITY_ERROR_NOT_READY;
    else if (count > s->capacity - s->count)
        rc = OH_ABILITY_ERROR_QUEUE_FULL;
    else {
        size_t tail = (s->head + s->count) % s->capacity;
        for (size_t i = 0; i < count; ++i) {
            float value = samples[i];
            int16_t pcm = !isfinite(value) ? 0
                          : value >= 1     ? INT16_MAX
                          : value <= -1    ? INT16_MIN
                                           : (int16_t)(value * 32768.0f);
            s->samples[tail] = pcm;
            tail = (tail + 1) % s->capacity;
        }
        s->count += count;
    }
    pthread_mutex_unlock(&s->lock);
    return rc;
}
void OHAbility_AudioStreamClose(OHAbility_AudioStream *s) {
    if (!s)
        return;
    pthread_mutex_lock(&s->lock);
    s->closing = true;
    pthread_cond_broadcast(&s->drained);
    pthread_mutex_unlock(&s->lock);
#ifdef __OHOS__
    if (s->renderer) {
        OH_AudioRenderer_Stop(s->renderer);
        OH_AudioRenderer_Release(s->renderer);
    }
#endif
    pthread_cond_destroy(&s->drained);
    pthread_mutex_destroy(&s->lock);
    free(s->samples);
    free(s);
}
#ifdef __OHOS__
static pthread_mutex_t sound_lock = PTHREAD_MUTEX_INITIALIZER;
static bool sound_busy;
static void *sound_finish(void *arg) {
    OHAbility_AudioStream *s = arg;
    struct timespec deadline;
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += 2;
    pthread_mutex_lock(&s->lock);
    while (s->count && !s->failed)
        if (pthread_cond_timedwait(&s->drained, &s->lock, &deadline))
            break;
    pthread_mutex_unlock(&s->lock);
    /* Allow the last renderer buffer to reach the device before stopping. */
    struct timespec tail = {.tv_sec = 0, .tv_nsec = 200000000};
    nanosleep(&tail, NULL);
    OHAbility_AudioStreamClose(s);
    pthread_mutex_lock(&sound_lock);
    sound_busy = false;
    pthread_mutex_unlock(&sound_lock);
    return NULL;
}
#endif
int OHAbility_AudioPlaySystemSound(int32_t kind) {
    if (kind < 0 || kind > 2)
        return OH_ABILITY_ERROR_INVALID_ARG;
#ifdef __OHOS__
    pthread_mutex_lock(&sound_lock);
    if (sound_busy) {
        pthread_mutex_unlock(&sound_lock);
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    sound_busy = true;
    pthread_mutex_unlock(&sound_lock);
    OHAbility_AudioStream *s = NULL;
    int rc = audio_open(48000, 1, AUDIOSTREAM_USAGE_NOTIFICATION, &s);
    if (!rc) {
        float samples[5760];
        const float frequencies[] = {660, 440, 220};
        for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
            float envelope = i < 240 ? (float)i / 240 : (float)(5760 - i) / 5520;
            samples[i] =
                0.2f * envelope * sinf(6.28318530718f * frequencies[kind] * (float)i / 48000);
        }
        rc = OHAbility_AudioStreamWrite(s, samples, 5760);
    }
    pthread_t thread;
    if (!rc) {
        pthread_attr_t attr;
        if (pthread_attr_init(&attr))
            rc = OH_ABILITY_ERROR_BRIDGE;
        else {
            if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) ||
                pthread_create(&thread, &attr, sound_finish, s))
                rc = OH_ABILITY_ERROR_BRIDGE;
            pthread_attr_destroy(&attr);
        }
    }
    if (rc) {
        OHAbility_AudioStreamClose(s);
        pthread_mutex_lock(&sound_lock);
        sound_busy = false;
        pthread_mutex_unlock(&sound_lock);
    }
    return rc;
#else
    return OH_ABILITY_ERROR_NOT_READY;
#endif
}
#ifdef OH_ABILITY_NATIVE_TESTS
OHAbility_AudioStream *oh_audio_test_open(int32_t rate, int32_t channels) {
    return audio_allocate(rate, channels);
}
void oh_audio_test_read(OHAbility_AudioStream *s, void *buffer, size_t bytes) {
    audio_consume(s, buffer, bytes);
}
#endif
