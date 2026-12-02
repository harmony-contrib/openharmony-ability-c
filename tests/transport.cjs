// SPDX-License-Identifier: MIT OR Apache-2.0
const assert = require('node:assert/strict');
const { spawnSync } = require('node:child_process');
const cleanup = spawnSync(process.execPath, [require.resolve('./cleanup.cjs'), process.argv[2]], {
  encoding: 'utf8', timeout: 10000,
  env: { ...process.env, OH_ABILITY_TEST_CLEANUP: '1',
    ...(process.env.OH_ABILITY_TEST_ASAN_RUNTIME ? {
      DYLD_INSERT_LIBRARIES: process.env.OH_ABILITY_TEST_ASAN_RUNTIME,
    } : {}),
  },
});
assert.equal(cleanup.status, 0, cleanup.stderr);
assert.match(cleanup.stderr, /C_ENV_CLEANUP_COMPLETE/);
const addon = require(process.argv[2]);
assert.equal(typeof addon.isDesktopDevice, 'function');
assert.equal(addon.isDesktopDevice(), false);
assert.equal(typeof addon.deviceType, 'function');
assert.equal(addon.deviceType(), 'default');
const tick = () => new Promise((resolve) => setTimeout(resolve, 30));
let owner = 'first';
let invocations = [];
let resolvePending;
const bindings = {
  bridgeInvoke(...args) {
    invocations.push(args);
    return Promise.resolve('response');
  },
  bridgeInvokeSync(...args) {
    assert.equal(args.length, 5);
    assert.deepEqual(args.slice(0, 4), ['test.plugin', 'echo', 'std.string', 'std.string']);
    return 'sync-response';
  },
  bridgeDispatch() {},
};
const waitFor = async (predicate, message) => {
  for (let i = 0; i < 100; ++i) {
    if (predicate()) return;
    await tick();
  }
  assert.fail(message);
};
const finishSubWindows = async (indices = [0]) => {
  await waitFor(() => indices.every((i) => addon.subWindowResults()[i][0] !== 123),
    'sub-window worker did not complete');
  const results = addon.subWindowResults();
  addon.joinSubWindows();
  return indices.map((i) => results[i]);
};
const verifySubWindowConfig = (config) => {
  assert(Number.isInteger(config.windowId) && config.windowId > 0);
  assert.deepEqual(config, {
    name: 'native-test', nativeModuleName: 'test',
    width: 640.5, height: 480.25, x: -12.5, y: 34.75,
    decorations: true, transparent: false, show: true, focus: false,
    modal: false, independent: true, windowId: config.windowId,
    ...('backgroundColor' in config ? { backgroundColor: 0xff123456 } : {}),
    ...('displayId' in config ? { displayId: 4294967297 } : {}),
  });
};
let createdConfigs = [];
const createSubWindow = (config) => {
  verifySubWindowConfig(config);
  createdConfigs.push(config);
  return Promise.resolve(73);
};
const testWindowLifecycle = (lifecycle) => {
  const callbacks = lifecycle.windowStageEventCallback;
  const mainRect = { left: 1, top: 2, width: 800, height: 600 };
  const subRect = { left: 11, top: 12, width: 400, height: 300 };
  callbacks.onWindowSizeChange({ width: 800, height: 600 });
  callbacks.onWindowSizeChange({ windowId: 73, width: 400, height: 300 });
  callbacks.onWindowRectChange({ reason: 0, rect: mainRect });
  // Arrives before renderWindow: reserve a slot without losing the rectangle.
  callbacks.onWindowRectChange({ windowId: 73, reason: 0, rect: subRect });
  assert.deepEqual(addon.windowRect(0), [0, 1, 2, 800, 600]);
  assert.deepEqual(addon.windowRect(73), [0, 11, 12, 400, 300]);
  assert.deepEqual(addon.windowRect(999), [-4, 0, 0, 0, 0]);
  const area = { visible: true, leftRect: subRect, rightRect: subRect,
    topRect: subRect, bottomRect: subRect };
  callbacks.onAvoidAreaChange({ type: 0, area });
  callbacks.onAvoidAreaChange({ windowId: 73, type: 0, area });
  callbacks.onWindowFocusChange({ focused: true });
  callbacks.onWindowFocusChange({ windowId: 73, focused: true });
  addon.notifyWindowStatus(0, 1);
  addon.notifyWindowStatus(73, 2);
  assert.deepEqual(addon.takeWindowEvents(), [
    ['resize', 0], ['resize', 73], ['rect', 0], ['rect', 73],
    ['avoid', 0], ['avoid', 73], ['focus', 0], ['focus', 73],
    ['status', 0], ['status', 73],
  ]);
  addon.notifyNativeWindowClose(73);
  addon.notifyWindowClose(73); // FloatPage calls both; emit one close only.
  assert.deepEqual(addon.takeWindowEvents(), [['closed', 73]]);
  assert.deepEqual(addon.windowRect(73), [-4, 0, 0, 0, 0]);
  assert.deepEqual(addon.windowRect(0), [0, 1, 2, 800, 600]);
  addon.notifyNativeWindowClose(0);
  assert.deepEqual(addon.takeWindowEvents(), [['closed', 0]]);
};
const testSubWindows = async (lifecycle) => {
  assert.equal(addon.subWindowMainGuard(), -8);
  addon.startSubWindow();
  assert.deepEqual(await finishSubWindows(), [[0, 73]]);
  assert.equal(createdConfigs[0].backgroundColor, 0xff123456);
  testWindowLifecycle(lifecycle);

  // Multiple outstanding Promises settle out of order into separate native waits.
  const pending = [];
  addon.registerCreateSubWindowTsfn((config) => {
    verifySubWindowConfig(config);
    return new Promise((resolve) => pending.push({ config, resolve }));
  });
  for (let i = 0; i < 4; ++i) addon.startSubWindow(i);
  await waitFor(() => pending.length === 4, 'concurrent creation did not dispatch');
  assert.equal(new Set(pending.map(({ config }) => config.windowId)).size, 4);
  assert.equal(pending.filter(({ config }) => 'backgroundColor' in config).length, 1);
  assert.deepEqual(pending.filter(({ config }) => 'displayId' in config).map(({ config }) => config.displayId), [4294967297]);
  for (let i = pending.length - 1; i >= 0; --i) pending[i].resolve(pending[i].config.windowId);
  const results = await finishSubWindows([0, 1, 2, 3]);
  assert(results.every(([status]) => status === 0));
  assert.deepEqual(new Set(results.map(([, id]) => id)), new Set(pending.map(({ config }) => config.windowId)));

  for (const fn of [
    () => Promise.reject(new Error('creation rejected')),
    () => { throw new Error('creation threw'); },
    () => 73,
    ...[0, -1, 1.5, NaN, Infinity, 0x100000000, '73', undefined].map((value) => () => Promise.resolve(value)),
    () => Object.assign(Promise.resolve(73), { then() { throw new Error('then failed'); } }),
  ]) {
    addon.registerCreateSubWindowTsfn(fn);
    addon.startSubWindow();
    assert.deepEqual(await finishSubWindows(), [[-5, 0xffffffff]]);
  }
  addon.registerCreateSubWindowTsfn(createSubWindow);
  assert.throws(() => addon.registerCreateSubWindowTsfn(123), /function/);
  // An invalid replacement must preserve the previous registration.
  addon.startSubWindow();
  assert.deepEqual(await finishSubWindows(), [[0, 73]]);

  let settle;
  addon.registerCreateSubWindowTsfn(() => new Promise((resolve) => { settle = resolve; }));
  addon.startSubWindow();
  await waitFor(() => typeof settle === 'function', 'pending creation did not dispatch');
  addon.disposeBridge(owner);
  assert.deepEqual(await finishSubWindows(), [[-7, 0xffffffff]]);
  owner = 'sub-window-recreated';
  addon.init(bindings, owner, { moduleName: 'test', basePath: '/tmp/test' });
  settle(999); // A late resolution cannot touch the released wait context.
  await tick();
  addon.registerCreateSubWindowTsfn(createSubWindow);
  addon.disposeBridge(owner);
  owner = 'sub-window-persistent';
  const replacement = addon.init(bindings, owner, { moduleName: 'test', basePath: '/tmp/test' });
  addon.startSubWindow(); // Process-level registration survived dispose/init.
  assert.deepEqual(await finishSubWindows(), [[0, 73]]);
  return replacement;
};

