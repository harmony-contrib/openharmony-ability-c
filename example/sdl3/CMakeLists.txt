# SPDX-License-Identifier: MIT OR Apache-2.0
cmake_minimum_required(VERSION 3.18)
include(cmake/SDL3.cmake)
ohos_find_library(OHOS_NATIVE_BUFFER_LIB native_buffer)
add_library(sdl3_example SHARED src/main.c src/scene.c src/native_presenter.c)
target_link_libraries(sdl3_example PRIVATE openharmony::ability SDL3::SDL3-static
    ${OHOS_NATIVE_BUFFER_LIB})
target_compile_options(sdl3_example PRIVATE -Wall -Wextra -Werror
    -Wno-unused-command-line-argument)
set_target_properties(sdl3_example PROPERTIES C_VISIBILITY_PRESET hidden)
# Each ability module owns its SDL state, including its main/event thread.
target_link_options(sdl3_example PRIVATE -Wl,--exclude-libs,ALL)
