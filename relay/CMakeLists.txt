# wkbai-relay: the spectator relay (docs/engine/spectator-relay.md), a headless program of its
# own, and the protocol code the game shares with it (wkbai_relay_protocol).
#
# Portable: Windows, Linux, macOS (each arm64 and x86_64). It needs ENet, libsodium and nlohmann-json
# only, none of the game's code or files. Built with the game (the top-level CMakeLists.txt), or
# on its own, e.g. on a Linux or macOS server:
#   cmake -S relay -B build-relay -DCMAKE_BUILD_TYPE=Release && cmake --build build-relay
# (with the system's packages: libenet-dev libsodium-dev nlohmann-json3-dev, or Homebrew's
# enet libsodium nlohmann-json, or vcpkg's)
# -DWKBAI_RELAY_STATIC=ON links ENet and libsodium in (and, on Linux, the C++ runtime): a
# program to copy to a server that lacks those packages (.github/workflows/build-relay.yml;
# Ubuntu's libenet-dev has no libenet.a: it builds ENet from source, -DCMAKE_PREFIX_PATH)
cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED PROJECT_NAME)
  project(wkbai_relay C CXX)
endif()

option(WKBAI_RELAY_STATIC "Link ENet and libsodium (and on Linux the C++ runtime) into wkbai-relay" OFF)

find_package(nlohmann_json CONFIG REQUIRED)
find_package(Threads REQUIRED)

# ENet (vcpkg's has no CMake config: both builds found, chosen per configuration)
find_path(RELAY_ENET_INCLUDE_DIR enet/enet.h)
# libsodium (vcpkg's and the systems' have no CMake config either; vcpkg's library is named
# libsodium on Windows)
find_path(RELAY_SODIUM_INCLUDE_DIR sodium.h)
if(DEFINED VCPKG_INSTALLED_DIR)
  set(_relay_lib "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/lib")
  set(_relay_dlib "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/lib")
  find_library(RELAY_ENET_LIBRARY_RELEASE enet PATHS "${_relay_lib}" NO_DEFAULT_PATH)
  find_library(RELAY_ENET_LIBRARY_DEBUG enet PATHS "${_relay_dlib}" NO_DEFAULT_PATH)
  find_library(RELAY_SODIUM_LIBRARY_RELEASE NAMES libsodium sodium PATHS "${_relay_lib}" NO_DEFAULT_PATH)
  find_library(RELAY_SODIUM_LIBRARY_DEBUG NAMES libsodium sodium PATHS "${_relay_dlib}" NO_DEFAULT_PATH)
  include(SelectLibraryConfigurations)
  select_library_configurations(RELAY_ENET)
  select_library_configurations(RELAY_SODIUM)
elseif(WKBAI_RELAY_STATIC)
  # (ENet's own install puts it in lib/static)
  find_library(RELAY_ENET_LIBRARY NAMES libenet.a PATH_SUFFIXES static)
  find_library(RELAY_SODIUM_LIBRARY NAMES libsodium.a)
else()
  find_library(RELAY_ENET_LIBRARY enet)
  find_library(RELAY_SODIUM_LIBRARY NAMES sodium libsodium)
endif()
if(NOT RELAY_ENET_INCLUDE_DIR OR NOT RELAY_ENET_LIBRARY)
  message(FATAL_ERROR "wkbai-relay needs ENet (enet/enet.h and its library)")
endif()
if(NOT RELAY_SODIUM_INCLUDE_DIR OR NOT RELAY_SODIUM_LIBRARY)
  message(FATAL_ERROR "wkbai-relay needs libsodium (sodium.h and its library)")
endif()

# the protocol and crypto the game uses too
add_library(wkbai_relay_protocol STATIC RelayProtocol.h RelayCrypto.cpp)
target_compile_features(wkbai_relay_protocol PUBLIC cxx_std_17)
target_include_directories(wkbai_relay_protocol PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" ${RELAY_SODIUM_INCLUDE_DIR})
target_link_libraries(wkbai_relay_protocol PUBLIC ${RELAY_SODIUM_LIBRARY})

add_executable(wkbai-relay RelayServer.cpp)
target_include_directories(wkbai-relay PRIVATE ${RELAY_ENET_INCLUDE_DIR})
target_link_libraries(wkbai-relay PRIVATE wkbai_relay_protocol ${RELAY_ENET_LIBRARY} nlohmann_json::nlohmann_json Threads::Threads)
if(WKBAI_RELAY_STATIC AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
  target_link_options(wkbai-relay PRIVATE -static-libstdc++ -static-libgcc)
endif()
if(WIN32)
  target_link_libraries(wkbai-relay PRIVATE ws2_32 winmm)
endif()

# wkbai-relay-probe: tests of the relay's protocol without the game, a host and spectators as
# small ENet clients (tests/test_spectator_relay.py, test_protocol). Not part of a release.
add_executable(wkbai-relay-probe RelayProbe.cpp)
target_include_directories(wkbai-relay-probe PRIVATE ${RELAY_ENET_INCLUDE_DIR})
target_link_libraries(wkbai-relay-probe PRIVATE wkbai_relay_protocol ${RELAY_ENET_LIBRARY} nlohmann_json::nlohmann_json)
if(WIN32)
  target_link_libraries(wkbai-relay-probe PRIVATE ws2_32 winmm)
endif()

# C++17 exactly (cxx_std_17 is a minimum: a compiler whose default is C++20 builds it as that,
# where path::u8string() is no std::string)
set_target_properties(wkbai_relay_protocol wkbai-relay wkbai-relay-probe PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)

# buildinfo.h: the source commit the relay was built from, and whether the source had uncommitted
# changes (wkbai-relay --version, its first line), written at every build by the game's
# buildinfo.cmake, and only when it changes. Without git: "unknown".
set(_relay_buildinfo "${CMAKE_CURRENT_SOURCE_DIR}/../wkbai/cmake/buildinfo.cmake")
if(EXISTS "${_relay_buildinfo}")
  add_custom_target(wkbai_relay_buildinfo
    COMMAND ${CMAKE_COMMAND} -DSRC=${CMAKE_CURRENT_SOURCE_DIR} -DOUT=${CMAKE_CURRENT_BINARY_DIR}/generated/buildinfo.h -P "${_relay_buildinfo}"
    BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/generated/buildinfo.h
    COMMENT "wkbai-relay build info")
  add_dependencies(wkbai-relay wkbai_relay_buildinfo)
  target_include_directories(wkbai-relay PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
  target_compile_definitions(wkbai-relay PRIVATE WKBAI_RELAY_BUILDINFO=1)
endif()
