#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
set -euo pipefail
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
source "$ROOT_DIR/scripts/sdk.sh"
SDK_NATIVE="$(find_ohos_native_sdk)"
TEST_DIR="$(mktemp -d "${TMPDIR:-/tmp}/oh-ability-plugin-tests.XXXXXX")"
trap 'rm -rf "$TEST_DIR"' EXIT
python3 "$ROOT_DIR/tools/generate-plugin-tests.py" "$TEST_DIR"
INCLUDES=(-I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/ability/src" -I "$ROOT_DIR/plugins/contract/include" -I "$ROOT_DIR/plugins/contract/src")
SOURCES=("$ROOT_DIR/plugins/contract/src/codec.c" "$ROOT_DIR/plugins/contract/src/call.c")
for plugin in "$ROOT_DIR"/plugins/*; do
  [[ -d "$plugin" ]] || continue
  [[ $(basename "$plugin") == contract ]] && continue
  INCLUDES+=(-I "$plugin/include")
  SOURCES+=("$plugin/src/plugin.c")
done
# Controller/engine helpers are real; no schemes are installed in this host ABI test.
SOURCES+=("$ROOT_DIR/plugins/webview/src/native.c" "$ROOT_DIR/plugins/deep-link/src/native.c" "$ROOT_DIR/plugins/resource/src/native.c")
CC_BIN="${CC:-clang}"
# Resolve version-manager shims before injecting ASan (Volta strips DYLD_*).
NODE_BIN="$(node -p 'process.execPath')"
"$CC_BIN" -x c++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only "${INCLUDES[@]}" -idirafter "$SDK_NATIVE/sysroot/usr/include" "$TEST_DIR/headers.cpp"
FLAGS=()
if [[ "${1:-}" == --asan ]]; then FLAGS+=(-fsanitize=address -fno-omit-frame-pointer); fi
if [[ "$(uname -s)" == Darwin ]]; then FLAGS+=(-undefined dynamic_lookup); fi
"$CC_BIN" -std=c99 -Wall -Wextra -Werror -shared -fPIC -pthread -DOH_ABILITY_PLUGIN_TESTS ${FLAGS[@]+"${FLAGS[@]}"} "${INCLUDES[@]}" \
  -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/host.c" "$TEST_DIR/plugin_cases.c" "$ROOT_DIR/tests/plugin_stubs.c" \
  "$ROOT_DIR/ability/src/drag.c" "$ROOT_DIR/ability/src/accessibility_provider.c" \
  "$ROOT_DIR/ability/src/secrets.c" "$ROOT_DIR/ability/src/audio.c" \
  "$ROOT_DIR/ability/src/state.c" "$ROOT_DIR/ability/src/module.c" "$ROOT_DIR/ability/src/lifecycle.c" \
  "$ROOT_DIR/ability/src/registry.c" "$ROOT_DIR/ability/src/bridge.c" "$ROOT_DIR/ability/src/event.c" "$ROOT_DIR/ability/src/configuration.c" \
  "${SOURCES[@]}" -lm -o "$TEST_DIR/plugins.node"
if [[ "${1:-}" == --asan && "$(uname -s)" == Darwin ]]; then
  ASAN_RUNTIME="$($CC_BIN -print-file-name=libclang_rt.asan_osx_dynamic.dylib)"
  DYLD_INSERT_LIBRARIES="$ASAN_RUNTIME" ASAN_OPTIONS=detect_leaks=0 "$NODE_BIN" "$ROOT_DIR/tests/plugins.cjs" "$TEST_DIR/plugins.node" "$TEST_DIR/plugins.json"
  OH_ABILITY_TEST_NATIVE=1 DYLD_INSERT_LIBRARIES="$ASAN_RUNTIME" ASAN_OPTIONS=detect_leaks=0 "$NODE_BIN" "$ROOT_DIR/tests/plugin-native.cjs" "$TEST_DIR/plugins.node"
else
  "$NODE_BIN" "$ROOT_DIR/tests/plugins.cjs" "$TEST_DIR/plugins.node" "$TEST_DIR/plugins.json"
  OH_ABILITY_TEST_NATIVE=1 "$NODE_BIN" "$ROOT_DIR/tests/plugin-native.cjs" "$TEST_DIR/plugins.node"
fi
