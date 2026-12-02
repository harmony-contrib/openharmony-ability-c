#!/usr/bin/env bash
# SPDX-License-Identifier: MIT OR Apache-2.0
# Build the standalone C library and demo. Installation requires an explicit destination.
set -euo pipefail
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
source "$SCRIPT_DIR/sdk.sh"
ARCH=arm64-v8a
BUILD_DIR=""
INSTALL_DIR=""
EXAMPLE=demo_native
SDL_SOURCE=""
PLUGIN_SELECTION=""
PLUGIN_SELECTION_SET=0
CAPABILITIES=ON
for arg in "$@"; do
  case "$arg" in
    --arch=*) ARCH="${arg#--arch=}" ;;
    --build-dir=*) BUILD_DIR="${arg#--build-dir=}" ;;
    --install-dir=*) INSTALL_DIR="${arg#--install-dir=}" ;;
    --example=*) EXAMPLE="${arg#--example=}" ;;
    --sdl-source=*) SDL_SOURCE="${arg#--sdl-source=}" ;;
    --plugins=*) PLUGIN_SELECTION="${arg#--plugins=}"; PLUGIN_SELECTION_SET=1 ;;
    --minimal) CAPABILITIES=OFF ;;
    *) echo "Unknown argument: $arg" >&2; exit 1 ;;
  esac
done
case "$ARCH" in arm64-v8a|armeabi-v7a|x86_64) ;; *) echo "Unsupported ABI: $ARCH" >&2; exit 1 ;; esac
case "$EXAMPLE" in
  demo_native) EXAMPLE_OPTIONS=(-DOH_ABILITY_BUILD_EXAMPLE=ON -DOH_ABILITY_BUILD_SDL3_EXAMPLE=OFF); MODULE=demo_native ;;
  sdl3) EXAMPLE_OPTIONS=(-DOH_ABILITY_BUILD_EXAMPLE=OFF -DOH_ABILITY_BUILD_SDL3_EXAMPLE=ON); MODULE=sdl3_example ;;
  sdl3-ohos) EXAMPLE_OPTIONS=(-DOHOS_COMPATIBLE_SDK_VERSION=16.0.0); MODULE=entry ;;
  plugins) EXAMPLE_OPTIONS=(); MODULE=entry ;;
  *) echo "Unsupported example: $EXAMPLE (use demo_native, sdl3, sdl3-ohos or plugins)" >&2; exit 1 ;;
esac
CMAKE_OPTIONS=("-DOH_ABILITY_ENABLE_IME=$CAPABILITIES" "-DOH_ABILITY_ENABLE_DISPLAY=$CAPABILITIES"
  "-DOH_ABILITY_PLUGIN_NODE=$CAPABILITIES")
if [[ "$EXAMPLE" == demo_native ]]; then
  for plugin in WEBVIEW RESOURCE PERMISSION FILES URL APP_CONTROL WINDOW; do
    CMAKE_OPTIONS+=("-DOH_ABILITY_PLUGIN_$plugin=$CAPABILITIES")
  done
fi
if [[ "$EXAMPLE" == plugins ]]; then
  if [[ "$PLUGIN_SELECTION_SET" == 1 ]]; then
    EXAMPLE_OPTIONS+=("-DABILITY_EXAMPLE_PLUGINS=${PLUGIN_SELECTION//,/;}")
  elif [[ "$CAPABILITIES" == OFF ]]; then
    EXAMPLE_OPTIONS+=("-DABILITY_EXAMPLE_PLUGINS=")
  fi
elif [[ "$PLUGIN_SELECTION_SET" == 1 ]]; then
  echo "--plugins is supported by --example=plugins" >&2; exit 1
fi
if [[ -n "$SDL_SOURCE" ]]; then
  if [[ "$EXAMPLE" == sdl3-ohos ]]; then EXAMPLE_OPTIONS+=("-DFETCHCONTENT_SOURCE_DIR_SDL_OHOS=$SDL_SOURCE");
  else EXAMPLE_OPTIONS+=("-DFETCHCONTENT_SOURCE_DIR_SDL3=$SDL_SOURCE"); fi
fi
DEFAULT_BUILD_DIR="$PROJECT_DIR/build/$ARCH"
if [[ "$EXAMPLE" != demo_native ]]; then DEFAULT_BUILD_DIR="$DEFAULT_BUILD_DIR/$EXAMPLE"; fi
BUILD_DIR="${BUILD_DIR:-$DEFAULT_BUILD_DIR}"
SDK_NATIVE="$(find_ohos_native_sdk)"
if [[ -x "$SDK_NATIVE/build-tools/cmake/bin/cmake" ]]; then
  CMAKE="$SDK_NATIVE/build-tools/cmake/bin/cmake"
  export PATH="$SDK_NATIVE/build-tools/cmake/bin:$PATH"
else
  CMAKE="$(command -v cmake)"
fi
SOURCE_DIR="$PROJECT_DIR"
if [[ "$EXAMPLE" == sdl3-ohos || "$EXAMPLE" == plugins ]]; then SOURCE_DIR="$PROJECT_DIR/example/$EXAMPLE/entry/src/main/cpp"; fi
"$CMAKE" -S "$SOURCE_DIR" -B "$BUILD_DIR" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$SDK_NATIVE/build/cmake/ohos.toolchain.cmake" \
  -DOHOS_ARCH="$ARCH" -DCMAKE_BUILD_TYPE=Debug ${EXAMPLE_OPTIONS[@]+"${EXAMPLE_OPTIONS[@]}"} "${CMAKE_OPTIONS[@]}"
"$CMAKE" --build "$BUILD_DIR" --parallel
LIBRARY="$BUILD_DIR/example/$EXAMPLE/lib$MODULE.so"
if [[ "$EXAMPLE" == sdl3-ohos || "$EXAMPLE" == plugins ]]; then LIBRARY="$BUILD_DIR/lib$MODULE.so"; fi
echo "Built: $LIBRARY"
if [[ -n "$INSTALL_DIR" ]]; then
  test -f "$LIBRARY"
  mkdir -p "$INSTALL_DIR"
  cp "$LIBRARY" "$INSTALL_DIR/lib$MODULE.so"
  echo "Installed: $INSTALL_DIR/lib$MODULE.so"
fi
