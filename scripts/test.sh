#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
# Runs C transport regression tests on the host's real Node N-API runtime.
# OHOS_SDK_NATIVE points at the native SDK directory; no device or package download is needed.
set -euo pipefail
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
source "$ROOT_DIR/scripts/sdk.sh"
SDK_NATIVE="$(find_ohos_native_sdk)"
TEST_DIR="$(mktemp -d "${TMPDIR:-/tmp}/oh-ability-tests.XXXXXX")"
trap 'rm -rf "$TEST_DIR"' EXIT
CC_BIN="${CC:-clang}"
# Resolve version-manager shims before injecting ASan (Volta strips DYLD_*).
NODE_BIN="$(node -p 'process.execPath')"
"$CC_BIN" -x c++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only \
  -I "$ROOT_DIR/ability/include" -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/header.cpp"
SANITIZER_FLAGS=()
if [[ "${1:-}" == --asan ]]; then SANITIZER_FLAGS=(-fsanitize=address -fno-omit-frame-pointer); fi
LINK_FLAGS=()
if [[ "$(uname -s)" == Darwin ]]; then LINK_FLAGS=(-undefined dynamic_lookup); fi
"$CC_BIN" -DOH_ABILITY_NATIVE_TESTS -std=c99 -Wall -Wextra -Werror -shared -fPIC -pthread ${LINK_FLAGS[@]+"${LINK_FLAGS[@]}"} ${SANITIZER_FLAGS[@]+"${SANITIZER_FLAGS[@]}"} \
  -I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/ability/src" \
  -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/host.c" \
  "$ROOT_DIR/tests/focus.c" "$ROOT_DIR/ability/src/focus.c" \
  "$ROOT_DIR/ability/src/drag.c" "$ROOT_DIR/ability/src/accessibility_provider.c" \
  "$ROOT_DIR/ability/src/secrets.c" "$ROOT_DIR/ability/src/audio.c" \
  "$ROOT_DIR/tests/native.c" \
  "$ROOT_DIR/ability/src/state.c" \
  "$ROOT_DIR/ability/src/module.c" \
  "$ROOT_DIR/ability/src/lifecycle.c" \
  "$ROOT_DIR/ability/src/registry.c" \
  "$ROOT_DIR/ability/src/bridge.c" \
  "$ROOT_DIR/ability/src/event.c" \
  "$ROOT_DIR/ability/src/configuration.c" \
  "$ROOT_DIR/ability/src/device.c" \
  -o "$TEST_DIR/transport.node"
if [[ "${1:-}" == --asan && "$(uname -s)" == Darwin ]]; then
  ASAN_RUNTIME="$($CC_BIN -print-file-name=libclang_rt.asan_osx_dynamic.dylib)"
  DYLD_INSERT_LIBRARIES="$ASAN_RUNTIME" OH_ABILITY_TEST_ASAN_RUNTIME="$ASAN_RUNTIME" ASAN_OPTIONS=detect_leaks=0 \
    "$NODE_BIN" "$ROOT_DIR/tests/transport.cjs" "$TEST_DIR/transport.node"
else
  "$NODE_BIN" "$ROOT_DIR/tests/transport.cjs" "$TEST_DIR/transport.node"
fi
