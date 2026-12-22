cmake_minimum_required(VERSION 3.20)
project(algods_cpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

# 纯头文件实现，INTERFACE 库只暴露 include 路径
add_library(algods INTERFACE)
target_include_directories(algods INTERFACE include)

enable_testing()

add_executable(test_stack tests/test_stack.cpp)
target_link_libraries(test_stack PRIVATE algods)
add_test(NAME stack COMMAND test_stack)

add_executable(test_linked_list tests/test_linked_list.cpp)
target_link_libraries(test_linked_list PRIVATE algods)
add_test(NAME linked_list COMMAND test_linked_list)
