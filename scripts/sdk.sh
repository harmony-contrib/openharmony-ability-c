#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
# Shared SDK discovery; sourced by build and test entry points.
find_ohos_native_sdk() {
  local candidate=""
  if [[ -n "${OHOS_SDK_NATIVE:-}" ]]; then
    candidate="$OHOS_SDK_NATIVE"
  elif [[ -n "${OHOS_SDK:-}" ]]; then
    candidate="$OHOS_SDK/native"
    if [[ -f "$OHOS_SDK/build/cmake/ohos.toolchain.cmake" ]]; then candidate="$OHOS_SDK"; fi
  elif [[ -n "${DEVECO_STUDIO_HOME:-}" ]]; then
    candidate="$DEVECO_STUDIO_HOME/sdk/default/openharmony/native"
  else
    candidate="$(for path in "$HOME"/.meat/ide/DevEco-Studio-*.app/Contents/sdk/default/openharmony/native; do
      if [[ -f "$path/build/cmake/ohos.toolchain.cmake" ]]; then printf '%s\n' "$path"; fi
    done | sort -V | tail -1)"
  fi
  if [[ -z "$candidate" || ! -f "$candidate/build/cmake/ohos.toolchain.cmake" ]]; then
    echo 'OpenHarmony native SDK not found; set OHOS_SDK_NATIVE=/path/to/native.' >&2
    return 1
  fi
  printf '%s\n' "$candidate"
}
