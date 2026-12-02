/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/*
 * Event ring queue + application thread (SDL-style
 * AppInit/AppEvent/AppIterate/AppQuit).
 *
 * The application thread starts automatically when the first XComponent surface
 * is created and lives until the module environment is torn down. Events are
 * posted from any thread; string fields are deep-copied on post and freed after
 * `AppEvent` returns.
 */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#include "oh_state.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Deep-copy the string fields of an event into a destination. */
static int event_copy_strings(const OHAbility_Event *src, OHAbility_Event *dst) {
    *dst = *src;
    switch (src->kind) {
    case OH_ABILITY_EVENT_DRAG_ENTER:
    case OH_ABILITY_EVENT_DRAG_MOVE:
    case OH_ABILITY_EVENT_DRAG_LEAVE:
    case OH_ABILITY_EVENT_DRAG_DROP:
    case OH_ABILITY_EVENT_DRAG_END:
        dst->data.drag.entries = NULL;
        dst->data.drag.entry_count = 0;
        dst->data.drag.text = oh_strdup(src->data.drag.text);
        dst->data.drag.uris_newline = oh_strdup(src->data.drag.uris_newline);
        if (!dst->data.drag.text || !dst->data.drag.uris_newline) {
            oh_event_free_strings(dst);
            return OH_ABILITY_ERROR_BRIDGE;
        }
        if (src->data.drag.entry_count) {
            size_t count = src->data.drag.entry_count, total = 0;
            if (count > OH_ABILITY_DRAG_MAX_ENTRIES || !src->data.drag.entries) {
                oh_event_free_strings(dst);
                return OH_ABILITY_ERROR_INVALID_ARG;
            }
            OHAbility_DragEntry *entries = calloc(count, sizeof(*entries));
            if (!entries) {
                oh_event_free_strings(dst);
                return OH_ABILITY_ERROR_BRIDGE;
            }
            dst->data.drag.entries = entries;
            dst->data.drag.entry_count = count;
            for (size_t i = 0; i < count; ++i) {
                const OHAbility_DragEntry *entry = &src->data.drag.entries[i];
                if (!entry->type || !*entry->type || strlen(entry->type) > 255 ||
                    entry->length > 16 * 1024 * 1024 - total || (entry->length && !entry->data)) {
                    oh_event_free_strings(dst);
                    return OH_ABILITY_ERROR_INVALID_ARG;
                }
                total += entry->length;
                entries[i].type = oh_strdup(entry->type);
                entries[i].data = malloc(entry->length ? entry->length : 1);
                entries[i].length = entry->length;
                entries[i].item = entry->item;
                if (!entries[i].type || !entries[i].data) {
                    oh_event_free_strings(dst);
                    return OH_ABILITY_ERROR_BRIDGE;
                }
                if (entry->length)
                    memcpy((void *)entries[i].data, entry->data, entry->length);
            }
        }
        break;
    case OH_ABILITY_EVENT_ACCESSIBILITY_ACTION:
        dst->data.accessibility_action.argument =
            oh_strdup(src->data.accessibility_action.argument);
        if (!dst->data.accessibility_action.argument)
            return OH_ABILITY_ERROR_BRIDGE;
        break;

    case OH_ABILITY_EVENT_CREATE_WITH_WANT:
    case OH_ABILITY_EVENT_NEW_WANT:
        dst->data.want.uri = oh_strdup(src->data.want.uri);
        dst->data.want.parameters_json = oh_strdup(src->data.want.parameters_json);
        break;
    case OH_ABILITY_EVENT_RESUME:
        dst->data.resume.saved_state = oh_strdup(src->data.resume.saved_state);
        break;
    case OH_ABILITY_EVENT_CONFIG_CHANGED:
        dst->data.config_changed.configuration.language =
            oh_strdup(src->data.config_changed.configuration.language);
        dst->data.config_changed.configuration.mcc =
            oh_strdup(src->data.config_changed.configuration.mcc);
        dst->data.config_changed.configuration.mnc =
            oh_strdup(src->data.config_changed.configuration.mnc);
        break;
    case OH_ABILITY_EVENT_IME_PREEDIT:
        dst->data.ime_edit.text = oh_strdup(src->data.ime_edit.text);
        break;
    case OH_ABILITY_EVENT_IME_TEXT_INPUT:
        dst->data.ime_text_input.text_input.text =
            oh_strdup(src->data.ime_text_input.text_input.text);
        break;
    default:
        break;
    }
    int failed = (src->kind == OH_ABILITY_EVENT_IME_PREEDIT && dst->data.ime_edit.text == NULL) ||
                 ((src->kind == OH_ABILITY_EVENT_CREATE_WITH_WANT ||
                   src->kind == OH_ABILITY_EVENT_NEW_WANT) &&
                  (dst->data.want.uri == NULL || dst->data.want.parameters_json == NULL)) ||
                 (src->kind == OH_ABILITY_EVENT_RESUME && dst->data.resume.saved_state == NULL) ||
                 (src->kind == OH_ABILITY_EVENT_CONFIG_CHANGED &&
                  (dst->data.config_changed.configuration.language == NULL ||
                   dst->data.config_changed.configuration.mcc == NULL ||
                   dst->data.config_changed.configuration.mnc == NULL)) ||
                 (src->kind == OH_ABILITY_EVENT_IME_TEXT_INPUT &&
                  dst->data.ime_text_input.text_input.text == NULL);
    if (failed)
        oh_event_free_strings(dst);
    return failed ? OH_ABILITY_ERROR_BRIDGE : OH_ABILITY_ERROR_OK;
}

