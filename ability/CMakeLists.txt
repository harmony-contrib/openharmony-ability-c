# SPDX-License-Identifier: MIT OR Apache-2.0
# Pure C framework library: implements the @ohos-rs/ability native module
# contract and the SDL-style application model for business C code.
#
# Capability switches (compile-time, like cargo features / SDL subsystems):
#   -DOH_ABILITY_ENABLE_IME=OFF     disable IME support (no ohinputmethod link)
#   -DOH_ABILITY_ENABLE_DISPLAY=OFF disable display density queries (no native_display_manager link)
#   -DOH_ABILITY_PLUGIN_NODE=OFF    disable the built-in ohos.node surface plugin
# Disabled capabilities keep their API declarations out of oh_ability.h and return
# OH_ABILITY_ERROR_NOT_READY from the corresponding accessors.
option(OH_ABILITY_ENABLE_IME "Enable IME support (links ohinputmethod)" ON)
option(OH_ABILITY_ENABLE_DISPLAY "Enable display density queries (links native_display_manager)" ON)
option(OH_ABILITY_PLUGIN_NODE "Enable the built-in ohos.node surface plugin" ON)
option(OH_ABILITY_ENABLE_VIDEO "Enable AVPlayer video frame consumers (API 20+)" OFF)
option(OH_ABILITY_ENABLE_CAMERA "Enable NDK Camera preview/photo and external textures" OFF)

set(OH_ABILITY_SOURCES
    src/state.c
    src/module.c
    src/lifecycle.c
    src/event.c
    src/bridge.c
    src/registry.c
    src/xcomponent.c
    src/focus.c
    src/drag.c
    src/accessibility_provider.c
    src/secrets.c
    src/audio.c
    src/configuration.c
    src/device.c
    src/window_color.c
)
if(OH_ABILITY_ENABLE_VIDEO)
    list(APPEND OH_ABILITY_SOURCES src/video.c src/video_pixels.c src/video_gl.c src/video_gl_import.c)
endif()
if(OH_ABILITY_ENABLE_CAMERA)
    list(APPEND OH_ABILITY_SOURCES src/camera.c)
endif()
if(OH_ABILITY_ENABLE_IME)
    list(APPEND OH_ABILITY_SOURCES src/ime.c)
endif()
if(OH_ABILITY_PLUGIN_NODE)
    list(APPEND OH_ABILITY_SOURCES src/node.c)
endif()

add_library(oh_ability STATIC ${OH_ABILITY_SOURCES})
set_target_properties(oh_ability PROPERTIES C_VISIBILITY_PRESET hidden POSITION_INDEPENDENT_CODE ON)

target_include_directories(oh_ability PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# -Wno-unused-command-line-argument: the OHOS toolchain passes --gcc-toolchain to clang, which
# rejects it as unused for C compilation on some SDK versions; combined with -Werror it fails.
target_compile_options(oh_ability PRIVATE -Wall -Wextra -Werror -Wno-unused-command-line-argument)

# The capability macros are PUBLIC: consumers include <oh_ability.h>, whose declarations are
# gated on them.
target_compile_definitions(oh_ability PUBLIC
    $<$<BOOL:${OH_ABILITY_ENABLE_IME}>:OH_ABILITY_ENABLE_IME>
    $<$<BOOL:${OH_ABILITY_ENABLE_DISPLAY}>:OH_ABILITY_ENABLE_DISPLAY>
    $<$<BOOL:${OH_ABILITY_PLUGIN_NODE}>:OH_ABILITY_PLUGIN_NODE>
)

# Required platform dependencies belong to the framework target, including for consumers.
ohos_find_library(OHOS_HILOG_LIB hilog_ndk)
ohos_find_library(OHOS_ACE_NAPI_LIB ace_napi)
ohos_find_library(OHOS_ACE_NDK_LIB ace_ndk)
ohos_find_library(OHOS_NATIVE_WINDOW_LIB native_window)
target_link_libraries(oh_ability PUBLIC ${OHOS_HILOG_LIB} ${OHOS_ACE_NAPI_LIB}
    ${OHOS_ACE_NDK_LIB} ${OHOS_NATIVE_WINDOW_LIB} ${CMAKE_DL_LIBS})

if(OH_ABILITY_ENABLE_IME)
    ohos_find_library(OHOS_INPUTMETHOD_LIB ohinputmethod)
    target_link_libraries(oh_ability PUBLIC ${OHOS_INPUTMETHOD_LIB})
endif()

if(OH_ABILITY_ENABLE_DISPLAY)
    ohos_find_library(OHOS_DISPLAY_MANAGER_LIB native_display_manager)
    target_link_libraries(oh_ability PUBLIC ${OHOS_DISPLAY_MANAGER_LIB})
endif()

foreach(native_lib udmf pixelmap asset_ndk ohaudio deviceinfo_ndk ohvibrator ohbattery_info native_window_manager)
    ohos_find_library(OHOS_${native_lib}_LIB ${native_lib})
    target_link_libraries(oh_ability PUBLIC ${OHOS_${native_lib}_LIB})
endforeach()
if(OH_ABILITY_ENABLE_VIDEO)
    target_link_libraries(oh_ability PUBLIC m)
    foreach(video_lib avplayer native_media_core native_media_codecbase native_image native_buffer EGL GLESv3)
        ohos_find_library(OHOS_${video_lib}_LIB ${video_lib})
        target_link_libraries(oh_ability PUBLIC ${OHOS_${video_lib}_LIB})
    endforeach()
endif()
if(OH_ABILITY_ENABLE_CAMERA)
    target_link_libraries(oh_ability PUBLIC m)
    foreach(camera_lib ohcamera ohimage native_image native_buffer EGL GLESv3)
        ohos_find_library(OHOS_${camera_lib}_LIB ${camera_lib})
        target_link_libraries(oh_ability PUBLIC ${OHOS_${camera_lib}_LIB})
    endforeach()
endif()
