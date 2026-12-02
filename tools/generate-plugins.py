#!/usr/bin/env python3
"""Render checked-in C facades from the reviewed Rust AST inventory.
Run contract-inventory first. This is maintainer tooling; consumers need only CMake/C99.
"""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

def header_name(name): return 'oh_ability_' + ('audio_plugin' if name == 'audio' else name.replace('-', '_')) + '.h'

def pascal(s): return ''.join(x[:1].upper()+x[1:] for x in re.split(r'[-_]',s))
def field_name(s): return s + '_' if s in {'type', 'class', 'namespace', 'template', 'operator', 'delete', 'new', 'default', 'switch', 'register'} else s
def optional(t): return t[7:-1] if t.startswith('Option<') else None
BASE = {'bool':('bool','oc_bool'), 'u8':('uint8_t','oc_u8'), 'u16':('uint16_t','oc_u16'),
        'u32':('uint32_t','oc_u32'), 'i32':('int32_t','oc_i32'), 'i64':('int64_t','oc_i64'),
        'f64':('double','oc_f64'), 'String':('const char *','oc_string'),
        'BTreeMap<String,String>':('OHAbility_StringMap','oc_map'),
        'Either<f64,String>':('OHAbility_Length','oc_length'),
        'Vec<String>':('OHAbility_StringList','oc_strings'), 'Vec<u8>':('OHAbility_ByteList','oc_bytes'),
        'Vec<i32>':('OHAbility_Int32List','oc_i32s'), 'Vec<i64>':('OHAbility_Int64List','oc_i64s')}
EVENTS = {
'accessibility':[('accessibility-state-changed','AccessibilityStateChangedEvent','AccessibilityEventAcknowledgement'),
('subscriptions-ready','AccessibilitySubscriptionsRequest','AccessibilitySubscriptions'),
('reduce-motion-changed','AccessibilityMotionState','AccessibilityEventAcknowledgement')],
'clipboard':[],
'global-shortcut':[('on-shortcut-triggered','ShortcutTriggeredEvent','bool')],
'menu':[('menu-click','MenuClickEvent','bool'),('menu-open','MenuOpenEvent','bool'),('menu-close','MenuCloseEvent','bool')],
'navigation':[('tab-selected','NavigationTabSelectedEvent','NavigationEventAcknowledgement'),
('window-popped','NavigationWindowPoppedEvent','NavigationEventAcknowledgement'),
('stack-popped','NavigationStackPoppedEvent','NavigationEventAcknowledgement'),
('bar-item-clicked','NavigationBarItemClickedEvent','NavigationEventAcknowledgement')],
'window':[('move-requested','WindowMoveRequested','WindowMoveResponse'),('close-requested','WindowCloseRequested','WindowCloseResponse')],
'statusbar':[('icon-click','StatusBarIconClickEvent','bool'),('menu-click','StatusBarMenuClickEvent','bool')],
'system-state':[('state-changed','SystemStateChangedEvent','bool'),('media-command','MediaCommandEvent','bool')],
'webview':[(n,'WebviewEngineLifecycleEvent','WebviewEngineLifecycleResponse') for n in ['seal-engine-schemes','before-engine-init','engine-initialized']] + [
('native-controller-attached','NativeWebviewControllerEvent','WebviewEventAcknowledgement'),
('native-controller-removed','NativeWebviewControllerEvent','WebviewEventAcknowledgement'),
('native-event','NativeWebviewEvent','WebviewEventAcknowledgement'),
('native-key-event','NativeWebviewKeyEvent','WebviewEventAcknowledgement'),
('controller-attached','WebviewControllerEvent','WebviewEventAcknowledgement'),
('controller-removed','WebviewControllerEvent','WebviewEventAcknowledgement'),
('navigation-request','WebviewNavigationRequest','WebviewNavigationResponse'),
('new-window-request','WebviewNewWindowRequest','WebviewNewWindowResponse'),
('drag-enter','WebviewDragEvent','WebviewEventAcknowledgement'),
('drag-over','WebviewDragEvent','WebviewEventAcknowledgement'),
('drag-leave','WebviewDragEvent','WebviewEventAcknowledgement'),
('drag-drop','WebviewDropEvent','WebviewEventAcknowledgement'),
('pointer-down','WebviewPointerEvent','WebviewEventAcknowledgement'),
('page-begin','WebviewPageEvent','WebviewEventAcknowledgement'),
('page-end','WebviewPageEvent','WebviewEventAcknowledgement'),
('load-error','WebviewLoadErrorEvent','WebviewEventAcknowledgement'),
('download-start','WebviewDownloadStartRequest','WebviewDownloadStartResponse'),
('download-end','WebviewDownloadEndEvent','WebviewEventAcknowledgement'),
('title-change','WebviewTitleChangeEvent','WebviewEventAcknowledgement'),
('print-state','WebviewPrintStateEvent','WebviewEventAcknowledgement'),
('https-intercept','WebviewHttpsInterceptRequest','WebviewHttpsInterceptResponse'),
('audio-state-changed','WebviewAudioStateEvent','WebviewEventAcknowledgement'),
('window-exit','WebviewControllerEvent','WebviewEventAcknowledgement'),
('render-exited','WebviewRenderExitedEvent','WebviewEventAcknowledgement'),
('permission-request','WebviewPermissionRequestEvent','WebviewEventAcknowledgement'),
('http-auth-request','WebviewHttpAuthRequestEvent','WebviewEventAcknowledgement'),
('ssl-error','WebviewSslErrorEvent','WebviewEventAcknowledgement')]
}
# Reviewed Rust BridgeCallOptions policies; interactive calls must not use 15s.
TIMEOUTS = {('account','login'):300000, ('permission','request'):60000,
            ('files','file-dialog'):300000, ('files','get-file-icon'):30000,
            ('notification','show'):120000, ('notification','show-with-options'):120000, ('notification','show-with-avatar'):120000, ('notification','show-social'):120000,
            ('window','show-prompt'):300000, ('window','show-prompt-choice'):300000,
            **{('webview',action):60000 for action in ['web-page-snapshot','capture-webview','pick-color','evaluate-async-script']}}
