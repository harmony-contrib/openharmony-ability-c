#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
set -euo pipefail
ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
TEST_DIR="$(mktemp -d "${TMPDIR:-/tmp}/oh-video-tests.XXXXXX")"
trap 'rm -rf "$TEST_DIR"' EXIT
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer \
  -I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/ability/src" \
  "$ROOT_DIR/tests/video_pixels.c" "$ROOT_DIR/ability/src/video_pixels.c" -lm -pthread -o "$TEST_DIR/video-pixels"
"$TEST_DIR/video-pixels"
source "$ROOT_DIR/scripts/sdk.sh"
SDK_NATIVE="$(find_ohos_native_sdk)"
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer \
  -I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/ability/src" -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/video_native.c" "$ROOT_DIR/ability/src/video.c" "$ROOT_DIR/ability/src/video_pixels.c" -lm -pthread -o "$TEST_DIR/video-native"
"$TEST_DIR/video-native"
"${CC:-clang}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer \
  -I "$ROOT_DIR/ability/include" -I "$ROOT_DIR/ability/src" -idirafter "$SDK_NATIVE/sysroot/usr/include" \
  "$ROOT_DIR/tests/video_gl_import.c" "$ROOT_DIR/ability/src/video_gl_import.c" -lm -pthread -o "$TEST_DIR/video-gl-import"
"$TEST_DIR/video-gl-import"