void oh_event_free_strings(OHAbility_Event *event) {
    switch (event->kind) {
    case OH_ABILITY_EVENT_DRAG_ENTER:
    case OH_ABILITY_EVENT_DRAG_MOVE:
    case OH_ABILITY_EVENT_DRAG_LEAVE:
    case OH_ABILITY_EVENT_DRAG_DROP:
    case OH_ABILITY_EVENT_DRAG_END:
        free((char *)event->data.drag.text);
        free((char *)event->data.drag.uris_newline);
        event->data.drag.text = event->data.drag.uris_newline = NULL;
        for (size_t i = 0; i < event->data.drag.entry_count; ++i) {
            free((void *)event->data.drag.entries[i].type);
            free((void *)event->data.drag.entries[i].data);
        }
        free((void *)event->data.drag.entries);
        event->data.drag.entries = NULL;
        event->data.drag.entry_count = 0;
        break;
    case OH_ABILITY_EVENT_ACCESSIBILITY_ACTION:
        free((char *)event->data.accessibility_action.argument);
        event->data.accessibility_action.argument = NULL;
        break;

    case OH_ABILITY_EVENT_CREATE_WITH_WANT:
    case OH_ABILITY_EVENT_NEW_WANT:
        free((char *)event->data.want.uri);
        free((char *)event->data.want.parameters_json);
        event->data.want.uri = event->data.want.parameters_json = NULL;
        break;
    case OH_ABILITY_EVENT_RESUME:
        free((char *)event->data.resume.saved_state);
        event->data.resume.saved_state = NULL;
        break;
    case OH_ABILITY_EVENT_CONFIG_CHANGED:
        free((char *)event->data.config_changed.configuration.language);
        free((char *)event->data.config_changed.configuration.mcc);
        free((char *)event->data.config_changed.configuration.mnc);
        event->data.config_changed.configuration.language = NULL;
        event->data.config_changed.configuration.mcc = NULL;
        event->data.config_changed.configuration.mnc = NULL;
        break;
    case OH_ABILITY_EVENT_IME_PREEDIT:
        free((char *)event->data.ime_edit.text);
        event->data.ime_edit.text = NULL;
        break;
    case OH_ABILITY_EVENT_IME_TEXT_INPUT:
        free((char *)event->data.ime_text_input.text_input.text);
        event->data.ime_text_input.text_input.text = NULL;
        break;
    default:
        break;
    }
}