WEB_REQUEST = {'create-native':('WebviewNativeCreateRequest','WebviewCreateResponse'),
'configure-native':('NativeWebviewSettings','WebviewAcknowledgement'),
'update-document-options':('WebviewDocumentOptionsRequest','WebviewAcknowledgement'),
'can-go-back':('WebviewControllerRequest','WebviewBooleanResponse'),
'can-go-forward':('WebviewControllerRequest','WebviewBooleanResponse'),
'create':('WebviewCreateRequest','WebviewCreateResponse'),
'set-cookie':('WebviewSetCookieRequest','WebviewAcknowledgement'),
'print':('WebviewPrintRequest','WebviewAcknowledgement'),
'create-pdf':('WebviewPrintRequest','WebviewPrintResponse'),
'web-page-snapshot':('WebviewSnapshotRequest','WebviewSnapshotResponse'),
'capture-webview':('WebviewControllerRequest','WebviewCaptureResponse'),
'pick-color':('WebviewControllerRequest','WebviewPickColorResponse'),
'set-user-agent':('WebviewUserAgentRequest','WebviewAcknowledgement'),
'evaluate-script':('WebviewScriptRequest','WebviewScriptResponse'),
'set-viewport':('WebviewViewportRequest','WebviewAcknowledgement')}
NAV_REQUEST = {
'set-tabs':('NavigationSetTabsRequest','NavigationAcknowledgement'),
'select-tab':('NavigationSelectTabRequest','NavigationAcknowledgement'),
'set-tab-badge':('NavigationSetTabBadgeRequest','NavigationAcknowledgement'),
'set-tab-title':('NavigationSetTabTitleRequest','NavigationAcknowledgement'),
'close-tabs':('NavigationCloseTabsRequest','NavigationAcknowledgement'),
'set-bar-items':('NavigationSetBarItemsRequest','NavigationAcknowledgement'),
'set-stack':('NavigationSetStackRequest','NavigationAcknowledgement'),
'push-window':('NavigationPushWindowRequest','NavigationAcknowledgement'),
'pop-window':('NavigationPopWindowRequest','NavigationAcknowledgement')}

