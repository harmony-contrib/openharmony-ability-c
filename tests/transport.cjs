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
(async () => {
  try {
    assert.equal(addon.send(), -2);
    assert.deepEqual(addon.stats().slice(0, 3), [0, 0, 0]);
    const lifecycle = addon.init(bindings, owner, { moduleName: 'test', basePath: '/tmp/test' });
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
    addon.snapshots();
    addon.testApp();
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
    console.log('C transport: ABI, ownership, reentrant lifecycle, snapshots, backpressure, worker timeout and session cancellation passed');
  } finally {
    addon.disposeBridge(owner);
  }
})().catch((error) => { console.error(error); process.exitCode = 1; });
