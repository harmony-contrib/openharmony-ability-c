# SPDX-License-Identifier: MIT OR Apache-2.0
# Use the official, unmodified stable release. Only this optional example fetches SDL.
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
foreach(feature TESTS TEST_LIBRARY EXAMPLES AUDIO GPU JOYSTICK HAPTIC HIDAPI SENSOR
                CAMERA POWER RENDER_GPU RENDER_VULKAN RENDER_METAL OPENGL OPENGLES
                VULKAN METAL X11 WAYLAND KMSDRM OFFSCREEN COCOA DBUS IBUS LIBUDEV LIBURING)
    set(SDL_${feature} OFF CACHE BOOL "" FORCE)
endforeach()
set(SDL_DUMMYVIDEO ON CACHE BOOL "" FORCE)
# OHOS is a generic POSIX target in stable SDL; no desktop display server is needed.
set(SDL_UNIX_CONSOLE_BUILD ON CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.18/SDL3-3.4.18.tar.gz
    URL_HASH SHA256=9c75cf16330322c217dedd2e0609f1124f1b54b8633e763467b4684d0f4334a3)
FetchContent_MakeAvailable(SDL3)
get_directory_property(sdl_version DIRECTORY "${sdl3_SOURCE_DIR}" DEFINITION SDL3_VERSION)
if(NOT sdl_version STREQUAL "3.4.18")
    message(FATAL_ERROR "This example requires official SDL 3.4.18 (got ${sdl_version})")
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "OHOS")
    # Backport the effect of upstream's OpenHarmony pthread-cancellation guard to
    # stable SDL, without editing downloaded source or supplying a libc stub.
    set_source_files_properties("${sdl3_SOURCE_DIR}/src/thread/pthread/SDL_systhread.c"
        DIRECTORY "${sdl3_SOURCE_DIR}" PROPERTIES
        COMPILE_OPTIONS "-include;${CMAKE_CURRENT_LIST_DIR}/ohos_pthread_compat.h")
endif()
