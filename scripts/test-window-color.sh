#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
set -euo pipefail
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
source "$ROOT_DIR/scripts/sdk.sh"
SDK_NATIVE="$(find_ohos_native_sdk)"
TEST_DIR="$(mktemp -d "${TMPDIR:-/tmp}/oh-window-color.XXXXXX")"
trap 'rm -rf "$TEST_DIR"' EXIT
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-omit-frame-pointer -I "$ROOT_DIR/ability/include" -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/window_color.c" "$ROOT_DIR/ability/src/window_color.c" -o "$TEST_DIR/test"
"$TEST_DIR/test"
