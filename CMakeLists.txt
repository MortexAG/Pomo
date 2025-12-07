cmake_minimum_required(VERSION 3.10)
project(PomodoroTimer)

set(CMAKE_CXX_STANDARD 17)

# Source files
set(SOURCE_FILES
    src/main.cpp
    src/timer.cpp
)

# Include directories
include_directories(src)

# Output executable in build/bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add executable
add_executable(pomo ${SOURCE_FILES})

# SDL2 and SDL2_ttf flags via sdl2-config
execute_process(
    COMMAND sdl2-config --cflags
    OUTPUT_VARIABLE SDL2_CFLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
    COMMAND sdl2-config --libs
    OUTPUT_VARIABLE SDL2_LIBS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

include_directories(${SDL2_CFLAGS})
target_link_libraries(pomo ${SDL2_LIBS} SDL2_ttf)

# Copy assets after build
add_custom_command(TARGET pomo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/src/assets ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets
)

