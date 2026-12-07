cmake_minimum_required(VERSION 3.20)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(lab4_core STATIC
    src/demo/Book.cpp
    src/graph/GraphExceptions.cpp
)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE)
    target_compile_options(lab4_core PUBLIC --coverage -O0 -g)
    target_link_options(lab4_core PUBLIC --coverage)
endif()

target_include_directories(lab4_core PUBLIC include)

add_executable(lab4_app
    app/ConsoleMenu.cpp
    app/main.cpp
)
target_include_directories(lab4_app PRIVATE app)
target_link_libraries(lab4_app PRIVATE lab4_core)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(lab4_tests
    tests/sorting_test.cpp
    tests/graph_test.cpp
    tests/iterator_test.cpp
)
target_link_libraries(lab4_tests PRIVATE lab4_core GTest::gtest_main)
gtest_discover_tests(lab4_tests)
