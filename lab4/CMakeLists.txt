cmake_minimum_required(VERSION 3.20)

project(Lab4SortingAndGraph CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable gcov/llvm-cov instrumentation" OFF)

add_library(lab4_sorts
    sorts/src/Student.cpp
    sorts/src/GnomeSort.tpp
    sorts/src/PigeonholeSort.tpp
)
target_include_directories(lab4_sorts PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/sorts/include")

add_library(lab4_graph INTERFACE)
target_include_directories(lab4_graph INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/graph/include")

add_executable(sorts_cli sorts/cli/main.cpp)
target_link_libraries(sorts_cli PRIVATE lab4_sorts)

add_executable(graph_cli graph/cli/main.cpp)
target_link_libraries(graph_cli PRIVATE lab4_graph)

include(CTest)
if(BUILD_TESTING)
    find_package(Catch2 3 REQUIRED)
    add_executable(lab4_tests tests/sorting_test.cpp tests/student_test.cpp tests/graph_test.cpp)
    target_link_libraries(lab4_tests PRIVATE lab4_sorts lab4_graph Catch2::Catch2WithMain)
    include(Catch)
    catch_discover_tests(lab4_tests)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(lab4_sorts PRIVATE --coverage -O0 -g)
    target_link_options(lab4_sorts PUBLIC --coverage)
    target_link_options(lab4_graph INTERFACE --coverage)
    target_compile_options(sorts_cli PRIVATE --coverage -O0 -g)
    target_compile_options(graph_cli PRIVATE --coverage -O0 -g)
    if(BUILD_TESTING)
        target_compile_options(lab4_tests PRIVATE --coverage -O0 -g)
    endif()
endif()
