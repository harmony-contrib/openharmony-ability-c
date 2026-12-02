// SPDX-License-Identifier: MIT OR Apache-2.0
const addon = require(process.argv[2]);
addon.registerCreateSubWindowTsfn(() => Promise.resolve(1));
addon.init({
  bridgeInvoke: () => Promise.resolve('ok'),
  bridgeInvokeSync: () => 'ok',
  bridgeDispatch() {},
}, 'cleanup-owner', { moduleName: 'cleanup', basePath: '/tmp/test' });
// Deliberately keep the session active, but allow natural environment teardown.
addon.unrefForCleanup();
