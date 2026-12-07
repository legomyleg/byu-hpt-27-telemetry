# Top-level build for the ground-station side of the project.
#
# CMake doesn't compile anything itself. It generates build files (Makefiles
# here) describing how to compile each program. Typical use:
#
#   cmake -S . -B build        # configure: download deps, generate build files
#   cmake --build build        # compile everything
#   ctest --test-dir build     # run the tests
#
# Programs built here:
#   hpt_backend        ground/backend       MAVLink in -> JSON over WebSocket out
#   hpt_replay_sender  tools/replay_sender  "fake rocket": test data -> MAVLink over UDP
#   mavlink_roundtrip  tests                sanity check of our generated MAVLink code

cmake_minimum_required(VERSION 3.20)
project(hpt_ground LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # lets editors find include paths

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# ---------------------------------------------------------------------------
# Third-party libraries, downloaded automatically on first configure.
# FetchContent downloads them into build/_deps, so nothing extra needs installing.
# Versions are pinned so everyone on the team builds the same code.
# ---------------------------------------------------------------------------
include(FetchContent)
# Give extracted files the time they were downloaded (recommended; silences a warning).
cmake_policy(SET CMP0135 NEW)

# Asio: cross-platform networking (UDP sockets now, serial ports later).
# Header-only. SOURCE_SUBDIR points at a folder with no CMakeLists.txt so CMake
# only downloads it; we define our own target below.
FetchContent_Declare(asio
  URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.tar.gz
  SOURCE_SUBDIR do-not-build)

# Crow: small web framework. Serves the frontend files and the WebSocket.
# Header-only. Built on top of Asio.
FetchContent_Declare(crow
  URL https://github.com/CrowCpp/Crow/archive/refs/tags/v1.2.1.tar.gz
  SOURCE_SUBDIR do-not-build)

# nlohmann/json: build and print JSON objects with a simple map-like syntax.
FetchContent_Declare(nlohmann_json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)

FetchContent_MakeAvailable(asio crow nlohmann_json)

add_library(asio INTERFACE)
target_include_directories(asio SYSTEM INTERFACE ${asio_SOURCE_DIR}/asio/include)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)  # no Boost needed

find_package(Threads REQUIRED)
add_library(crow INTERFACE)
target_include_directories(crow SYSTEM INTERFACE ${crow_SOURCE_DIR}/include)
target_link_libraries(crow INTERFACE asio Threads::Threads)

# ---------------------------------------------------------------------------
# Our own code shared by every program.
# ---------------------------------------------------------------------------

# Generated MAVLink C headers (run mavlink/generate.sh after editing hpt.xml).
# Marked SYSTEM so compiler warnings inside generated code don't drown ours.
add_library(hpt_mavlink INTERFACE)
target_include_directories(hpt_mavlink SYSTEM INTERFACE
  ${PROJECT_SOURCE_DIR}/mavlink/generated/c)

# The data-contract structs (hpt/telemetry.hpp).
add_library(hpt_shared INTERFACE)
target_include_directories(hpt_shared INTERFACE ${PROJECT_SOURCE_DIR}/shared/include)
target_link_libraries(hpt_shared INTERFACE hpt_mavlink)

# Warnings for OUR code only.
add_library(hpt_warnings INTERFACE)
target_compile_options(hpt_warnings INTERFACE -Wall -Wextra -Wpedantic)

# ---------------------------------------------------------------------------
# Programs
# ---------------------------------------------------------------------------
add_subdirectory(ground/backend)
add_subdirectory(tools/replay_sender)

enable_testing()
add_subdirectory(tests)