def normalize(plugin):
    # app-control recently added names already exported by process. Keep the
    # established process ABI and qualify only the new C object names.
    if plugin['name'] == 'app-control':
        renames = {'RestartRequest': 'AppControlRestartRequest', 'RestartResponse': 'AppControlRestartResponse'}
        for old, new in renames.items():
            if old in plugin['objects']:
                plugin['objects'][new] = plugin['objects'].pop(old)
                plugin['type_names'][new] = plugin['type_names'].pop(old)
        for call in plugin['calls']:
            call['types'] = [renames.get(t, t) for t in call['types']]

    # These synchronous ArkTS hooks do not appear in the Rust async-call AST.
    # Keep the reviewed reverse contracts alongside their generated C models.
    if plugin['name']=='window':
        for name,tag,fields in [
            ('WindowMoveRequested','MoveRequested',[('window_id','windowId','i64')]),
            ('WindowMoveResponse','MoveResponse',[('start_moving','startMoving','bool')]),
            ('WindowCloseRequested','CloseRequested',[('window_id','windowId','i64')]),
            ('WindowCloseResponse','CloseResponse',[('prevent_close','preventClose','bool')]),
        ]:
            model={'fields':[{'name':n,'js_name':js,'rust_type':t} for n,js,t in fields]}
            if name in plugin['objects']: assert plugin['objects'][name]==model
            plugin['objects'][name]=model
            plugin['type_names'][name]='ohos.window.'+tag
    native = json.loads((ROOT/'tools/c-native-contracts.json').read_text()).get(plugin['name'], {})
    for section in ['objects', 'type_names']:
        for name, value in native.get(section, {}).items():
            assert name not in plugin[section] or plugin[section][name] == value
            plugin[section][name] = value
    routes = {r['action']: [r['request'], r['response']] for r in native.get('routes', [])}
    if plugin['name'] == 'accessibility':
        for action in ['observe-reduce-motion', 'stop-observing-reduce-motion']:
            routes[action] = ['AccessibilityMotionRequest', 'AccessibilityEventAcknowledgement']
    for call in plugin['calls']:
        types=call['types']; action=call['action']; method=call['method']
        if plugin['name']=='accessibility' and action in ['send-event', 'announce-live']:
            types = ['AccessibilitySendEventRequest' if action=='send-event' else 'AccessibilityLiveAnnouncement', 'AccessibilityEventAcknowledgement']
        elif plugin['name']=='audio' and action=='update':
            types = ['AudioUpdatePayload', 'AudioUpdateResponse']
        elif plugin['name']=='window' and action=='set-status-bar':
            types = ['WindowStatusBarRequest', 'WindowAcknowledgement']
        elif method in ['window_command','window_state']:
            types=['WindowIdRequest','WindowAcknowledgement' if method=='window_command' else 'WindowStateResponse']
        elif plugin['name']=='navigation' and action in NAV_REQUEST:
            types=list(NAV_REQUEST[action])
        elif method in ['acknowledge','string_value']:
            types=['WebviewControllerRequest','WebviewAcknowledgement' if method=='acknowledge' else 'WebviewStringResponse']
        elif plugin['name']=='webview' and (not types or '_' in types):
            if action=='register-https-intercept': continue # Fully typed declaration also exists.
            types=list(WEB_REQUEST[action])
        elif len(types)==3: types=types[1:]
        assert len(types)==2 and all(t in plugin['type_names'] for t in types), (plugin['name'],call,types)
        assert action not in routes or routes[action]==types
        routes[action]=types
    if plugin['name']=='fault-injection': routes['disable']=['FaultNoopRequest','FaultInjectionAck']
    plugin['routes']=[{'action':a,'request':ts[0],'response':ts[1],'timeout_ms':TIMEOUTS.get((plugin['name'],a),0)} for a,ts in sorted(routes.items())]
    plugin['events']=[{'event':a,'request':req,'response':resp} for a,req,resp in EVENTS.get(plugin['name'],[])]
    return plugin

