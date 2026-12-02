/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "native_internal.h"
#include <ctype.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

typedef struct Controller {
    char *id, *tag;
    struct Controller *next;
} Controller;
typedef struct Protocol {
    char *id, *scheme;
    OHAbility_WebviewProtocol callbacks;
    ArkWeb_SchemeHandler *handler;
    struct Protocol *next;
} Protocol;
typedef struct Proxy {
    char *id;
    ArkWeb_ProxyObject object;
    bool asynchronous;
    struct Proxy *next;
} Proxy;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static Controller *controllers;
static Protocol *protocols;
static Proxy *proxies;
static OHAbility_WebviewSchemeDeclaration *schemes;
static size_t scheme_count;
static bool sealed, flushed;
static char *copy(const char *text) {
    if (!text)
        return NULL;
    size_t size = strlen(text) + 1;
    char *result = malloc(size);
    if (result)
        memcpy(result, text, size);
    return result;
}
static bool valid_scheme(const char *scheme) {
    if (!scheme || !(*scheme >= 'a' && *scheme <= 'z'))
        return false;
    for (const unsigned char *p = (const unsigned char *)scheme + 1; *p; ++p)
        if (!(*p >= 'a' && *p <= 'z') && !isdigit(*p) && *p != '+' && *p != '-' && *p != '.')
            return false;
    const char *builtin[] = {"http", "https",      "file", "ftp", "about",
                             "data", "javascript", "ws",   "wss"};
    for (size_t i = 0; i < sizeof(builtin) / sizeof(*builtin); ++i)
        if (!strcmp(scheme, builtin[i]))
            return false;
    return true;
}
int OHAbility_Webview_DeclareScheme(const char *scheme, uint32_t options) {
    if (!valid_scheme(scheme))
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&lock);
    for (size_t i = 0; i < scheme_count; ++i)
        if (!strcmp(scheme, schemes[i].scheme)) {
            int status = schemes[i].options == options ? 0 : OH_ABILITY_ERROR_DUPLICATE;
            pthread_mutex_unlock(&lock);
            return status;
        }
    if (sealed) {
        pthread_mutex_unlock(&lock);
        return OH_ABILITY_ERROR_NOT_READY;
    }
    char *name = copy(scheme);
    OHAbility_WebviewSchemeDeclaration *next =
        name ? realloc(schemes, (scheme_count + 1) * sizeof(*next)) : NULL;
    if (!next) {
        free(name);
        pthread_mutex_unlock(&lock);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    schemes = next;
    schemes[scheme_count++] =
        (OHAbility_WebviewSchemeDeclaration){.scheme = name, .options = options};
    pthread_mutex_unlock(&lock);
    return 0;
}
char *OHAbility_Webview_CopyNativeTag(const char *id) {
    if (!id)
        return NULL;
    pthread_mutex_lock(&lock);
    char *tag = NULL;
    for (Controller *c = controllers; c; c = c->next)
        if (!strcmp(c->id, id)) {
            tag = copy(c->tag);
            break;
        }
    pthread_mutex_unlock(&lock);
    return tag;
}
bool oc_webview_is_current(const char *id, const char *tag) {
    bool current = false;
    pthread_mutex_lock(&lock);
    for (Controller *c = controllers; c; c = c->next)
        if (!strcmp(c->id, id) && !strcmp(c->tag, tag)) {
            current = true;
            break;
        }
    pthread_mutex_unlock(&lock);
    return current;
}
static void start(const ArkWeb_SchemeHandler *handler, ArkWeb_ResourceRequest *request,
                  const ArkWeb_ResourceHandler *resource, bool *intercept) {
    Protocol *p = OH_ArkWebSchemeHandler_GetUserData(handler);
    *intercept = false;
    if (p)
        p->callbacks.on_start(p->id, request, resource, intercept, p->callbacks.userdata);
}
static void stop(const ArkWeb_SchemeHandler *handler, const ArkWeb_ResourceRequest *request) {
    Protocol *p = OH_ArkWebSchemeHandler_GetUserData(handler);
    if (p && p->callbacks.on_stop)
        p->callbacks.on_stop(p->id, request, p->callbacks.userdata);
    OH_ArkWebResourceRequest_Destroy((ArkWeb_ResourceRequest *)request);
}
static int install_protocol(Protocol *p, const char *tag) {
    if (!p->handler) {
        OH_ArkWeb_CreateSchemeHandler(&p->handler);
        if (!p->handler)
            return OH_ABILITY_ERROR_BRIDGE;
        OH_ArkWebSchemeHandler_SetUserData(p->handler, p);
        OH_ArkWebSchemeHandler_SetOnRequestStart(p->handler, start);
        OH_ArkWebSchemeHandler_SetOnRequestStop(p->handler, stop);
    }
    return OH_ArkWeb_SetSchemeHandler(p->scheme, tag, p->handler) ? 0 : OH_ABILITY_ERROR_BRIDGE;
}
static int install_proxy(Proxy *p, const char *tag, bool refresh) {
    const ArkWeb_ControllerAPI *api =
        (const ArkWeb_ControllerAPI *)OH_ArkWeb_GetNativeAPI(ARKWEB_NATIVE_CONTROLLER);
    if (p->asynchronous) {
        if (ARKWEB_MEMBER_MISSING(api, registerAsyncJavaScriptProxy))
            return OH_ABILITY_ERROR_NOT_READY;
        api->registerAsyncJavaScriptProxy(tag, &p->object);
    } else {
        if (ARKWEB_MEMBER_MISSING(api, registerJavaScriptProxy))
            return OH_ABILITY_ERROR_NOT_READY;
        api->registerJavaScriptProxy(tag, &p->object);
    }
    if (refresh && !ARKWEB_MEMBER_MISSING(api, refresh))
        api->refresh(tag);
    return 0;
}
int OHAbility_Webview_BindProtocol(const char *id, const char *scheme,
                                   const OHAbility_WebviewProtocol *callbacks) {
    if (!id || !*id || !scheme || !callbacks || !callbacks->on_start)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Protocol *p = calloc(1, sizeof(*p));
    if (!p)
        return OH_ABILITY_ERROR_BRIDGE;
    p->id = copy(id);
    p->scheme = copy(scheme);
    p->callbacks = *callbacks;
    if (!p->id || !p->scheme) {
        free(p->id);
        free(p->scheme);
        free(p);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    pthread_mutex_lock(&lock);
    bool declared = false;
    for (size_t i = 0; i < scheme_count; ++i)
        if (!strcmp(scheme, schemes[i].scheme))
            declared = true;
    int status = declared ? 0 : OH_ABILITY_ERROR_NOT_READY;
    for (Protocol *old = protocols; old; old = old->next)
        if (!strcmp(id, old->id) && !strcmp(scheme, old->scheme))
            status = OH_ABILITY_ERROR_DUPLICATE;
    if (!status) {
        p->next = protocols;
        protocols = p;
    }
    pthread_mutex_unlock(&lock);
    if (status) {
        free(p->id);
        free(p->scheme);
        free(p);
        return status;
    }
    return 0;
}
int OHAbility_Webview_BindJavascriptProxy(const char *id, const ArkWeb_ProxyObject *object,
                                          bool asynchronous) {
    if (!id || !*id || !object || !object->objName || !*object->objName || !object->size ||
        object->size > 1024 || !object->methodList)
        return OH_ABILITY_ERROR_INVALID_ARG;
    Proxy *p = calloc(1, sizeof(*p));
    if (!p)
        return OH_ABILITY_ERROR_BRIDGE;
    p->id = copy(id);
    p->object.objName = copy(object->objName);
    p->object.size = object->size;
    p->asynchronous = asynchronous;
    ArkWeb_ProxyMethod *methods = calloc(object->size, sizeof(*methods));
    p->object.methodList = methods;
    int status = p->id && p->object.objName && methods ? 0 : OH_ABILITY_ERROR_BRIDGE;
    for (size_t i = 0; i < object->size && !status; ++i) {
        if (!object->methodList[i].methodName || !*object->methodList[i].methodName ||
            !object->methodList[i].callback) {
            status = OH_ABILITY_ERROR_INVALID_ARG;
            break;
        }
        methods[i] = object->methodList[i];
        methods[i].methodName = copy(methods[i].methodName);
        if (!methods[i].methodName)
            status = OH_ABILITY_ERROR_BRIDGE;
    }
    pthread_mutex_lock(&lock);
    for (Proxy *old = proxies; old; old = old->next)
        if (!strcmp(old->id, id) && !strcmp(old->object.objName, object->objName))
            status = OH_ABILITY_ERROR_DUPLICATE;
    if (!status) {
        p->next = proxies;
        proxies = p;
    }
    pthread_mutex_unlock(&lock);
    if (status) {
        if (methods)
            for (size_t i = 0; i < object->size; ++i)
                free((void *)methods[i].methodName);
        free(methods);
        free((void *)p->object.objName);
        free(p->id);
        free(p);
        return status;
    }
    return 0;
}
typedef struct {
    char *id;
    OHAbility_WebviewNativeCompletion completion;
    void *data;
} InstallTask;
static void install_services(napi_env env, int status, void *data) {
    InstallTask *task = data;
    if (status == 0 && env) {
        char *tag = OHAbility_Webview_CopyNativeTag(task->id);
        if (!tag)
            status = OH_ABILITY_ERROR_NOT_FOUND;
        else {
            pthread_mutex_lock(&lock);
            Protocol *first_protocol = protocols;
            Proxy *first_proxy = proxies;
            pthread_mutex_unlock(&lock);
            for (Protocol *p = first_protocol; p && status == 0; p = p->next)
                if (!strcmp(p->id, task->id))
                    status = install_protocol(p, tag);
            for (Proxy *p = first_proxy; p && status == 0; p = p->next)
                if (!strcmp(p->id, task->id))
                    status = install_proxy(p, tag, false);
            if (status == 0) {
                const ArkWeb_ControllerAPI *api =
                    (const ArkWeb_ControllerAPI *)OH_ArkWeb_GetNativeAPI(ARKWEB_NATIVE_CONTROLLER);
                if (!ARKWEB_MEMBER_MISSING(api, refresh))
                    api->refresh(tag);
            }
            free(tag);
        }
    }
    task->completion(status, task->data);
    free(task->id);
    free(task);
}
int OHAbility_Webview_InstallNativeServices(const char *id,
                                            OHAbility_WebviewNativeCompletion completion,
                                            void *userdata) {
    if (!id || !*id || !completion)
        return OH_ABILITY_ERROR_INVALID_ARG;
    InstallTask *task = calloc(1, sizeof(*task));
    if (!task)
        return OH_ABILITY_ERROR_BRIDGE;
    task->id = copy(id);
    task->completion = completion;
    task->data = userdata;
    if (!task->id) {
        free(task);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    int status = OHAbility_WithMainThread(install_services, task);
    if (status) {
        free(task->id);
        free(task);
    }
    return status;
}
int oc_webview_engine(const char *event, const OHAbility_WebviewEngineLifecycleEvent *request,
                      OHAbility_WebviewEngineLifecycleResponse **out) {
    pthread_mutex_lock(&lock);
    sealed = true;
    if (!strcmp(event, "engine-initialized")) {
        for (size_t i = 0; i < scheme_count; ++i) {
            bool found = false;
            for (size_t j = 0; j < request->schemes.length; ++j)
                if (!strcmp(schemes[i].scheme, request->schemes.data[j].scheme) &&
                    schemes[i].options == request->schemes.data[j].options)
                    found = true;
            if (!found) {
                pthread_mutex_unlock(&lock);
                return OH_ABILITY_ERROR_NOT_READY;
            }
        }
        flushed = true;
    }
    OHAbility_WebviewEngineLifecycleResponse response = {.accepted = true,
                                                         .schemes = {schemes, scheme_count}};
    *out = OHAbility_WebviewEngineLifecycleResponse_Clone(&response);
    bool flush = !strcmp(event, "before-engine-init") && !flushed;
    pthread_mutex_unlock(&lock);
    if (!*out)
        return OH_ABILITY_ERROR_BRIDGE;
    if (flush) {
        for (size_t i = 0; i < (*out)->schemes.length; ++i) {
            const OHAbility_WebviewSchemeDeclaration *s = &(*out)->schemes.data[i];
            if (OH_ArkWeb_RegisterCustomSchemes(s->scheme, (int32_t)s->options) != 0) {
                OHAbility_WebviewEngineLifecycleResponse_Destroy(*out);
                *out = NULL;
                return OH_ABILITY_ERROR_BRIDGE;
            }
        }
        pthread_mutex_lock(&lock);
        flushed = true;
        pthread_mutex_unlock(&lock);
    }
    return 0;
}
int oc_webview_controller(const char *event, const OHAbility_WebviewControllerEvent *request) {
    if (!request->id || !*request->id || !request->native_tag || !*request->native_tag)
        return OH_ABILITY_ERROR_INVALID_ARG;
    pthread_mutex_lock(&lock);
    Controller **slot = &controllers;
    while (*slot && strcmp((*slot)->id, request->id))
        slot = &(*slot)->next;
    if (!strcmp(event, "controller-removed")) {
        bool current = *slot && !strcmp((*slot)->tag, request->native_tag);
        if (current) {
            Controller *old = *slot;
            *slot = old->next;
            free(old->id);
            free(old->tag);
            free(old);
        }
        pthread_mutex_unlock(&lock);
        return current ? 0 : 1;
    }
    if (*slot && !strcmp((*slot)->tag, request->native_tag)) {
        pthread_mutex_unlock(&lock);
        return 0;
    }
    Controller *fresh = calloc(1, sizeof(*fresh));
    if (fresh) {
        fresh->id = copy(request->id);
        fresh->tag = copy(request->native_tag);
    }
    if (!fresh || !fresh->id || !fresh->tag) {
        if (fresh) {
            free(fresh->id);
            free(fresh->tag);
            free(fresh);
        }
        pthread_mutex_unlock(&lock);
        return OH_ABILITY_ERROR_BRIDGE;
    }
    Controller *old = *slot;
    fresh->next = old ? old->next : NULL;
    *slot = fresh;
    if (old) {
        free(old->id);
        free(old->tag);
        free(old);
    }
    Protocol *first_protocol = protocols;
    Proxy *first_proxy = proxies;
    pthread_mutex_unlock(&lock);
    for (Protocol *p = first_protocol; p; p = p->next)
        if (!strcmp(p->id, request->id)) {
            int s = install_protocol(p, request->native_tag);
            if (s)
                return s;
        }
    for (Proxy *p = first_proxy; p; p = p->next)
        if (!strcmp(p->id, request->id)) {
            int s = install_proxy(p, request->native_tag, false);
            if (s)
                return s;
        }
    return 0;
}
void oc_webview_lifecycle(const OHAbility_LifecycleEvent *event) {
    if (strcmp(event->kind, "ui-context-destroy") && strcmp(event->kind, "ability-destroy") &&
        strcmp(event->kind, "session-dispose"))
        return;
    pthread_mutex_lock(&lock);
    while (controllers) {
        Controller *next = controllers->next;
        free(controllers->id);
        free(controllers->tag);
        free(controllers);
        controllers = next;
    }
    pthread_mutex_unlock(&lock);
    /* Declarations and native callback userdata remain valid for in-flight IO.
     * ArkWeb has no cancellation/join barrier for native scheme callbacks. They are
     * intentionally module-lifetime registrations, just like the SDK callback table. */
}
int OHAbility_Webview_GetEngineVersion(int32_t *out) {
    if (!out)
        return OH_ABILITY_ERROR_INVALID_ARG;
    void *library = dlopen("libohweb.so", RTLD_LAZY | RTLD_LOCAL);
    if (!library)
        return OH_ABILITY_ERROR_NOT_READY;
    int32_t (*get_version)(void) =
        (int32_t(*)(void))dlsym(library, "OH_NativeArkWeb_GetActiveWebEngineVersion");
    if (!get_version) {
        dlclose(library);
        return OH_ABILITY_ERROR_NOT_READY;
    }
    *out = get_version();
    dlclose(library);
    return 0;
}
