cmake_minimum_required(VERSION 3.15)
project(cpp_pathfinder CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(graph src/graph.cpp)

add_executable(pathfinder src/main.cpp)
target_link_libraries(pathfinder graph)

add_executable(test_graph tests/test_graph.cpp)
target_link_libraries(test_graph graph)

enable_testing()
add_test(NAME GraphTests COMMAND test_graph)