class Renderer:
    def __init__(self, plugin):
        self.p=plugin; self.name=plugin['name']; self.prefix='OHAbility_'+pascal(self.name)
        self.objects=plugin['objects']; self.extra={}; self.schemas={}
        for n in self.objects: self.schemas[n]='oc_'+n
        for o in self.objects.values():
            for f in o['fields']: self.ctype(optional(f['rust_type']) or f['rust_type'])
    def ctype(self,t):
        if t in BASE: return BASE[t][0]
        if t.startswith('Vec<'):
            inner=t[4:-1]; self.ctype(inner)
            self.extra[t]='OHAbility_'+ ('Nested' if inner.startswith('Vec<') else '') + re.sub('[^A-Za-z0-9]','',inner)+'List'
            return self.extra[t]
        assert t in self.objects,t
        return 'OHAbility_'+t
    def schema(self,t):
        if t in BASE:return BASE[t][1]
        if t.startswith('Vec<'):return 'oc_list_'+re.sub('[^A-Za-z0-9]','',t)
        return self.schemas[t]
    def typename(self,t):return 'std.bool' if t=='bool' else self.p['type_names'][t]
    def order(self):
        result=[]; pending=set(self.objects)
        while pending:
            ready=sorted(n for n in pending if all((optional(f['rust_type']) or f['rust_type']) not in pending for f in self.objects[n]['fields']))
            assert ready, pending
            result+=ready;pending-=set(ready)
        return result
    def render(self):
        include=header_name(self.name)
        guard=include.upper().replace('.','_')
        h=[f'/* Generated by tools/generate-plugins.py; edit the reviewed contract source. */',f'#ifndef {guard}',f'#define {guard}', '#include <oh_ability_contract.h>', '#ifdef __cplusplus','extern "C" {','#endif']
        if self.name in ['resource','deep-link','webview','clipboard']: h.insert(4, f'#include <oh_ability_{self.name.replace("-","_")}_native.h>')
        c=[f'/* Generated named-contract facade. */',f'#include "{include}"','#include "contract_internal.h"','#include <stdlib.h>','#include <string.h>']
        if self.name=='webview': c.append('#include "native_internal.h"')
        for n in self.objects:h.append(f'typedef struct OHAbility_{n} OHAbility_{n};')
        # Nested list dependencies are inserted from the innermost list first.
        for t,n in self.extra.items():h.append(f'typedef struct {{ const {self.ctype(t[4:-1])} *data; size_t length; }} {n};')
        for n in self.order():
            fields=self.objects[n]['fields'];h.append(f'struct OHAbility_{n} {{')
            for f in fields:
                opt=optional(f['rust_type'])
                if opt:h.append(f'    bool has_{field_name(f["name"])};')
                h.append(f'    {self.ctype(opt or f["rust_type"])} {field_name(f["name"])};')
            if not fields:h.append('    uint8_t reserved; /* Empty named object: initialize to zero. */')
            h.append('};')
        for n in self.objects:c.append(f'static const OC_Type oc_{n};')
        for t in self.extra:c.append(f'static const OC_Type {self.schema(t)} = {{ OC_LIST, sizeof({self.ctype(t)}), NULL, 0, &{self.schema(t[4:-1])} }};')
        for n,o in self.objects.items():
            if o['fields']:
                c.append(f'static const OC_Field fields_{n}[] = {{')
                for f in o['fields']:
                    opt=optional(f['rust_type']); present=f'offsetof(OHAbility_{n}, has_{field_name(f["name"])})' if opt else 'OC_REQUIRED'
                    c.append(f'    {{ "{f["js_name"]}", offsetof(OHAbility_{n}, {field_name(f["name"])}), {present}, &{self.schema(opt or f["rust_type"])} }},')
                c.append('};')
            c.append(f'static const OC_Type oc_{n} = {{ OC_OBJECT, sizeof(OHAbility_{n}), '+(f'fields_{n}, {len(o["fields"])}' if o['fields'] else 'NULL, 0')+', NULL };')
            for suffix,ret,args,body in [
                ('Clone',f'OHAbility_{n} *',f'const OHAbility_{n} *value',f'return oc_clone(&oc_{n}, value);'),
                ('Clear','void',f'OHAbility_{n} *value',f'oc_clear(&oc_{n}, value);'),
                ('Destroy','void',f'OHAbility_{n} *value',f'oc_destroy(&oc_{n}, value);')]:
                h.append(f'{ret} OHAbility_{n}_{suffix}({args});');c.append(f'{ret} OHAbility_{n}_{suffix}({args}) {{ {body} }}')
        # A response-specific completion adapter avoids incompatible function-pointer casts.
        if self.p['mode']!='MainThreadSyncBridge':
            for n in sorted({r['response'] for r in self.p['routes']}):
                h.append(f'typedef void (*OHAbility_{n}_Completion)(int status, const OHAbility_{n} *response, const char *error, void *userdata);')
                c.extend([f'typedef struct {{ OHAbility_{n}_Completion fn; void *data; }} Completion_{n};',
                          f'static void completed_{n}(int status, const void *value, const char *error, void *data) {{',
                          f'    Completion_{n} *ctx = data; ctx->fn(status, value, error, ctx->data); free(ctx);','}'])
        for route in self.p['routes']:
            action=route['action']; req=route['request']; resp=route['response'];fn=self.prefix+'_'+pascal(action)
            method='method_'+pascal(action);timeout=route['timeout_ms']
            c.append(f'static const OHAbility_BridgeMethod {method} = {{ "{self.p["id"]}", "{action}", "{self.typename(req)}", "{self.typename(resp)}" }};')
            if self.p['mode']=='MainThreadSyncBridge':
                args=f'napi_env env, const OHAbility_{req} *request, OHAbility_{resp} *out'
                h.append(f'int {fn}({args});');c.append(f'int {fn}({args}) {{ return oc_sync(env, &{method}, &oc_{req}, &oc_{resp}, request, out); }}')
                args=f'const OHAbility_{req} *request, OHAbility_{resp} *out, const OHAbility_CallOptions *options'
                h.append(f'int {fn}FromWorker({args});');c.append(f'int {fn}FromWorker({args}) {{ return oc_worker(&{method}, &oc_{req}, &oc_{resp}, request, out, options); }}')
            else:
                args=f'const OHAbility_{req} *request, const OHAbility_CallOptions *options, OHAbility_{resp}_Completion completion, void *userdata'
                h.append(f'int {fn}({args});')
                c.extend([f'int {fn}({args}) {{','    if (!completion) return OH_ABILITY_ERROR_INVALID_ARG;',
                          f'    Completion_{resp} *ctx = malloc(sizeof(*ctx)); if (!ctx) return OH_ABILITY_ERROR_BRIDGE;',
                          '    ctx->fn = completion; ctx->data = userdata;',
                          f'    int status = oc_async(&{method}, &oc_{req}, &oc_{resp}, request, options, completed_{resp}, ctx, {timeout});',
                          '    if (status) free(ctx); return status;','}'])
                args=f'napi_env env, const OHAbility_{req} *request, const OHAbility_CallOptions *options'
                h.append(f'napi_value {fn}Promise({args});');c.append(f'napi_value {fn}Promise({args}) {{ return oc_promise(env, &{method}, &oc_{req}, request, options, {timeout}); }}')
        if self.name!='resource':
            h.append('/* Handlers run synchronously on the N-API main thread. Reply exactly once before returning.\n * Request/reply context are borrowed until return; Clone a request to retain native data.\n * NULL handlers use conservative defaults (downloads/new windows denied, navigation allowed). */')
            for ev in self.p['events']:
                e=pascal(ev['event']);resp=self.ctype(ev['response'])
                h.append(f'typedef int (*{self.prefix}_{e}Reply)(const {resp} *response, void *reply_context);')
                c.append(f'static int reply_{e}(const {resp} *response, void *context) {{ return oc_reply(response, context); }}')
            h.append(f'typedef struct {self.prefix}_Handlers {{')
            for ev in self.p['events']:
                e=pascal(ev['event']);h.append(f'    void (*on_{ev["event"].replace("-","_")})(const {self.ctype(ev["request"])} *request, {self.prefix}_{e}Reply reply, void *reply_context, void *userdata);')
            h.append('    void (*on_lifecycle)(const OHAbility_LifecycleEvent *event, void *userdata);');h.append(f'}} {self.prefix}_Handlers;')
            h.append(f'int {self.prefix}_RegisterPlugin(const {self.prefix}_Handlers *handlers, void *userdata);')
            c.extend([f'static {self.prefix}_Handlers handlers;', 'static void *handler_data;'])
            if self.p['events']:
                c.extend(['static int on_event(napi_env env, const char *event, const char *request_type, napi_value value, const char *response_type, napi_value *out, void *data) {','    (void)data;'])
                for ev in self.p['events']:
                    e=pascal(ev['event']);req=ev['request'];resp=ev['response'];ctype=self.ctype(resp);schema=self.schema(resp)
                    default='true' if resp=='bool' else '{0}'
                    c.extend([f'    if (!strcmp(event, "{ev["event"]}")) {{',
                        f'        if (!oc_named(request_type, response_type, "{self.typename(req)}", "{self.typename(resp)}")) return OH_ABILITY_ERROR_INVALID_ARG;',
                        f'        {self.ctype(req)} request = {{0}}; int status = oc_decode(env, &oc_{req}, value, &request); if (status) return status;',
                        f'        OC_Reply reply = {{ .env = env, .type = &{schema}, .status = OH_ABILITY_ERROR_BRIDGE }};',
                        *([f'        status = oc_webview_controller(event, &request); if (status < 0) {{ oc_clear(&oc_{req}, &request); return status; }}'] if self.name=='webview' and ev['event'] in ('controller-attached','controller-removed') else []),
                        *([f'        OHAbility_WebviewEngineLifecycleResponse *native_response = NULL; status = oc_webview_engine(event, &request, &native_response); if (status) {{ oc_clear(&oc_{req}, &request); return status; }}'] if self.name=='webview' and req=='WebviewEngineLifecycleEvent' else []),
                        *(['        bool dispatch = status == 0;'] if self.name=='webview' and ev['event'] in ('controller-attached','controller-removed') else [f'        bool dispatch = oc_webview_is_current(request.id, request.native_tag);'] if self.name=='webview' and not req.startswith('NativeWebview') and {'id','native_tag'} <= {f['name'] for f in self.objects[req]['fields']} else ['        bool dispatch = true;']),
                        f'        if (dispatch && handlers.on_{ev["event"].replace("-","_")}) handlers.on_{ev["event"].replace("-","_")}(&request, reply_{e}, &reply, handler_data);',
                        '        else {',f'            {ctype} response = {default};'])
                    if resp!='bool':
                        for f in self.objects[resp]['fields']:
                            if f['name']=='accepted':
                                accepted = 'false' if self.name == 'accessibility' and ev['event'] == 'reduce-motion-changed' else 'true'
                                c.append(f'            response.accepted = {accepted};')
                            elif f['rust_type']=='String': c.append(f'            response.{field_name(f["name"])} = "";')
                    if self.name=='webview' and req=='WebviewEngineLifecycleEvent':
                        c.append('            oc_reply(native_response, &reply);')
                        # The default response above is unused when native declarations supply it.
                        c.append('            (void)response;')
                    else: c.append('            oc_reply(&response, &reply);')
                    c.extend(['        }', *(['        OHAbility_WebviewEngineLifecycleResponse_Destroy(native_response);'] if self.name=='webview' and req=='WebviewEngineLifecycleEvent' else []),f'        oc_clear(&oc_{req}, &request);',
                        '        if (!reply.replied) return OH_ABILITY_ERROR_BRIDGE;',
                        '        *out = reply.value; return reply.status;', '    }'])
                c.extend(['    return OH_ABILITY_ERROR_NOT_FOUND;','}'])
            c.extend(['static void lifecycle(const OHAbility_LifecycleEvent *event, void *data) {',
                      '    (void)data;', *(['    oc_webview_lifecycle(event);'] if self.name=='webview' else []),
                      '    if (handlers.on_lifecycle) handlers.on_lifecycle(event, handler_data);','}',
                      f'int {self.prefix}_RegisterPlugin(const {self.prefix}_Handlers *callbacks, void *userdata) {{',
                      '    const OHAbility_Plugin plugin = {',
                      '        .execution = '+('OH_ABILITY_PLUGIN_SYNC_MAIN_THREAD' if self.p['mode']=='MainThreadSyncBridge' else 'OH_ABILITY_PLUGIN_ASYNC')+',',
                      '        .required_contexts = '+(' | '.join({'Ability':'OH_ABILITY_CONTEXT_ABILITY','WindowStage':'OH_ABILITY_CONTEXT_WINDOW_STAGE','UiContext':'OH_ABILITY_CONTEXT_UI'}[r] for r in self.p['requires']) or '0')+',',
                      '        .on_sync_event = '+('on_event' if self.p['events'] else 'NULL')+', .on_lifecycle = lifecycle,','    };',
                      f'    int status = OHAbility_RegisterPlugin("{self.p["id"]}", &plugin, NULL);',
                      '    if (status == 0) { if (callbacks) handlers = *callbacks; else memset(&handlers, 0, sizeof(handlers)); handler_data = userdata; }',
                      '    return status;','}'])
        h+=['#ifdef __cplusplus','}','#endif','#endif']
        directory=ROOT/'plugins'/self.name
        return {directory/'include'/include: '\n'.join(h)+'\n', directory/'src'/'plugin.c': '\n'.join(c)+'\n'}

