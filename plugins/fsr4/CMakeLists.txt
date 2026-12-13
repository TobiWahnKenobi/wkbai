# wkbai's AMD FSR 4 upscaler plugin (wkbai_fsr4.dll), loaded at run time from plugins\fsr4\ beside
# wkbai.exe (or in the user folder). MIT, as the interface it implements
# (wkbai/gfx/wkbai_upscaler_plugin.h) and the AMD FSR API headers it uses (ffx/, AMD's MIT
# licence): see LICENSE.txt.
#
# It builds without anything from AMD but the headers in ffx/. At run time it needs AMD's signed
# DLLs beside it, which wkbai does not ship (README.md says where to get them). Windows only:
# AMD's DLLs are Windows DLLs.
# Built from wkbai's own CMakeLists (WKBAI_FSR4_PLUGIN) or on its own.

cmake_minimum_required(VERSION 3.8)
if(NOT DEFINED PROJECT_NAME)
  project(wkbai_fsr4 CXX)
endif()
set(CMAKE_CXX_STANDARD 20)

find_package(VulkanHeaders CONFIG QUIET)

add_library(wkbai_fsr4 SHARED fsr4_plugin.cpp fsr4_vk.cpp "${CMAKE_CURRENT_SOURCE_DIR}/../../wkbai/gfx/wkbai_upscaler_plugin.h")
target_include_directories(wkbai_fsr4 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../wkbai/gfx" "${CMAKE_CURRENT_SOURCE_DIR}/ffx")
if(TARGET Vulkan::Headers)
  target_link_libraries(wkbai_fsr4 PRIVATE Vulkan::Headers)
endif()
# WinVerifyTrust: AMD's DLLs are checked to be signed by AMD before they are loaded
target_link_libraries(wkbai_fsr4 PRIVATE wintrust crypt32)
