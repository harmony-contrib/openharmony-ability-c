/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#define _POSIX_C_SOURCE 200809L
/* Standalone developer-shell probe. This does not substitute for HAP/UI tests. */
#include "oh_ability_video.h"
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static unsigned signals;
static void wake(uintptr_t user) {
    (void)user;
    pthread_mutex_lock(&mutex);
    signals++;
    pthread_cond_signal(&changed);
    pthread_mutex_unlock(&mutex);
}
static int color(OHAbility_Video *video, int blue) {
    time_t end = time(NULL) + 12;
    while (time(NULL) < end) {
        pthread_mutex_lock(&mutex);
        unsigned seen = signals;
        pthread_mutex_unlock(&mutex);
        OHAbility_VideoStatus status = {0};
        int rc = OHAbility_VideoGetStatus(video, &status);
        if (rc || status.error || status.state == 4) {
            printf("status rc=%d state=%d error=%d\n", rc, status.state, status.error);
            return 1;
        }
        OHAbility_VideoFrame frame = {0};
        rc = OHAbility_VideoReadFrame(video, &frame);
        if (!rc) {
            int match = 0;
            if (frame.width == 64 && frame.height == 48 && frame.length == 64 * 48 * 4) {
                const uint8_t *pixel = frame.rgba + (24 * 64 + 32) * 4;
                printf("frame %dx%d rgba=%u,%u,%u,%u\n", frame.width, frame.height, pixel[0],
                       pixel[1], pixel[2], pixel[3]);
                match = pixel[3] == 255 &&
                        (blue ? pixel[2] > 220 && pixel[0] < 30 : pixel[0] > 220 && pixel[2] < 30);
            }
            free(frame.rgba);
            if (match)
                return 0;
        } else if (rc != 1) {
            printf("read-frame rc=%d\n", rc);
            return 1;
        }
        struct timespec deadline;
        clock_gettime(CLOCK_REALTIME, &deadline);
        deadline.tv_sec++;
        pthread_mutex_lock(&mutex);
        if (signals == seen)
            pthread_cond_timedwait(&changed, &mutex, &deadline);
        pthread_mutex_unlock(&mutex);
    }
    puts("color timeout");
    return 1;
}
static int run(const char *path, int memory) {
    OHAbility_VideoSource source = {.path = path};
    uint8_t *bytes = NULL;
    if (memory) {
        FILE *file = fopen(path, "rb");
        if (!file)
            return 1;
        fseek(file, 0, SEEK_END);
        long size = ftell(file);
        rewind(file);
        if (size <= 0 || size > 512 * 1024 * 1024) {
            fclose(file);
            return 1;
        }
        bytes = malloc((size_t)size);
        if (!bytes) {
            fclose(file);
            return 1;
        }
        if (fread(bytes, 1, (size_t)size, file) != (size_t)size) {
            free(bytes);
            fclose(file);
            return 1;
        }
        fclose(file);
        source = (OHAbility_VideoSource){.data = bytes, .length = (size_t)size};
    }
    OHAbility_Video *video = NULL;
    int rc = OHAbility_VideoOpen(&source, wake, 0, &video);
    free(bytes);
    printf("open %s rc=%d\n", memory ? "memory" : "file", rc);
    if (rc)
        return 1;
    rc = OHAbility_VideoSetVolume(video, 0);
    if (!rc)
        rc = OHAbility_VideoPlay(video, true);
    if (!rc)
        rc = color(video, 0);
    if (!rc)
        rc = OHAbility_VideoPlay(video, false);
    if (!rc)
        rc = OHAbility_VideoSeek(video, 1500);
    if (!rc)
        rc = color(video, 1);
    OHAbility_VideoStatus status = {0};
    if (!rc)
        rc = OHAbility_VideoGetStatus(video, &status);
    if (!rc && status.duration_ms < 1900)
        rc = 1;
    if (!rc)
        rc = OHAbility_VideoSetLoop(video, true);
    if (!rc)
        rc = OHAbility_VideoSetRate(video, 2);
    if (!rc)
        rc = OHAbility_VideoSeek(video, 0);
    if (!rc)
        rc = OHAbility_VideoPlay(video, true);
    if (!rc)
        rc = color(video, 0);
    OHAbility_VideoClose(video);
    printf("result %s rc=%d duration=%d\n", memory ? "memory" : "file", rc, status.duration_ms);
    return rc != 0;
}
int main(int argc, char **argv) {
    setbuf(stdout, NULL);
    if (argc != 2)
        return 2;
    int file = run(argv[1], 0), memory = run(argv[1], 1);
    return file || memory;
}
