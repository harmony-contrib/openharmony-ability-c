/* SPDX-License-Identifier: MIT OR Apache-2.0 */
/* SDL owns only CPU pixels/events. NativeAbility owns the Ability and XComponent. */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <hilog/log.h>
#include <multimodalinput/oh_key_code.h>
#include <pthread.h>
#include <stdlib.h>

#include "native_presenter.h"

#define LOG(level, ...) OH_LOG_Print(LOG_APP, level, 0xD002703, "SDL3Example", __VA_ARGS__)

typedef struct App {
    Scene scene;
    NativePresenter presenter;
    Uint64 last_frame;
    unsigned frames;
    unsigned failures;
    bool active;
    bool space_down;
} App;

/* No SDL/N-API objects cross threads; the UI reads this copied native snapshot. */
static pthread_mutex_t stats_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    unsigned frames, interactions, failures;
    int width, height;
    bool running, paused;
} stats;

static void publish(const App *app, bool running) {
    pthread_mutex_lock(&stats_lock);
    stats.frames = app->frames;
    stats.interactions = app->scene.interactions;
    stats.failures = app->failures;
    stats.width = app->presenter.width;
    stats.height = app->presenter.height;
    stats.running = running;
    stats.paused = app->scene.paused;
    pthread_mutex_unlock(&stats_lock);
}

static int app_init(void **state, int argc, char **argv) {
    (void)argc;
    (void)argv;
    App *app = calloc(1, sizeof(*app));
    *state = app;
    if (!app)
        return -1;
    SDL_SetMainReady();
    if (!SDL_Init(SDL_INIT_EVENTS)) {
        LOG(LOG_ERROR, "SDL init: %{public}s", SDL_GetError());
        return -1;
    }
    app->active = true;
    publish(app, true);
    LOG(LOG_INFO, "SDL %{public}d initialized on application thread", SDL_GetVersion());
    return 0;
}

static void app_iterate(void *state) {
    App *app = state;
    SDL_Event event;
    while (SDL_PollEvent(&event))
        scene_event(&app->scene, &event);
    const Uint64 now = SDL_GetTicks();
    if (!app->active || now - app->last_frame < 33)
        return;
    const float elapsed = app->last_frame ? (float)(now - app->last_frame) / 1000.0f : 0;
    app->last_frame = now;
    const int ready = presenter_prepare(&app->presenter, &app->scene);
    int presented = ready;
    if (ready > 0)
        presented = scene_draw(&app->scene, elapsed)
                        ? presenter_flush(&app->presenter, app->scene.surface)
                        : -1;
    if (presented < 0) {
        app->failures++;
        if (app->failures == 1 || app->failures % 120 == 0)
            LOG(LOG_WARN, "presentation failures=%{public}u, SDL=%{public}s", app->failures,
                SDL_GetError());
    } else if (presented > 0) {
        app->frames++;
        if (app->frames == 1 || app->frames % 120 == 0)
            LOG(LOG_INFO,
                "frame=%{public}u size=%{public}dx%{public}d input=%{public}u paused=%{public}d",
                app->frames, app->presenter.width, app->presenter.height, app->scene.interactions,
                app->scene.paused);
    }
    publish(app, true);
}