int oh_event_post(const OHAbility_Event *event) {
    if (event == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    if (g_oh_state.queue_count >= OHABILITY_QUEUE_CAPACITY) {
        /* Preserve queued order and report backpressure to explicit posters. */
        OHABILITY_LOG(LOG_WARN, "event queue full; dropping event kind=%d", (int)event->kind);
        oh_state_unlock();
        return OH_ABILITY_ERROR_QUEUE_FULL;
    }
    OHAbility_Event *slot = &g_oh_state.queue[g_oh_state.queue_tail];
    int rc = event_copy_strings(event, slot);
    if (rc != OH_ABILITY_ERROR_OK) {
        oh_state_unlock();
        return rc;
    }
    g_oh_state.queue_tail = (g_oh_state.queue_tail + 1) % OHABILITY_QUEUE_CAPACITY;
    g_oh_state.queue_count++;
    pthread_cond_signal(&g_oh_state.event_cond);
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

int oh_event_try_pop_batch(OHAbility_Event *out, size_t capacity) {
    size_t n = 0;
    oh_state_lock();
    while (n < capacity && g_oh_state.queue_count > 0) {
        out[n] = g_oh_state.queue[g_oh_state.queue_head];
        g_oh_state.queue_head = (g_oh_state.queue_head + 1) % OHABILITY_QUEUE_CAPACITY;
        g_oh_state.queue_count--;
        n++;
    }
    oh_state_unlock();
    return (int)n;
}

int OHAbility_PostEvent(const OHAbility_Event *event) {
    if (event == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    return oh_event_post(event);
}

int OHAbility_PollEvent(OHAbility_Event *out) {
    if (out == NULL)
        return OH_ABILITY_ERROR_INVALID_ARG;
    oh_state_lock();
    if (g_oh_state.env == NULL || !pthread_equal(g_oh_state.bindings_thread, pthread_self())) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_MAIN_THREAD;
    }
    if (g_oh_state.app_callbacks_valid) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    int found = g_oh_state.queue_count != 0;
    if (found) {
        *out = g_oh_state.queue[g_oh_state.queue_head];
        g_oh_state.queue_head = (g_oh_state.queue_head + 1) % OHABILITY_QUEUE_CAPACITY;
        g_oh_state.queue_count--;
    }
    oh_state_unlock();
    return found;
}

void OHAbility_FreeEvent(OHAbility_Event *event) {
    if (event != NULL) {
        oh_event_free_strings(event);
        memset(event, 0, sizeof(*event));
    }
}

int OHAbility_RequestQuit(int result) {
    oh_app_request_quit(result);
    return OH_ABILITY_ERROR_OK;
}

void oh_app_request_quit(int result) {
    oh_state_lock();
    if (!g_oh_state.quit_requested) {
        g_oh_state.quit_requested = 1;
        g_oh_state.quit_result = result;
    }
    pthread_cond_signal(&g_oh_state.event_cond);
    oh_state_unlock();
}

static void app_loop_idle_tick(void) {
    /* Bounded idle wait (16 ms) so AppIterate is polled while no events are
     * pending. */
    struct timespec deadline;
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_nsec += 16 * 1000 * 1000;
    if (deadline.tv_nsec >= 1000 * 1000 * 1000) {
        deadline.tv_sec += 1;
        deadline.tv_nsec -= 1000 * 1000 * 1000;
    }
    pthread_cond_timedwait(&g_oh_state.event_cond, &g_oh_state.lock, &deadline);
}

static int app_step_one(OHAbility_AppCallbacks callbacks, void *appstate) {
    oh_state_lock();
    while (g_oh_state.queue_count == 0) {
        if (g_oh_state.quit_requested) {
            oh_state_unlock();
            return 0;
        }
        if (g_oh_state.event_driven) {
            pthread_cond_wait(&g_oh_state.event_cond, &g_oh_state.lock);
        } else {
            app_loop_idle_tick();
            int quit = g_oh_state.quit_requested;
            size_t pending = g_oh_state.queue_count;
            oh_state_unlock();
            if (quit)
                return 0;
            if (pending == 0) {
                if (callbacks.iterate != NULL) {
                    callbacks.iterate(appstate);
                }
                return 1;
            }
            oh_state_lock();
        }
    }
    if (g_oh_state.quit_requested) {
        oh_state_unlock();
        return 0;
    }
    OHAbility_Event ev = g_oh_state.queue[g_oh_state.queue_head];
    g_oh_state.queue_head = (g_oh_state.queue_head + 1) % OHABILITY_QUEUE_CAPACITY;
    g_oh_state.queue_count--;
    oh_state_unlock();

    if (callbacks.event != NULL) {
        callbacks.event(appstate, &ev);
    }
    oh_event_free_strings(&ev);
    return 1;
}

int OHAbility_StepAppEvent(void) {
    oh_state_lock();
    if (!g_oh_state.app_thread_started || !pthread_equal(g_oh_state.app_thread, pthread_self())) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_MAIN_THREAD;
    }
    if (g_oh_state.quit_requested) {
        oh_state_unlock();
        return 0;
    }
    OHAbility_AppCallbacks callbacks = g_oh_state.app_callbacks;
    void *appstate = g_oh_state.app_state;
    oh_state_unlock();
    return app_step_one(callbacks, appstate);
}

static void *app_thread_main(void *arg) {
    (void)arg;
    void *appstate = NULL;
    OHAbility_AppCallbacks callbacks;

    oh_state_lock();
    callbacks = g_oh_state.app_callbacks;
    oh_state_unlock();

    if (callbacks.init != NULL) {
        int rc = callbacks.init(&appstate, 0, NULL);
        if (rc != 0) {
            OHABILITY_LOG(LOG_WARN, "app init returned %d; application loop will not run", rc);
            if (callbacks.quit != NULL) {
                callbacks.quit(appstate, rc);
            }
            return NULL;
        }
    }

    oh_state_lock();
    g_oh_state.app_state = appstate;
    oh_state_unlock();

    while (app_step_one(callbacks, appstate) > 0) {
    }

    oh_state_lock();
    g_oh_state.app_state = NULL;
    int result = g_oh_state.quit_result;
    oh_state_unlock();

    if (callbacks.quit != NULL) {
        callbacks.quit(appstate, result);
    }
    return NULL;
}

void oh_app_maybe_start(void) {
    oh_state_lock();
    if (!g_oh_state.app_callbacks_valid || g_oh_state.app_thread_started) {
        oh_state_unlock();
        return;
    }
    if (pthread_create(&g_oh_state.app_thread, NULL, app_thread_main, NULL) != 0) {
        OHABILITY_LOG(LOG_ERROR, "failed to create application thread");
        oh_state_unlock();
        return;
    }
    g_oh_state.app_thread_started = 1;
    oh_state_unlock();
}

void oh_app_join(void) {
    oh_app_request_quit(0);
    oh_state_lock();
    int started = g_oh_state.app_thread_started;
    pthread_t thread = g_oh_state.app_thread;
    oh_state_unlock();
    if (started && !pthread_equal(thread, pthread_self())) {
        pthread_join(thread, NULL);
        oh_state_lock();
        g_oh_state.app_thread_started = 0;
        oh_state_unlock();
    }
}

int OHAbility_SetEventDriven(bool enabled) {
    oh_state_lock();
    if (g_oh_state.app_thread_started || g_oh_state.mounted_component != NULL) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    g_oh_state.event_driven = enabled;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_SetSurfaceTexture(bool enabled) {
    oh_state_lock();
    if (g_oh_state.app_thread_started || g_oh_state.mounted_component != NULL) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    g_oh_state.surface_texture = enabled ? 1 : 0;
    oh_state_unlock();
    return OH_ABILITY_ERROR_OK;
}

int OHAbility_StartApp(const OHAbility_AppCallbacks *callbacks) {
    if (callbacks == NULL || callbacks->init == NULL || callbacks->event == NULL) {
        return OH_ABILITY_ERROR_INVALID_ARG;
    }
    oh_state_lock();
    if (g_oh_state.app_thread_started) {
        oh_state_unlock();
        return OH_ABILITY_ERROR_DUPLICATE;
    }
    g_oh_state.app_callbacks = *callbacks;
    g_oh_state.app_callbacks_valid = 1;
    int surface_exists = g_oh_state.native_window != NULL;
    oh_state_unlock();

    if (surface_exists) {
        /* Surface already created: start immediately. */
        oh_app_maybe_start();
    }
    return OH_ABILITY_ERROR_OK;
}
