cmake_minimum_required(VERSION 4.0.0)

project(cgfs C)

add_subdirectory(third_party/raylib)

add_executable(cgfs src/main.c src/canvas.c src/rt.c src/vec.c)

target_compile_features(cgfs PRIVATE c_std_23)
set_target_properties(cgfs PROPERTIES
    C_EXTENSIONS OFF
)
target_compile_options(cgfs PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(cgfs PRIVATE raylib)