static void push_input(App *app, const OHAbility_Event *event) {
    if (!app->scene.surface)
        return;
    SDL_Event input = {0};
    switch (event->kind) {
    case OH_ABILITY_EVENT_INPUT_TOUCH: {
        const OHAbility_TouchEvent *touch = &event->data.input_touch.touch;
        for (uint32_t i = 0; i < touch->num_points && i < OH_ABILITY_MAX_TOUCH_POINTS; i++) {
            const OHAbility_TouchPoint *p = &touch->points[i];
            switch (p->type) {
            case OH_ABILITY_TOUCH_DOWN:
                input.type = SDL_EVENT_FINGER_DOWN;
                break;
            case OH_ABILITY_TOUCH_UP:
                input.type = SDL_EVENT_FINGER_UP;
                break;
            case OH_ABILITY_TOUCH_MOVE:
                input.type = SDL_EVENT_FINGER_MOTION;
                break;
            case OH_ABILITY_TOUCH_CANCEL:
                input.type = SDL_EVENT_FINGER_CANCELED;
                break;
            default:
                continue;
            }
            input.tfinger.touchID = (SDL_TouchID)touch->device_id;
            input.tfinger.fingerID = (SDL_FingerID)p->id;
            input.tfinger.x = p->x / app->scene.surface->w;
            input.tfinger.y = p->y / app->scene.surface->h;
            input.tfinger.pressure = p->force;
            SDL_PushEvent(&input);
        }
        break;
    }
    case OH_ABILITY_EVENT_INPUT_MOUSE: {
        const OHAbility_MouseEvent *m = &event->data.input_mouse.mouse;
        if (m->action == OH_ABILITY_MOUSE_MOVE) {
            input.type = SDL_EVENT_MOUSE_MOTION;
            input.motion.x = m->x;
            input.motion.y = m->y;
        } else if ((m->action == OH_ABILITY_MOUSE_PRESS || m->action == OH_ABILITY_MOUSE_RELEASE) &&
                   m->button == OH_ABILITY_MOUSE_LEFT_BUTTON) {
            input.type = m->action == OH_ABILITY_MOUSE_PRESS ? SDL_EVENT_MOUSE_BUTTON_DOWN
                                                             : SDL_EVENT_MOUSE_BUTTON_UP;
            input.button.button = SDL_BUTTON_LEFT;
            input.button.x = m->x;
            input.button.y = m->y;
        } else {
            return;
        }
        SDL_PushEvent(&input);
        break;
    }
    case OH_ABILITY_EVENT_INPUT_KEY:
        if (event->data.input_key.key.code != KEYCODE_SPACE)
            return;
        input.type = event->data.input_key.key.action == OH_ABILITY_KEY_ACTION_DOWN
                         ? SDL_EVENT_KEY_DOWN
                         : SDL_EVENT_KEY_UP;
        input.key.key = SDLK_SPACE;
        input.key.scancode = SDL_SCANCODE_SPACE;
        input.key.repeat = app->space_down && input.type == SDL_EVENT_KEY_DOWN;
        app->space_down = input.type == SDL_EVENT_KEY_DOWN;
        SDL_PushEvent(&input);
        break;
    default:
        break;
    }
}

static void app_event(void *state, const OHAbility_Event *event) {
    App *app = state;
    push_input(app, event);
    switch (event->kind) {
    case OH_ABILITY_EVENT_PAUSE:
        app->active = false;
        app->space_down = false;
        break;
    case OH_ABILITY_EVENT_RESUME:
        app->active = true;
        break;
    case OH_ABILITY_EVENT_SURFACE_DESTROYED:
        app->space_down = false;
        presenter_destroy(&app->presenter);
        scene_destroy(&app->scene);
        publish(app, true);
        LOG(LOG_INFO, "surface detached");
        break;
    default:
        break;
    }
    /* Native frame events can keep the queue busy, so iterate alone is insufficient. */
    app_iterate(app);
}

static void app_quit(void *state, int result) {
    App *app = state;
    if (app) {
        presenter_destroy(&app->presenter);
        scene_destroy(&app->scene);
        publish(app, false);
        free(app);
    }
    SDL_Quit();
    LOG(LOG_INFO, "SDL shutdown result=%{public}d", result);
}

static napi_value get_stats(napi_env env, napi_callback_info info) {
    (void)info;
    pthread_mutex_lock(&stats_lock);
    const double numbers[] = {stats.frames, stats.interactions, stats.failures, stats.width,
                              stats.height};
    const bool flags[] = {stats.running, stats.paused};
    pthread_mutex_unlock(&stats_lock);
    const char *names[] = {"frames", "interactions", "failures", "width", "height"};
    const char *flag_names[] = {"running", "paused"};
    napi_value object, value;
    if (napi_create_object(env, &object) != napi_ok)
        return NULL;
    for (size_t i = 0; i < sizeof(numbers) / sizeof(numbers[0]); i++) {
        if (napi_create_double(env, numbers[i], &value) != napi_ok ||
            napi_set_named_property(env, object, names[i], value) != napi_ok)
            return NULL;
    }
    for (size_t i = 0; i < sizeof(flags) / sizeof(flags[0]); i++) {
        if (napi_get_boolean(env, flags[i], &value) != napi_ok ||
            napi_set_named_property(env, object, flag_names[i], value) != napi_ok)
            return NULL;
    }
    return object;
}

static napi_value module_init(napi_env env, napi_value exports) {
    const OHAbility_AppCallbacks callbacks = {app_init, app_iterate, app_event, app_quit};
    const napi_property_descriptor descriptor = {
        .utf8name = "getSdlStats", .method = get_stats, .attributes = napi_default};
    if (OHAbility_RegisterModule(env, exports) != 0 || OHAbility_StartApp(&callbacks) != 0 ||
        napi_define_properties(env, exports, 1, &descriptor) != napi_ok) {
        napi_throw_error(env, NULL, "Cannot initialize SDL3 example module");
        return NULL;
    }
    return exports;
}

static napi_module module = {
    .nm_version = 1, .nm_register_func = module_init, .nm_modname = "sdl3_example"};

__attribute__((constructor)) static void register_module(void) { napi_module_register(&module); }
