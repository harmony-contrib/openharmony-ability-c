// SPDX-License-Identifier: MIT OR Apache-2.0
const assert = require('node:assert/strict');
const addon = require(process.argv[2]);
const bindings={bridgeInvoke(){return Promise.resolve({accepted:true});},bridgeInvokeSync(){return {accepted:true};},bridgeDispatch(){}};
const event=(name,req,resp,value)=>addon.onBridgeSyncEvent('ohos.webview',name,`ohos.webview.${req}`,`ohos.webview.${resp}`,value);
const engine=(name,schemes=[])=>event(name,'EngineLifecycleEvent','EngineLifecycleResponse',{phase:name,schemes});
const controller=(name,tag)=>event(name,'ControllerEvent','EventAcknowledgement',{id:'view',nativeTag:tag});
let owner='native';
try {
  const lifecycle=addon.init(bindings,owner,{moduleName:'plugins'});
  assert.deepEqual(addon.onBridgeSyncEvent('ohos.accessibility','subscriptions-ready',
    'ohos.accessibility.SubscriptionsRequest','ohos.accessibility.Subscriptions',{}),
    {screenReader:false,motionIds:[]});
  assert.deepEqual(addon.onBridgeSyncEvent('ohos.accessibility','reduce-motion-changed',
    'ohos.accessibility.MotionState','ohos.accessibility.EventAcknowledgement',{id:'1',enabled:true}),
    {accepted:false});
  addon.declare();
  const declarations=[{scheme:'testapp',options:1}];
  assert.deepEqual(engine('seal-engine-schemes'),{accepted:true,schemes:declarations});
  assert.equal(addon.lateScheme(),-2);
  engine('before-engine-init');engine('before-engine-init');
  assert.equal(addon.nativeCounts()[2],1);
  assert.throws(()=>engine('engine-initialized',[]));
  engine('engine-initialized',declarations);
  assert.deepEqual(controller('controller-attached','old'),{accepted:true});
  assert.equal(addon.nativeTag(),'old');
  controller('controller-attached','old');
  assert.deepEqual(addon.nativeCounts().slice(3),[1,1]);
  controller('controller-attached','new');controller('controller-removed','old');
  assert.equal(addon.nativeTag(),'new');
  assert.deepEqual(addon.nativeCounts().slice(3),[2,2]);
  assert.deepEqual(addon.onBridgeSyncEvent('ohos.resource','resource-manager-ready','ohos.resource.ResourceManagerRef','ohos.resource.ResourceManagerReadyResponse',{}),{accepted:true});
  addon.resourceHold();
  lifecycle.windowStageEventCallback.onAbilityCreateWithWant({uri:'sample://initial',parametersJson:'opaque application payload',isContinuation:true});
  assert.deepEqual(addon.launchState(),['sample://initial','opaque application payload','opaque application payload',true]);
  assert.deepEqual(addon.launchState(),['','','',true]);
  assert.equal(addon.readContinueSnapshot(),'snapshot');
  addon.disposeBridge(owner);
  assert.equal(addon.nativeTag(),null);
  assert.deepEqual(addon.nativeCounts().slice(0,2),[1,0]);
  addon.resourceRelease();
  assert.deepEqual(addon.nativeCounts().slice(0,2),[1,1]);
  owner='restored';addon.init(bindings,owner,{moduleName:'plugins'});
  assert.equal(addon.readContinueSnapshot(),'snapshot');
  assert.deepEqual(addon.launchState(),['','','',false]);
  engine('engine-initialized',declarations);
  controller('controller-attached','restored');
  assert.equal(addon.nativeTag(),'restored');
  assert.equal(addon.nativeCounts()[2],1);
  console.log('C plugin native state: scheme seal, copied proxy declarations, controller generations, resource leases and continuation recreation passed');
} finally { addon.disposeBridge(owner); }
