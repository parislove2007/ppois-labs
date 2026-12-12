cmake_minimum_required(VERSION 3.20)
project(extra_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(extra_lab_core STATIC
    src/extra/ExtraExceptions.cpp
)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE)
    target_compile_options(extra_lab_core PUBLIC --coverage -O0 -g)
    target_link_options(extra_lab_core PUBLIC --coverage)
endif()

target_include_directories(extra_lab_core PUBLIC include)

add_executable(extra_lab_app
    app/ConsoleMenu.cpp
    app/main.cpp
)
target_include_directories(extra_lab_app PRIVATE app)
target_link_libraries(extra_lab_app PRIVATE extra_lab_core)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(extra_lab_tests
    tests/fibonacci_heap_test.cpp
    tests/bfs_test.cpp
)
target_link_libraries(extra_lab_tests PRIVATE extra_lab_core GTest::gtest_main)
gtest_discover_tests(extra_lab_tests)
