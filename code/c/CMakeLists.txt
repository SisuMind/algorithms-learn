cmake_minimum_required(VERSION 3.20)
project(algods_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(algods STATIC src/ds/stack.c)
target_include_directories(algods PUBLIC include)

enable_testing()

add_executable(test_stack tests/test_stack.c)
target_link_libraries(test_stack PRIVATE algods)
add_test(NAME stack COMMAND test_stack)