def api_reference(plugins):
    lines=['# C plugin route reference','','Generated contract inventory: named N-API objects match the paired Rust/ArkTS checkout.','']
    for p in plugins:
        if not p['id']: continue
        lines += ['## '+p['name'],'',f"ID: `{p['id']}`. Execution: `{p['mode']}`. Header: `{header_name(p['name'])}`.",'','| Action | Native request | Native response | Default timeout |','|---|---|---|---|']
        for r in p['routes']:
            timeout=f"{r['timeout_ms']//1000}s" if r['timeout_ms'] else 'host default'
            lines.append(f"| `{r['action']}` | `OHAbility_{r['request']}` | `OHAbility_{r['response']}` | {timeout} |")
        if p['events']:
            lines += ['','| Reverse event | Native request | Native response |','|---|---|---|']
            for e in p['events']:
                response='bool' if e['response']=='bool' else 'OHAbility_'+e['response']
                lines.append(f"| `{e['event']}` | `OHAbility_{e['request']}` | `{response}` |")
        if p['name']=='resource':
            lines += ['','Inbound `resource-manager-ready` converts `ohos.resource.ResourceManagerRef` to a native manager and responds with `ohos.resource.ResourceManagerReadyResponse`. Use Acquire/Visit/Release; no platform N-API value is retained.']
        lines += ['']
    return '\n'.join(lines)

