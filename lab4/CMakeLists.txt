cmake_minimum_required(VERSION 3.20)

project(Lab4Sorting CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable gcov/llvm-cov instrumentation" OFF)

add_library(lab4_sorting src/model/Student.cpp)
target_include_directories(lab4_sorting PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(lab4_cli cli/main.cpp)
target_link_libraries(lab4_cli PRIVATE lab4_sorting)

include(CTest)
if(BUILD_TESTING)
    find_package(Catch2 3 REQUIRED)
    add_executable(lab4_tests tests/sorting_test.cpp tests/student_test.cpp)
    target_link_libraries(lab4_tests PRIVATE lab4_sorting Catch2::Catch2WithMain)
    include(Catch)
    catch_discover_tests(lab4_tests)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(lab4_sorting PRIVATE --coverage -O0 -g)
    target_link_options(lab4_sorting PUBLIC --coverage)
    if(BUILD_TESTING)
        target_compile_options(lab4_tests PRIVATE --coverage -O0 -g)
    endif()
endif()
