#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
set -euo pipefail
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
source "$ROOT_DIR/scripts/sdk.sh"
SDK_NATIVE="$(find_ohos_native_sdk)"
TEST_DIR="$(mktemp -d "${TMPDIR:-/tmp}/oh-web-stream-tests.XXXXXX")"
trap 'rm -rf "$TEST_DIR"' EXIT
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer -pthread \
  -I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/plugins/webview/include" -I "$ROOT_DIR/plugins/contract/include" \
  -idirafter "$SDK_NATIVE/sysroot/usr/include" "$ROOT_DIR/tests/webview_stream.c" "$ROOT_DIR/plugins/webview/src/stream.c" -o "$TEST_DIR/stream"
ASAN_OPTIONS=detect_leaks=0 "$TEST_DIR/stream"
