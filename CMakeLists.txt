cmake_minimum_required(VERSION 4.2)
project(sdl_blend2d)

set(CMAKE_CXX_STANDARD 26)

add_subdirectory(3rdparty/SDL)
add_subdirectory(3rdparty/blend2d)

add_executable(sdl_blend2d WIN32 src/main.cpp)
target_link_libraries(sdl_blend2d PRIVATE SDL3::SDL3 blend2d::blend2d)

if (WIN32)
    add_custom_command(TARGET sdl_blend2d POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:sdl_blend2d>
    )

    add_custom_command(TARGET sdl_blend2d POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:blend2d::blend2d>
            $<TARGET_FILE_DIR:sdl_blend2d>
    )
endif ()