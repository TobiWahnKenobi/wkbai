# wkbai-relay: the spectator relay (docs/engine/spectator-relay.md), a headless program of its
# own, and the protocol code the game shares with it (wkbai_relay_protocol).
#
# Portable: Windows, Linux, macOS (arm64 and x86_64). It needs ENet, libsodium and nlohmann-json
# only, none of the game's code or files. Built with the game (the top-level CMakeLists.txt), or
# on its own, e.g. on a Linux or macOS server:
#   cmake -S relay -B build-relay -DCMAKE_BUILD_TYPE=Release && cmake --build build-relay
# (with the system's packages: libenet-dev libsodium-dev nlohmann-json3-dev, or Homebrew's
# enet libsodium nlohmann-json, or vcpkg's)
cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED PROJECT_NAME)
  project(wkbai_relay C CXX)
endif()

find_package(nlohmann_json CONFIG REQUIRED)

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
target_link_libraries(wkbai-relay PRIVATE wkbai_relay_protocol ${RELAY_ENET_LIBRARY} nlohmann_json::nlohmann_json)
if(WIN32)
  target_link_libraries(wkbai-relay PRIVATE ws2_32 winmm)
endif()
