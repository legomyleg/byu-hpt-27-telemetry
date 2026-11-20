cmake_minimum_required(VERSION 3.20)
project(byu-hpt-27-telemetry VERSION 0.1 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

include(FetchContent)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.5.3
)

FetchContent_MakeAvailable(doctest)

FetchContent_Declare(
    CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG v2.7.2
)

FetchContent_MakeAvailable(CLI11)

set_target_properties(doctest_with_main PROPERTIES
    EXPORT_COMPILE_COMMANDS OFF)

add_executable(hpt_ground
    src/main.cpp
)

target_include_directories(hpt_ground PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hpt_ground PRIVATE
    CLI11::CLI11
)

add_executable(hpt_tests
    tests/test_main.cpp
    src/data/sensor_check.cpp
)
target_include_directories(hpt_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)


target_link_libraries(hpt_tests PRIVATE
    doctest::doctest
)

add_test(NAME hpt_tests COMMAND hpt_tests)
