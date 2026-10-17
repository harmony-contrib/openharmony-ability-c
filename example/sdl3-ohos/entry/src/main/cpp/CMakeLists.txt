# the minimum version of CMake.
cmake_minimum_required(VERSION 3.20)
project(SDL3Ability LANGUAGES C CXX)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)

add_library(entry SHARED napi_init.cpp)
target_link_libraries(entry PUBLIC libace_napi.z.so)
# Native integration lives in the standard Native C++ template directory.
get_filename_component(ABILITY_C_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../../../../.." ABSOLUTE)
set(OH_ABILITY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_BUILD_SDL3_EXAMPLE OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_ENABLE_IME OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_ENABLE_DISPLAY OFF CACHE BOOL "" FORCE)
set(OH_ABILITY_PLUGIN_NODE OFF CACHE BOOL "" FORCE)
add_subdirectory("${ABILITY_C_ROOT}" "${CMAKE_CURRENT_BINARY_DIR}/ability-c")
include(SDL3.cmake)
set(SDL_OHOS_SAMPLE "primitives" CACHE STRING "Official SDL example to run")
set(samples primitives playback recording camera clipboard locale power asyncio snake)
set(sample_paths
    examples/renderer/02-primitives/primitives.c
    examples/audio/01-simple-playback/simple-playback.c
    test/testaudiorecording.c
    examples/camera/01-read-and-draw/read-and-draw.c
    examples/misc/02-clipboard/clipboard.c
    examples/misc/03-locale/locale.c
    examples/misc/01-power/power.c
    examples/asyncio/01-load-bitmaps/load-bitmaps.c
    examples/demo/01-snake/snake.c)
list(FIND samples "${SDL_OHOS_SAMPLE}" sample_index)
if(sample_index EQUAL -1)
    message(FATAL_ERROR "Unknown SDL_OHOS_SAMPLE=${SDL_OHOS_SAMPLE}; choices: ${samples}")
endif()
list(GET sample_paths ${sample_index} sample_path)
target_sources(entry PRIVATE driver.c embedded_events.c "${sdl_ohos_SOURCE_DIR}/${sample_path}")
target_compile_definitions(entry PRIVATE SDL_MAIN_HANDLED SDL_OHOS_SAMPLE_NAME="${SDL_OHOS_SAMPLE}")
target_link_libraries(entry PRIVATE openharmony::ability SDL3::SDL3-static SDL3::SDL3_test)
target_include_directories(entry PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${SDL_EMBEDDED_SOURCE}/src"
    "${CMAKE_CURRENT_BINARY_DIR}/SDL/include-config-$<LOWER_CASE:$<CONFIG>>/build_config")
set_target_properties(entry PROPERTIES C_VISIBILITY_PRESET hidden)
set(rawfile "${CMAKE_CURRENT_SOURCE_DIR}/../resources/rawfile")
file(MAKE_DIRECTORY "${rawfile}")
foreach(asset sample.png gamepad_front.png speaker.png icon2x.png sample.wav)
    configure_file("${sdl_ohos_SOURCE_DIR}/test/${asset}" "${rawfile}/${asset}" COPYONLY)
endforeach()

option(SDL_OHOS_VERIFY "Run the native integration smoke tests" OFF)
if(SDL_OHOS_VERIFY)
    target_sources(entry PRIVATE smoke.c)
    target_compile_definitions(entry PRIVATE SDL_OHOS_VERIFY)
    target_link_options(entry PRIVATE -Wl,--wrap=SDL_PutAudioStreamData -Wl,--wrap=SDL_GetAudioStreamData
        -Wl,--wrap=SDL_AcquireCameraFrame -Wl,--wrap=SDL_SetClipboardText -Wl,--wrap=SDL_RenderPresent)
endif()
set_source_files_properties(driver.c embedded_events.c PROPERTIES
    COMPILE_OPTIONS "-Wall;-Wextra;-Werror;-Wno-unused-command-line-argument")


target_link_options(entry PRIVATE -Wl,--exclude-libs,ALL)
