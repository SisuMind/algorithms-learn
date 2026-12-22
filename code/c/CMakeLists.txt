cmake_minimum_required(VERSION 3.20)
project(algods_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(algods STATIC
  src/ds/linked_list.c
  src/ds/stack.c
  src/ds/struct.c
  src/ds/queue.c
  src/ds/heap.c
  src/ds/tree.c
  src/ds/graph.c
  src/algo/sorting.c
  src/algo/quicksort.c
  src/algo/searching.c
  src/algo/dfs.c
  src/algo/bfs.c
  src/algo/recursion.c
  src/algo/dp.c
)
target_include_directories(algods PUBLIC include)

enable_testing()

add_executable(test_stack tests/test_stack.c)
target_link_libraries(test_stack PRIVATE algods)
add_test(NAME stack COMMAND test_stack)

add_executable(test_linked_list tests/test_linked_list.c)
target_link_libraries(test_linked_list PRIVATE algods)
add_test(NAME linked_list COMMAND test_linked_list)

add_executable(test_struct tests/test_struct.c)
target_link_libraries(test_struct PRIVATE algods)
add_test(NAME struct COMMAND test_struct)

add_executable(test_queue tests/test_queue.c)
target_link_libraries(test_queue PRIVATE algods)
add_test(NAME queue COMMAND test_queue)

add_executable(test_heap tests/test_heap.c)
target_link_libraries(test_heap PRIVATE algods)
add_test(NAME heap COMMAND test_heap)

add_executable(test_tree tests/test_tree.c)
target_link_libraries(test_tree PRIVATE algods)
add_test(NAME tree COMMAND test_tree)

add_executable(test_graph tests/test_graph.c)
target_link_libraries(test_graph PRIVATE algods)
add_test(NAME graph COMMAND test_graph)

add_executable(test_sorting tests/test_sorting.c)
target_link_libraries(test_sorting PRIVATE algods)
add_test(NAME sorting COMMAND test_sorting)

add_executable(test_quicksort tests/test_quicksort.c)
target_link_libraries(test_quicksort PRIVATE algods)
add_test(NAME quicksort COMMAND test_quicksort)

add_executable(test_searching tests/test_searching.c)
target_link_libraries(test_searching PRIVATE algods)
add_test(NAME searching COMMAND test_searching)

add_executable(test_dfs tests/test_dfs.c)
target_link_libraries(test_dfs PRIVATE algods)
add_test(NAME dfs COMMAND test_dfs)

add_executable(test_bfs tests/test_bfs.c)
target_link_libraries(test_bfs PRIVATE algods)
add_test(NAME bfs COMMAND test_bfs)

add_executable(test_recursion tests/test_recursion.c)
target_link_libraries(test_recursion PRIVATE algods)
add_test(NAME recursion COMMAND test_recursion)

add_executable(test_dp tests/test_dp.c)
target_link_libraries(test_dp PRIVATE algods)
add_test(NAME dp COMMAND test_dp)
