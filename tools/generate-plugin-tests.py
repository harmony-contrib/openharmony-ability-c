#!/usr/bin/env python3
# SPDX-License-Identifier: MIT OR Apache-2.0
"""Compile native fixtures against every public C facade; no generated production test hooks."""
import importlib.util
import json
import sys
from pathlib import Path
spec=importlib.util.spec_from_file_location('generator',Path(__file__).with_name('generate-plugins.py'))
g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)
root=Path(__file__).resolve().parent.parent
plugins=json.loads((root/'tools/plugin-contracts.json').read_text())
objects={n:o for p in plugins for n,o in p['objects'].items()}
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)
c=['#include "oh_state.h"','#include <assert.h>','#include <stdlib.h>','#include <string.h>']
for p in plugins:c.append(f'#include <{g.header_name(p["name"])}>')
c+=['static int completed_count, last_status;', 'static char *text(void) { const char *s = "样本 \\\"quote\\\"\\\\line\\n"; size_t n=strlen(s)+1; char *p=malloc(n); assert(p); memcpy(p,s,n); return p; }']
for n in objects:c.extend([f'static OHAbility_{n} *make_{n}(unsigned depth, bool optional);',f'static void check_{n}(const OHAbility_{n} *a, const OHAbility_{n} *b);'])
serial=0
def fill(t,lhs,depth,indent='    '):
 global serial
 serial+=1;k=serial;res=[]
 if t=='String':res=[f'{lhs}=text();']
 elif t=='bool':res=[f'{lhs}=true;']
 elif t in ['i32','i64','u32','u16','u8']:res=[f'{lhs}=7;']
 elif t=='f64':res=[f'{lhs}=1.25;']
 elif t=='Either<f64,String>':res=[f'{lhs}.kind=OH_ABILITY_LENGTH_STRING;',f'{lhs}.text=malloc(4); assert({lhs}.text); memcpy((void *){lhs}.text,"75%",4);']
 elif t=='BTreeMap<String,String>':
  res=[f'OHAbility_StringEntry *map{k}=calloc(1,sizeof(*map{k})); assert(map{k});',f'map{k}->key=malloc(10); assert(map{k}->key); memcpy((void *)map{k}->key,"__proto__",10);',f'map{k}->value=text();',f'{lhs}=(OHAbility_StringMap){{map{k},1}};']
 elif t.startswith('Vec<'):
  inner=t[4:-1];ct=g.BASE[inner][0] if inner in g.BASE else ('OHAbility_'+__import__('re').sub('[^A-Za-z0-9]','',inner[4:-1])+'List' if inner.startswith('Vec<') else 'OHAbility_'+inner)
  # String storage needs a mutable pointer slot, not a pointer to const pointer.
  res=[f'{ct} *array{k}=calloc(1,sizeof(*array{k})); assert(array{k});',f'{lhs}.data=array{k}; {lhs}.length=1;']
  res+= [x.strip() for x in fill(inner,f'array{k}[0]',depth,indent)]
 elif t in objects:
  res=[f'OHAbility_{t} *nested{k}=make_{t}({depth},optional);',f'{lhs}=*nested{k}; free(nested{k});']
 else:raise ValueError(t)
 return [indent+x for x in res]

def compare(t,a,b,indent='    ',level=0):
 if t=='String':return [indent+f'assert({a} && {b} && !strcmp({a},{b}));']
 if t in ['bool','i32','i64','u32','u16','u8','f64']:return [indent+f'assert({a}=={b});']
 if t=='Either<f64,String>':return [indent+f'assert({a}.kind=={b}.kind); if ({a}.kind==OH_ABILITY_LENGTH_STRING) assert(!strcmp({a}.text,{b}.text)); else assert({a}.number=={b}.number);']
 if t=='BTreeMap<String,String>':return [indent+f'assert({a}.length=={b}.length); for(size_t i=0;i<{a}.length;++i){{ assert(!strcmp({a}.data[i].key,{b}.data[i].key)); assert(!strcmp({a}.data[i].value,{b}.data[i].value)); }}']
 if t.startswith('Vec<'):
  index=f'i{level}'
  return [indent+f'assert({a}.length=={b}.length); for(size_t {index}=0;{index}<{a}.length;++{index}) {{']+compare(t[4:-1],a+f'.data[{index}]',b+f'.data[{index}]',indent+'    ',level+1)+[indent+'}']
 return [indent+f'check_{t}(&{a},&{b});']
for n,o in objects.items():
 c.extend([f'static OHAbility_{n} *make_{n}(unsigned depth, bool optional) {{',f'    OHAbility_{n} *p=calloc(1,sizeof(*p)); assert(p); (void)depth; (void)optional;'])
 for f in o['fields']:
  opt=g.optional(f['rust_type']);name=g.field_name(f['name'])
  if opt:c.append(f'    p->has_{name}=optional && depth<3; if(p->has_{name}) {{')
  c+=fill(opt or f['rust_type'],f'p->{name}','depth+1')
  if opt:c.append('    }')
 c+=['    return p;','}',f'static void check_{n}(const OHAbility_{n} *a, const OHAbility_{n} *b) {{','    assert(a && b);']
 for f in o['fields']:
  opt=g.optional(f['rust_type']);name=g.field_name(f['name'])
  if opt:c.append(f'    assert(a->has_{name}==b->has_{name}); if(a->has_{name}) {{')
  c+=compare(opt or f['rust_type'],'a->'+name,'b->'+name)
  if opt:c.append('    }')
 c+=['}']
