// SPDX-License-Identifier: MIT OR Apache-2.0
const assert = require('node:assert/strict');
const fs = require('node:fs');
const addon = require(process.argv[2]);
const plugins = JSON.parse(fs.readFileSync(process.argv[3], 'utf8'));
const objects = Object.assign({}, ...plugins.map(p => p.objects));
const marker = '样本 "quote"\\line\n';
function fixture(type, depth = 0, optional = true) {
  if (type === 'bool') return true;
  if (type === 'String') return marker;
  if (type === 'f64') return 1.25;
  if (['i32', 'i64', 'u32', 'u16', 'u8'].includes(type)) return 7;
  if (type === 'Either<f64,String>') return '75%';
  if (type === 'BTreeMap<String,String>') return Object.fromEntries([['__proto__', marker]]);
  if (type.startsWith('Vec<')) return [fixture(type.slice(4, -1), depth, optional)];
  const out = {};
  for (const f of objects[type].fields) {
    const opt = f.rust_type.startsWith('Option<');
    if (opt && (!optional || depth >= 3)) continue;
    out[f.js_name] = fixture(opt ? f.rust_type.slice(7, -1) : f.rust_type, depth + 1, optional);
  }
  return out;
}
const routes = plugins.flatMap(p => p.routes.map(r => ({ p, r })));
const tick = () => new Promise(resolve => setTimeout(resolve, 5));
let selected;
let rejection = false;
let malformed = false;
const invoke = (id, action, req, resp, value, timeout) => {
  assert.equal(id, selected.p.id);
  assert.equal(action, selected.r.action);
  assert.equal(req, selected.p.type_names[selected.r.request]);
  assert.equal(resp, selected.p.type_names[selected.r.response]);
  assert.deepEqual(value, fixture(selected.r.request));
  if (timeout !== undefined) assert.equal(timeout, selected.r.timeout_ms || 15000);
  if (rejection) throw new Error('injected platform rejection');
  if (malformed) return { text: 42 };
  return fixture(selected.r.response);
};
const bindings = { bridgeInvoke: (...args) => Promise.resolve().then(() => invoke(...args)), bridgeInvokeSync: invoke, bridgeDispatch() {} };
(async () => {
  let owner = 'plugins';
  try {
    const life = addon.init(bindings, owner, {moduleName:'plugins'});
    assert.equal(life.bridgePlugins.length, plugins.filter(p => p.id).length);
    for (const p of plugins.filter(p => p.id)) {
      const d = life.bridgePlugins.find(d => d.id === p.id);
      assert.equal(d.execution, p.mode === 'MainThreadSyncBridge' ? 'sync-main-thread' : 'async');
      assert.deepEqual(d.requires, p.requires.map(r => ({Ability:'ability',WindowStage:'window-stage',UiContext:'ui-context'})[r]));
    }
    let count = 0;
    for (let i=0;i<routes.length;i++) {
      selected=routes[i];
      assert.equal(addon.callCase(i), 0);
      if (selected.p.mode !== 'MainThreadSyncBridge') {
        count++;
        for(let retry=0;retry<200 && addon.pluginStats()[0]<count;retry++) await tick();
        assert.deepEqual(addon.pluginStats(), [count,0]);
        assert.deepEqual(await addon.callCase(i,true), fixture(selected.r.response));
      }
    }
    for (const p of plugins) for (const e of [...p.events].sort((a,b)=>(a.event==='controller-removed')-(b.event==='controller-removed'))) {
      const resp = addon.onBridgeSyncEvent(p.id,e.event,p.type_names[e.request],e.response==='bool'?'std.bool':p.type_names[e.response],fixture(e.request));
      assert.deepEqual(resp, fixture(e.response));
      assert.throws(() => addon.onBridgeSyncEvent(p.id,e.event,'invalid.Type','std.bool',fixture(e.request)));
    }
    assert.throws(() => addon.onBridgeSyncEvent('ohos.webview','controller-attached',
      'ohos.webview.ControllerEvent','ohos.webview.EventAcknowledgement',{id:'a\0b',nativeTag:'tag'}));
    assert.throws(() => addon.onBridgeSyncEvent('ohos.system-state','state-changed',
      'ohos.system-state.ChangedEvent','std.bool',{kind:'thermal',thermalLevel:2**40}));
    // Rejection reaches typed callbacks exactly once and releases both native trees.
    selected=routes.find(x => x.p.name==='accessibility' && x.r.action==='get-font-scale');
    rejection=true;
    assert.equal(addon.callCase(routes.indexOf(selected)),0);
    for(let retry=0;retry<200 && addon.pluginStats()[0]===count;retry++) await tick();
    count++;
    assert.equal(addon.pluginStats()[0],count);
    assert.notEqual(addon.pluginStats()[1],0);
    rejection=false;
    malformed=true;
    assert.equal(addon.callCase(routes.indexOf(selected)),0);
    for(let retry=0;retry<200 && addon.pluginStats()[0]===count;retry++) await tick();
    count++;
    assert.deepEqual(addon.pluginStats(),[count,-1]);
    malformed=false;
    // Queue cancellation must not call a stale builder after reinitialization.
    selected=routes.find(x=>x.p.name==='menu');
    assert.equal(addon.callCase(routes.indexOf(selected)),0);
    addon.disposeBridge(owner);
    for(let retry=0;retry<200 && addon.pluginStats()[0]===count;retry++) await tick();
    assert.deepEqual(addon.pluginStats(),[count+1,-7]);
    owner='recreated'; addon.init(bindings,owner,{moduleName:'plugins'});
    assert.equal(addon.callCase(routes.indexOf(selected)),0);
    for(let retry=0;retry<200 && addon.pluginStats()[0]===count+1;retry++) await tick();
    assert.deepEqual(addon.pluginStats(),[count+2,0]);
    console.log(`C plugins: ${plugins.length} optional facades, ${Object.keys(objects).length} native models, ${routes.length} routes, ${plugins.reduce((sum,p)=>sum+p.events.length,0)} typed events, rejection and recreation passed`);
  } finally { addon.disposeBridge(owner); }
})().catch(e => { console.error(e); process.exitCode=1; addon.disposeBridge('plugins'); addon.disposeBridge('recreated'); });