def main():
    parser=argparse.ArgumentParser();parser.add_argument('inventory',type=Path);parser.add_argument('--check',action='store_true');parser.add_argument('--clang-format');args=parser.parse_args()
    plugins=[normalize(p) for p in json.loads(args.inventory.read_text())]
    outputs={ROOT/'tools'/'plugin-contracts.json': json.dumps(plugins,indent=2)+'\n', ROOT/'plugins'/'API.md': api_reference(plugins)}
    for p in plugins:
        if p['id']: outputs.update(Renderer(p).render())
    changed=[]
    for path,source in outputs.items():
        if args.clang_format and path.suffix in ['.c','.h']:
            import subprocess
            source=subprocess.run([args.clang_format],input=source,text=True,capture_output=True,check=True).stdout
        if args.check:
            if not path.exists() or path.read_text()!=source: changed.append(str(path.relative_to(ROOT)))
        else:
            path.parent.mkdir(parents=True,exist_ok=True);path.write_text(source)
    if changed: raise SystemExit('Generated files differ: '+', '.join(changed))
    print(f'{len(plugins)} crates, {sum(len(p["objects"]) for p in plugins)} objects, {sum(len(p["routes"]) for p in plugins)} actions, {sum(len(p["events"]) for p in plugins)} events')
if __name__=='__main__':main()