# Every model is independently cloned with absent and present optionals.
c+=['static void test_clones(void) {']
for n in objects:c+= [f'    for(int optional=0;optional<2;++optional) {{ OHAbility_{n} *a=make_{n}(0,optional); OHAbility_{n} *b=OHAbility_{n}_Clone(a); check_{n}(a,b); OHAbility_{n}_Destroy(a); OHAbility_{n}_Destroy(b); }}']
c+=['}']
for n in sorted({r['response'] for p in plugins if p['mode']!='MainThreadSyncBridge' for r in p['routes']}):
 c += [f'static void done_{n}(int status, const OHAbility_{n} *value, const char *error, void *userdata) {{',
       '    (void)error; (void)userdata; last_status=status; ++completed_count; if(status) return;',
       f'    OHAbility_{n} *expected=make_{n}(0,true); check_{n}(value,expected);',
       f'    OHAbility_{n} *copy=OHAbility_{n}_Clone(value); check_{n}(copy,expected); OHAbility_{n}_Destroy(copy); OHAbility_{n}_Destroy(expected);','}']
routes=[]
for p in plugins:
 for r in p['routes']:routes.append((p,r))
c+=['static napi_value call_case(napi_env env, napi_callback_info info) {','    size_t argc=2; napi_value args[2]; uint32_t index; bool promise=false; napi_get_cb_info(env,info,&argc,args,NULL,NULL); assert(argc>=1); napi_get_value_uint32(env,args[0],&index); if(argc>1)napi_get_value_bool(env,args[1],&promise);','    int status=-1; napi_value result=NULL; switch(index) {']
for i,(p,r) in enumerate(routes):
 req=r['request'];resp=r['response'];fn='OHAbility_'+g.pascal(p['name'])+'_'+g.pascal(r['action'])
 c+=[f'    case {i}: {{ OHAbility_{req} *request=make_{req}(0,true);']
 if p['mode']=='MainThreadSyncBridge':
  c+=[f'        OHAbility_{resp} response={{0}}; status={fn}(env,request,&response);',f'        if(!status) {{ OHAbility_{resp} *expected=make_{resp}(0,true); check_{resp}(&response,expected); OHAbility_{resp}_Destroy(expected); OHAbility_{resp}_Clear(&response); }}']
 else:c+=[f'        if(promise)result={fn}Promise(env,request,NULL); else status={fn}(request,NULL,done_{resp},NULL);']
 c+=[f'        OHAbility_{req}_Destroy(request); break; }}']
c+=['    default: assert(false); }','    if(promise)return result; napi_create_int32(env,status,&result); return result;','}']
# Typed reverse handlers check decoding and answer using transient owned native memory.
for p in plugins:
 for ev in p['events']:
  e=g.pascal(ev['event']);pref='OHAbility_'+g.pascal(p['name']);req=ev['request'];resp=ev['response']
  c+=[f'static void event_{g.pascal(p["name"])}_{e}(const OHAbility_{req} *request, {pref}_{e}Reply reply, void *context, void *data) {{',f'    (void)data; OHAbility_{req} *expected=make_{req}(0,true); check_{req}(request,expected); OHAbility_{req}_Destroy(expected);']
  if resp=='bool':c+=['    bool response=true; assert(reply(&response,context)==0);']
  else:c+=[f'    OHAbility_{resp} *response=make_{resp}(0,true); assert(reply(response,context)==0); OHAbility_{resp}_Destroy(response);']
  c+=['}']
c+=['static napi_value stats(napi_env env, napi_callback_info info) { (void)info; napi_value result,a,b; napi_create_array_with_length(env,2,&result); napi_create_int32(env,completed_count,&a); napi_create_int32(env,last_status,&b); napi_set_element(env,result,0,a); napi_set_element(env,result,1,b); return result; }',
'napi_value plugin_test_init(napi_env env,napi_value exports) { assert(OHAbility_RegisterModule(env,exports)==0); test_clones();']
for p in plugins:
 if not p['id']:continue
 pref='OHAbility_'+g.pascal(p['name'])
 if p['name']=='resource':c+=['    assert(OHAbility_Resource_RegisterPlugin()==0);'];continue
 c+=[f'    const {pref}_Handlers handlers_{g.pascal(p["name"])} = {{']
 for ev in p['events']:c+=[f'        .on_{ev["event"].replace("-","_")}=event_{g.pascal(p["name"])}_{g.pascal(ev["event"])},']
 c+=['        .on_lifecycle=NULL };',f'    assert({pref}_RegisterPlugin(getenv("OH_ABILITY_TEST_NATIVE") ? NULL : &handlers_{g.pascal(p["name"])},NULL)==0);']
c+=['    extern void plugin_native_test_exports(napi_env, napi_value); plugin_native_test_exports(env, exports);', '    const napi_property_descriptor props[]={{"callCase",NULL,call_case,NULL,NULL,NULL,napi_default,NULL},{"pluginStats",NULL,stats,NULL,NULL,NULL,napi_default,NULL}};','    assert(napi_define_properties(env,exports,2,props)==napi_ok); return exports;','}']
(out/'plugin_cases.c').write_text('\n'.join(c)+'\n')
(out/'plugins.json').write_text(json.dumps(plugins))
(out/'headers.cpp').write_text('\n'.join(f'#include <{g.header_name(p["name"])}>' for p in plugins)+'\n')
