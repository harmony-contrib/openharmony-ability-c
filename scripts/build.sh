#!/usr/bin/env bash
# Build the standalone C library and demo. Installation requires an explicit destination.
set -euo pipefail
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
source "$SCRIPT_DIR/sdk.sh"
ARCH=arm64-v8a
BUILD_DIR=""
INSTALL_DIR=""
CMAKE_OPTIONS=(-DOH_ABILITY_ENABLE_IME=ON -DOH_ABILITY_ENABLE_DISPLAY=ON
  -DOH_ABILITY_PLUGIN_NODE=ON -DOH_ABILITY_PLUGIN_WEBVIEW=ON
  -DOH_ABILITY_PLUGIN_RESOURCE=ON -DOH_ABILITY_PLUGIN_PERMISSION=ON
  -DOH_ABILITY_PLUGIN_FILES=ON -DOH_ABILITY_PLUGIN_URL=ON)
for arg in "$@"; do
  case "$arg" in
    --arch=*) ARCH="${arg#--arch=}" ;;
    --build-dir=*) BUILD_DIR="${arg#--build-dir=}" ;;
    --install-dir=*) INSTALL_DIR="${arg#--install-dir=}" ;;
    --minimal)
      CMAKE_OPTIONS=(-DOH_ABILITY_ENABLE_IME=OFF -DOH_ABILITY_ENABLE_DISPLAY=OFF
        -DOH_ABILITY_PLUGIN_NODE=OFF -DOH_ABILITY_PLUGIN_WEBVIEW=OFF
        -DOH_ABILITY_PLUGIN_RESOURCE=OFF -DOH_ABILITY_PLUGIN_PERMISSION=OFF
        -DOH_ABILITY_PLUGIN_FILES=OFF -DOH_ABILITY_PLUGIN_URL=OFF) ;;
    *) echo "Unknown argument: $arg" >&2; exit 1 ;;
  esac
done
case "$ARCH" in arm64-v8a|armeabi-v7a|x86_64) ;; *) echo "Unsupported ABI: $ARCH" >&2; exit 1 ;; esac
BUILD_DIR="${BUILD_DIR:-$PROJECT_DIR/build/$ARCH}"
SDK_NATIVE="$(find_ohos_native_sdk)"
if [[ -x "$SDK_NATIVE/build-tools/cmake/bin/cmake" ]]; then
  CMAKE="$SDK_NATIVE/build-tools/cmake/bin/cmake"
  export PATH="$SDK_NATIVE/build-tools/cmake/bin:$PATH"
else
  CMAKE="$(command -v cmake)"
fi
"$CMAKE" -S "$PROJECT_DIR" -B "$BUILD_DIR" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$SDK_NATIVE/build/cmake/ohos.toolchain.cmake" \
  -DOHOS_ARCH="$ARCH" -DCMAKE_BUILD_TYPE=Debug -DOH_ABILITY_BUILD_EXAMPLE=ON "${CMAKE_OPTIONS[@]}"
"$CMAKE" --build "$BUILD_DIR" --parallel
LIBRARY="$BUILD_DIR/example/demo_native/libdemo_native.so"
echo "Built: $LIBRARY"
if [[ -n "$INSTALL_DIR" ]]; then
  test -f "$LIBRARY"
  mkdir -p "$INSTALL_DIR"
  cp "$LIBRARY" "$INSTALL_DIR/libdemo_native.so"
  echo "Installed: $INSTALL_DIR/libdemo_native.so"
fi
