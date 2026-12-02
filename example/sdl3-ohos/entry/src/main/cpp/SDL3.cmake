# SPDX-License-Identifier: MIT OR Apache-2.0
include(FetchContent)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(sdl_ohos
    URL https://codeload.github.com/libsdl-org/SDL/tar.gz/7080301cf85a06dc0936ed63b5844b6371e47d2e
    URL_HASH SHA256=80fd0ab64efea456f66f41b2b83c25309783f5000fb014930ef362cf70f969dd)
FetchContent_GetProperties(sdl_ohos)
if(NOT sdl_ohos_POPULATED)
    FetchContent_Populate(sdl_ohos)
endif()
set(SDL_EMBEDDED_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/patched-sdl")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/patch_sdl.py"
    --source "${sdl_ohos_SOURCE_DIR}" --output "${SDL_EMBEDDED_SOURCE}"
    COMMAND_ERROR_IS_FATAL ANY)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/patch_sdl.py")
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
foreach(feature TESTS EXAMPLES JOYSTICK HAPTIC HIDAPI SENSOR OPENGL)
    set(SDL_${feature} OFF CACHE BOOL "" FORCE)
endforeach()
foreach(feature TEST_LIBRARY VIDEO AUDIO CAMERA POWER GPU OPENGLES VULKAN RENDER_GPU RENDER_VULKAN)
    set(SDL_${feature} ON CACHE BOOL "" FORCE)
endforeach()
add_subdirectory("${SDL_EMBEDDED_SOURCE}" "${CMAKE_CURRENT_BINARY_DIR}/SDL")
target_include_directories(SDL3-static PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
