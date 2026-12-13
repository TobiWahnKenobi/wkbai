# CMakeList.txt : fichier projet CMake de niveau supérieur, effectuez une configuration globale
# et incluez les sous-projets ici.
#
cmake_minimum_required (VERSION 3.8)

project ("wkbai")

# Incluez les sous-projets.
# the spectator relay (its own program, and the protocol the game shares with it)
add_subdirectory ("relay")
add_subdirectory ("wkbai")

# Matchmaking plugins (wkbai/matchmaking/wkbai_mm_plugin.h), built into a "plugins" folder
# beside the exe. Epic Online Services: a stub unless EOS_SDK_DIR names Epic's SDK.
# (Visual Studio: wkbai/<config>/plugins; Ninja and Makefiles: wkbai/plugins. A .so or .dylib is
# a LIBRARY output, a .dll a RUNTIME one)
get_property(WKBAI_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(WKBAI_MULTI_CONFIG)
  set(WKBAI_PLUGIN_DIR "${CMAKE_BINARY_DIR}/wkbai/$<CONFIG>/plugins")
else()
  set(WKBAI_PLUGIN_DIR "${CMAKE_BINARY_DIR}/wkbai/plugins")
endif()
option(WKBAI_EOS_PLUGIN "Build the Epic Online Services matchmaking plugin (wkbai_eos)" ON)
if(WKBAI_EOS_PLUGIN)
  add_subdirectory ("plugins/eos")
  set_target_properties(wkbai_eos PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${WKBAI_PLUGIN_DIR}" LIBRARY_OUTPUT_DIRECTORY "${WKBAI_PLUGIN_DIR}")
  add_dependencies(wkbai wkbai_eos)
endif()

# Upscaler plugins (wkbai/gfx/wkbai_upscaler_plugin.h), each in its own folder under "plugins".
# AMD FSR 4 (Windows): built from AMD's MIT headers alone; it works once the player puts AMD's
# signed DLLs beside it (plugins/fsr4/README.md). wkbai ships no AMD DLL.
option(WKBAI_FSR4_PLUGIN "Build the AMD FSR 4 upscaler plugin (wkbai_fsr4)" ON)
if(WKBAI_FSR4_PLUGIN AND WIN32)
  add_subdirectory ("plugins/fsr4")
  set_target_properties(wkbai_fsr4 PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${WKBAI_PLUGIN_DIR}/fsr4" LIBRARY_OUTPUT_DIRECTORY "${WKBAI_PLUGIN_DIR}/fsr4")
  add_dependencies(wkbai wkbai_fsr4)
endif()