(async () => {
  try {
    assert.equal(addon.send(), -2);
    assert.deepEqual(addon.stats().slice(0, 3), [0, 0, 0]);
    addon.startSubWindow();
    assert.deepEqual(await finishSubWindows(), [[-2, 0xffffffff]]);
    addon.registerCreateSubWindowTsfn(createSubWindow); // ProcessInitializer runs before init.
    let lifecycle = addon.init(bindings, owner, { moduleName: 'test', basePath: '/tmp/test' });
    addon.testSurfaceFocus();
    assert.deepEqual(lifecycle.bridgePlugins, [
      { id: 'test.plugin', execution: 'async', requires: ['ability', 'ui-context'] },
    ]);
    assert.throws(() => addon.init(bindings, 'concurrent'), /active session/);
    assert.equal(addon.mainGuard(), -8);
    assert.equal(addon.sync(), 'sync-response');
    assert.equal(await addon.promise(), 'response');
    assert.equal(addon.send(), 0);
    await tick();
    assert.deepEqual(invocations[0], ['test.plugin', 'echo', 'std.string', 'std.string', 'request', 15000]);
    assert.deepEqual(addon.stats().slice(0, 3), [1, 1, 0]);
    lifecycle.environmentCallback.onMemoryLevel(1);
    lifecycle.environmentCallback.onConfigurationUpdated({ language: 'zh-CN' });
    assert.equal(addon.stats()[3], 2);
    addon.testPoll();
    lifecycle = await testSubWindows(lifecycle);
    // Session recreation reset the configuration snapshot used by this test.
    lifecycle.environmentCallback.onConfigurationUpdated({ language: 'zh-CN' });
    addon.snapshots();
    addon.testApp();
    addon.disposeBridge(owner);
    owner = 'step-app';
    addon.init(bindings, owner, { basePath: '/tmp/test' });
    addon.testStepApp();
    addon.disposeBridge(owner);
    owner = 'after-step';
    addon.init(bindings, owner, { basePath: '/tmp/test' });
    addon.worker();
    for (let i = 0; i < 100 && addon.stats()[4] === 123; i++) await tick();
    addon.joinWorker();
    assert.equal(addon.stats()[4], 0);
    const beforeTimeout = addon.stats();
    addon.worker(15);
    // Hold the JS thread while the worker deadline expires, then free its borrowed context.
    Atomics.wait(new Int32Array(new SharedArrayBuffer(4)), 0, 0, 60);
    addon.joinWorker();
    assert.equal(addon.stats()[4], -6);
    await tick();
    assert.equal(addon.stats()[1], beforeTimeout[1]);
    assert.equal(addon.stats()[5], beforeTimeout[5]);
    addon.disposeBridge('stale');
    assert.equal(addon.sync(), 'sync-response');
    // A live pending Promise is cancelled once; its eventual resolution must be harmless.
    bindings.bridgeInvoke = () => new Promise((resolve) => { resolvePending = resolve; });
    addon.disposeBridge(owner);
    owner = 'pending';
    addon.init(bindings, owner);
    addon.send();
    await tick();
    assert.equal(typeof resolvePending, 'function');
    addon.disposeBridge(owner);
    const afterCancel = addon.stats();
    assert.equal(afterCancel[2], 1);
    resolvePending('late');
    await tick();
    assert.deepEqual(addon.stats(), afterCancel);
    // Abort a queued request, then initialize a new owner before its TSFN drain runs.
    owner = 'queued';
    addon.init(bindings, owner);
    addon.send();
    addon.disposeBridge(owner);
    owner = 'replacement';
    addon.init(bindings, owner);
    await tick();
    assert.equal(addon.stats()[2], 2);
    assert.equal(addon.stats()[0], addon.stats()[1] - 1); // worker owns its borrowed builder
    addon.disposeBridge(owner);
    assert.equal(addon.send(), -2);
    for (let i = 0; i < 25; i++) {
      owner = `restart-${i}`;
      addon.init(bindings, owner, { basePath: '/tmp/test' });
      addon.testApp();
      addon.disposeBridge(owner);
    }
    console.log('C transport: ABI, ownership, reentrant lifecycle, snapshots, backpressure, worker timeout, multi-window creation/events and session cancellation passed');
  } finally {
    addon.disposeBridge(owner);
  }
})().catch((error) => { console.error(error); process.exitCode = 1; });
