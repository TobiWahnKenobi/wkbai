# CMakeList.txt : projet CMake pour wkbai, incluez la source et définissez
# la logique spécifique au projet ici.
#
cmake_minimum_required (VERSION 3.8)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory ("imgui")

find_package (BZip2 REQUIRED)
find_package (Threads REQUIRED)
find_package (SDL3 CONFIG REQUIRED)
find_package (nlohmann_json CONFIG REQUIRED)
find_package(OpenAL CONFIG REQUIRED)
find_package(mpg123 CONFIG REQUIRED)
find_package(sol2 CONFIG REQUIRED)
find_package(Lua REQUIRED)
find_package(md4c CONFIG REQUIRED)
find_package(lunasvg CONFIG REQUIRED)

# Find enet
find_path(ENET_INCLUDE_DIR enet/enet.h)
if(DEFINED VCPKG_INSTALLED_DIR)
  # vcpkg's enet has no CMake config, and a plain find_library can pick the debug
  # build for release configurations, so look for both and select per configuration.
  find_library(ENET_LIBRARY_RELEASE enet PATHS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/lib" NO_DEFAULT_PATH)
  find_library(ENET_LIBRARY_DEBUG enet PATHS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/lib" NO_DEFAULT_PATH)
  include(SelectLibraryConfigurations)
  select_library_configurations(ENET)
else()
  find_library(ENET_LIBRARY enet)
endif()
message("${ENET_LIBRARY}")
message(${ENET_INCLUDE_DIR})

# Tracy profiler client (https://github.com/wolfpld/tracy). Built from source rather than vcpkg
# so the client can be limited to localhost (no firewall prompt) and only collect while a
# profiler is connected (on-demand), which keeps the overhead negligible otherwise.
option(WKBRE2_PROFILING "Build with the Tracy profiler client" ON)
include(FetchContent)
set(TRACY_STATIC ON CACHE BOOL "" FORCE)
set(TRACY_ENABLE ${WKBRE2_PROFILING} CACHE BOOL "" FORCE)
set(TRACY_ON_DEMAND ON CACHE BOOL "" FORCE)
set(TRACY_ONLY_LOCALHOST ON CACHE BOOL "" FORCE)
set(TRACY_NO_BROADCAST ON CACHE BOOL "" FORCE)
set(TRACY_NO_CRASH_HANDLER ON CACHE BOOL "" FORCE)
# No symbols read in the game: at every start Tracy's thread read them all (dbghelp's
# SymInitialize, which lists the process's modules) while the game loaded its DLLs, and failed
# now and then with "ERROR: SymInitialize FAILED with code ... (0xc0000004)" (the list changed
# under it), the more so on a busy computer; and dbghelp isn't safe on two threads, with the
# sampler's and DebugCallers' (platform.cpp). Sampled call stacks keep each frame's module and
# offset; Tracy's update tool names them afterwards (tracy-update -r).
set(TRACY_SYMBOL_OFFLINE_RESOLVE ON CACHE BOOL "" FORCE)
FetchContent_Declare(tracy
  URL https://github.com/wolfpld/tracy/archive/refs/tags/v0.14.1.tar.gz
  URL_HASH SHA256=bf4af567e9c7524d07f3caa745fad02fb33bd5694f11910750382d1efbb251c1
  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(tracy)

# Diligent Engine (https://github.com/DiligentGraphics/DiligentCore), the render hardware
# interface of the renderer, with only the Direct3D 12 and Vulkan backends.
# Not in vcpkg, so it is fetched at a pinned commit. To reuse a local clone, configure with
# -DFETCHCONTENT_SOURCE_DIR_DILIGENTCORE=<path>.
# Direct3D 12 on Windows only; Vulkan everywhere (on macOS through MoltenVK). Outside Windows the
# renderer gets its window from SDL (X11 or Wayland, Cocoa); the null renderer ("renderer": "null")
# draws nothing on any system.
set(DILIGENT_NO_DIRECT3D11 ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_OPENGL ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_METAL ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_WEBGPU ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_ARCHIVER ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_SUPER_RESOLUTION ON CACHE BOOL "" FORCE)
set(DILIGENT_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(DILIGENT_INSTALL_CORE OFF CACHE BOOL "" FORCE)
FetchContent_Declare(DiligentCore
  GIT_REPOSITORY https://github.com/DiligentGraphics/DiligentCore.git
  GIT_TAG cd2329b912aa8add6a4cac538424756534266104
  GIT_SUBMODULES_RECURSE ON
  EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(DiligentCore)

# Find Discord-RPC
option(USE_DISCORD "Enables the most useless feature of all time. Setting it up and using it will waste tons of time. Not recommended if you want to keep your precious time." OFF)
if(${USE_DISCORD})
  find_path(DISCORDRPC_INCLUDE_DIR discord_rpc.h)
  find_library(DISCORDRPC_LIBRARY discord-rpc)
  add_compile_definitions(HAS_DISCORD)
endif()

# Ajoutez une source à l'exécutable de ce projet.
add_executable (wkbai "wkbre2.cpp" "wkbre2.h" "file.cpp" "file.h" "lzrw3.c" "lzrw_headers.h" "util/util.cpp" "util/util.h" "util/GSFileParser.cpp" "util/GSFileParser.h"
  "gameset/gameset.cpp" "gameset/gameset.h" "tags.cpp" "tags.h" "util/TagDict.h" "gameset/GameObjBlueprint.cpp" "gameset/GameObjBlueprint.h"
"util/IndexedStringList.h" "gameset/values.cpp" "gameset/values.h" "test.cpp" "server.cpp" "ServerLockstep.cpp" "ServerRelay.cpp" "LockstepNetTest.cpp" "RelayGuestTest.cpp" "server.h" "client.cpp" "client.h" "common.h" "gameset/actions.cpp" "gameset/actions.h"
"gameset/finder.cpp" "gameset/finder.h" "window.cpp" "window.h" "AgentInput.cpp" "AgentInput.h" "AgentServer.cpp" "AgentServer.h" "AgentUi.cpp" "AgentUi.h" "BuildIdentity.cpp" "BuildIdentity.h" "util/vecmat.cpp" "util/vecmat.h" "gfx/bitmap.cpp" "gfx/bitmap.h" "gfx/renderer.h" "gfx/renderer_null.cpp"
"imguiimpl.cpp" "imguiimpl.h" "help/Help.cpp" "help/Help.h" "help/HelpInternal.h" "help/HelpLibrary.cpp" "help/HelpView.cpp" "terrain.cpp" "terrain.h" "TrnTextureDb.cpp" "TrnTextureDb.h" "TransitionGen.cpp" "TransitionGen.h" "TransitionGenTest.cpp" "gfx/Bc7Encode.cpp" "gfx/Bc7Encode.h" "gfx/TextureCache.cpp" "gfx/TextureCache.h" "gfx/TeamEmblems.cpp" "gfx/TeamEmblems.h" "gfx/ChimneySmoke.cpp" "gfx/ChimneySmoke.h" "gfx/FireEffects.cpp" "gfx/FireEffects.h" "gfx/BloodDrip.cpp" "gfx/BloodDrip.h" "mesh.cpp" "mesh.h" "gltf.cpp" "network.cpp" "network.h"
"util/DynArray.h" "netenetlink.cpp" "netenetlink.h" "gfx/SceneRenderer.h" "gfx/DefaultSceneRenderer.cpp" "gfx/DefaultSceneRenderer.h" "gameset/command.cpp" "gameset/command.h"
"interface/ServerDebugger.cpp" "interface/ServerDebugger.h" "interface/ClientDebugger.cpp" "interface/ClientDebugger.h" "anim.cpp" "anim.h" "SwimAnim.cpp" "SwimAnim.h" "gfx/TerrainRenderer.h"
"gfx/DefaultTerrainRenderer.cpp" "gfx/DefaultTerrainRenderer.h" "Camera.cpp" "Camera.h" "interface/ClientInterface.cpp" "interface/ClientInterface.h" "interface/GameChronicle.cpp" "interface/GameChronicle.h" "interface/ChronicleNarrator.cpp" "interface/ChronicleNarrator.h" "interface/GeneralNames.cpp" "interface/GeneralNames.h" "interface/TimelineExport.cpp" "interface/TimelineExport.h" "interface/ReplayView.cpp" "interface/ReplayView.h" "interface/MapRegions.cpp" "interface/MapRegions.h" "Model.cpp" "Model.h" "TreeModels.cpp" "TreeModels.h" "ExtendMap.cpp" "ExtendMap.h" "FarLandCache.cpp" "FarLandCache.h" "MapDataCache.cpp" "MapDataCache.h" "MapDataCacheTest.cpp" "FarLandCacheTest.cpp"
"scene.cpp" "scene.h" "TimeManager.cpp" "TimeManager.h" "gameset/OrderBlueprint.cpp" "gameset/OrderBlueprint.h" "Order.cpp" "Order.h" "Movement.cpp" "Movement.h" "GameObjectRef.h"
"gameset/CommonEval.h" "gameset/position.cpp" "gameset/position.h" "gameset/reaction.cpp" "gameset/reaction.h" "gameset/ObjectCreation.cpp" "gameset/ObjectCreation.h"
"NNSearch.cpp" "NNSearch.h" "gameset/ScriptContext.cpp" "gameset/ScriptContext.h" "gameset/condition.cpp" "gameset/condition.h" "gameset/GameTextWindow.h" "gameset/GameTextWindow.cpp"
"gameset/Package.h" "gameset/Package.cpp" "gameset/3DClip.h" "gameset/3DClip.cpp" "settings.cpp" "settings.h" "gameset/cameraPath.h" "gameset/cameraPath.cpp" "Language.h" "Localization.h" "Localization.cpp" "UpdateCheck.h" "UpdateCheck.cpp" "UpdateCheckTest.cpp" "LocalizationLua.h" "HostText.h" "HostText.cpp" "gfx/UiFonts.h" "gfx/LineBreak.h" "gfx/UiFonts.cpp" "Language.cpp"
"Trajectory.h" "Trajectory.cpp" "interface/GameSetDebugger.h" "interface/GameSetDebugger.cpp" "SoundPlayer.h" "SoundPlayer.cpp" "WavDocument.h" "WavDocument.cpp" "gameset/Sound.h"
"gameset/Sound.cpp" "interface/QuickStartMenu.h" "interface/QuickStartMenu.cpp" "resources.rc" "gameset/Footprint.h" "gameset/Footprint.cpp" "gameset/GSTerrain.h" "gameset/GSTerrain.cpp"
"gfx/renderer.cpp" "Pathfinding.h" "MovementController.h" "MovementController.cpp" "ParticleSystem.h" "ParticleSystem.cpp" "ParticleContainer.h"
"ParticleContainer.cpp" "gfx/ParticleRenderer.h" "gfx/DefaultParticleRenderer.h" "gfx/DefaultParticleRenderer.cpp"
"gameset/Plan.cpp" "gameset/Plan.h"  "AIController.h" "AIController.cpp" "AIAdvanced.cpp" "AIWeather.cpp" "Naval.h" "Naval.cpp" "WaterOverlay.h"
"gameset/ArmyCreationSchedule.h" "gameset/ArmyCreationSchedule.cpp" "gameset/WorkOrder.h" "gameset/WorkOrder.cpp" "common.cpp" "gameset/Commission.h" "gameset/Commission.cpp"
"FormationController.h" "FormationController.cpp" "StampdownPlan.h" "StampdownPlan.cpp" "BreakpointManager.h" "BreakpointManager.cpp" "interface/QuickSkirmishMenu.h" "interface/QuickSkirmishMenu.cpp" "interface/ModMenu.h" "interface/ModMenu.cpp" "interface/MapEditor.cpp" "interface/MapEditorState.h" "interface/MapEditorAuthor.cpp" "interface/FogOfWar.h" "interface/FogOfWar.cpp"
"Climate.h" "Climate.cpp" "platform.cpp" "gfx/TerrainSpriteContainer.cpp" "gfx/TerrainSpriteContainer.h" "gfx/TerrainSpriteRenderer.h" "gfx/TerrainSpriteRenderer.cpp" "util/FramePacer.h" "util/FrameStats.h" "util/FrameStats.cpp" "util/ScriptProfile.h" "util/ScriptProfile.cpp" "util/LoadingProgress.h" "util/LoadingProgress.cpp" "WaterDesign.h" "WaterDesign.cpp" "MapWater.h" "MapWater.cpp" "MapWaterTest.cpp" "MapFolder.h" "MapFolder.cpp" "Campaign.h" "Campaign.cpp" "CampaignTest.cpp" "Mission.h" "Mission.cpp" "MissionTest.cpp" "NetMaps.h" "NetMaps.cpp" "Wind.h" "Wind.cpp" "Tide.h" "Tide.cpp" "FogKinds.h" "FogKinds.cpp" "FogKindsTest.cpp" "RangedHitsTest.cpp" "OwnTaskTest.cpp" "TideTest.cpp" "WindWaves.h" "WindWaves.cpp" "MapAuthoring.h" "MapAuthoring.cpp" "MapTerrain.h" "MapTerrain.cpp" "DiagonalCliffsTest.cpp" "MapTerrainTest.cpp" "MapMaterials.h" "MapMaterials.cpp" "MapMaterialsTest.cpp" "TiltedWaterTest.cpp" "MapWaterObjectsTest.cpp" "MapObjects.h" "MapObjects.cpp" "MapObjectsTest.cpp" "MapChecks.h" "MapChecks.cpp" "MapRegion.h" "MapChecksTest.cpp" "MapReferenceTest.cpp" "Environment.h" "Environment.cpp" "ServerEnvironment.h" "ServerEnvironment.cpp" "PeasantLodging.h" "PeasantLodging.cpp" "UnitHistory.h" "UnitHistory.cpp" "IntensityMaps.h" "IntensityMaps.cpp" "ServerChronicle.h" "ServerChronicle.cpp" "interface/EnvironmentView.h" "interface/EnvironmentView.cpp" "interface/AmbientAudio.h" "interface/AmbientAudio.cpp" "gfx/renderer_diligent.cpp" "gfx/renderer_diligent.h" "gfx/GpuProfiler.h" "gfx/GpuProfiler.cpp" "gfx/GpuProfilerTest.cpp" "gfx/ShaderCache.h" "gfx/ShaderCache.cpp" "gfx/ShaderCacheTest.cpp"
"gfx/DiligentEnhancedSceneRenderer.h" "gfx/DiligentEnhancedSceneRenderer.cpp" "gfx/DiligentEnhancedTerrainRenderer.h" "gfx/DiligentEnhancedTerrainRenderer.cpp" "gfx/DiligentSkyRenderer.h" "gfx/DiligentSkyRenderer.cpp" "gfx/DiligentPostProcess.h" "gfx/DiligentPostProcess.cpp" "gfx/DiligentFsr3.h" "gfx/DiligentFsr3.cpp" "gfx/UpscalerPlugin.h" "gfx/UpscalerPlugin.cpp" "gfx/wkbai_upscaler_plugin.h" "gfx/DiligentWaterfalls.h" "gfx/DiligentWaterfalls.cpp" "gfx/DiligentClouds.h" "gfx/DiligentClouds.cpp" "gfx/FarTrees.h" "gfx/FarTrees.cpp" "gfx/DiligentGI.h" "gfx/DiligentGI.cpp" "gfx/DiligentRayShadows.h" "gfx/DiligentRayShadows.cpp" "gfx/RenderSettings.h" "gfx/RenderSettings.cpp" "gfx/GraphicsPresets.h" "gfx/GraphicsPresets.cpp" "gfx/GraphicsPresetsTest.cpp" "interface/PlayerBenchmark.h" "interface/PlayerBenchmark.cpp" "gfx/BitmapFont.h" "gfx/BitmapFont.cpp" "interface/FrontEnd.h" "interface/FrontEnd.cpp" "interface/MenuOptions.h" "interface/MenuOptions.cpp" "interface/KeyBindings.h" "interface/KeyBindings.cpp" "ServerSave.cpp" "SaveFile.h" "SaveFile.cpp" "Ministries.h" "Ministries.cpp" "MinistryDepartments.h" "MinistryIntelligence.cpp" "MinistryWar.cpp" "MinistryPosture.cpp" "MinistryTactics.cpp" "MinistryDiplomacy.cpp" "MinistryEconomy.cpp" "AIUtil.h" "ServerDiplomacy.cpp" "interface/CampaignProfile.h" "interface/CampaignProfile.cpp" "interface/IntroVideo.h" "interface/IntroVideo.cpp"
"gfx/EnhancedTerrainData.h" "gfx/EnhancedTerrainData.cpp"
"matchmaking/Matchmaking.h" "matchmaking/Matchmaking.cpp" "matchmaking/Services.h" "matchmaking/EnetTransport.h" "matchmaking/EnetTransport.cpp"
"matchmaking/LocalService.cpp" "matchmaking/NakamaService.cpp" "matchmaking/PluginService.cpp" "matchmaking/HttpClient.h" "matchmaking/HttpClient.cpp" "matchmaking/wkbai_mm_plugin.h")
# the exe's icon and version (Windows)
if(NOT WIN32)
  get_target_property(WKBAI_SOURCES wkbai SOURCES)
  list(REMOVE_ITEM WKBAI_SOURCES "resources.rc")
  set_target_properties(wkbai PROPERTIES SOURCES "${WKBAI_SOURCES}")
endif()
# test.cpp (every built-in test) and interface/ClientInterface.cpp have outgrown an object
# file's 65,536 sections (MSVC C1128)
if(MSVC)
  set_source_files_properties(test.cpp interface/ClientInterface.cpp PROPERTIES COMPILE_OPTIONS "/bigobj")
endif()
# Error messages name the source file they come from (__FILE__), the .exe its .pdb: without the
# folders of the computer that built it
if(MSVC)
  file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}/" WKBAI_TRIM_PATH)
  target_compile_options(wkbai PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/d1trimfile:${WKBAI_TRIM_PATH}>")
  target_link_options(wkbai PRIVATE "/PDBALTPATH:%_PDB%")
  # the same for the libraries built from source with it (Tracy, Diligent and what it brings)
  function(wkbai_trim_paths dir trim)
    get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(t IN LISTS targets)
      get_target_property(type ${t} TYPE)
      if(type STREQUAL "STATIC_LIBRARY" OR type STREQUAL "OBJECT_LIBRARY")
        target_compile_options(${t} PRIVATE "$<$<COMPILE_LANGUAGE:C,CXX>:/d1trimfile:${trim}>")
      endif()
    endforeach()
    get_property(subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
    foreach(d IN LISTS subdirs)
      wkbai_trim_paths("${d}" "${trim}")
    endforeach()
  endfunction()
  foreach(lib ${tracy_SOURCE_DIR} ${diligentcore_SOURCE_DIR})
    file(TO_NATIVE_PATH "${lib}/" WKBAI_TRIM_PATH)
    wkbai_trim_paths("${lib}" "${WKBAI_TRIM_PATH}")
  endforeach()
endif()
# lockstep: the same floating-point results with every compiler (util/DetMath.h): a * b + c never
# fused into one operation (MSVC's /fp:precise does not fuse; GCC and Clang do unless told)
if(NOT MSVC)
  target_compile_options(wkbai PRIVATE -ffp-contract=off)
endif()
# Linux and macOS: the Microsoft C runtime's names the code uses (_wfopen, _stricmp, ...), before
# every C++ file
if(NOT WIN32)
  target_compile_options(wkbai PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/util/PosixCompat.h>")
endif()
target_link_libraries (wkbai
  imgui
  wkbai_relay_protocol
  SDL3::SDL3
  ${ENET_LIBRARY}
  BZip2::BZip2
  nlohmann_json::nlohmann_json
  OpenAL::OpenAL
  MPG123::libmpg123
  $<$<BOOL:${USE_DISCORD}>:${DISCORDRPC_LIBRARY}>
  sol2::sol2
  md4c::md4c
  lunasvg::lunasvg
  ${LUA_LIBRARIES}
  Tracy::TracyClient
  Diligent-GraphicsEngineVk-static
  Diligent-Common
  Diligent-GraphicsTools
  Vulkan::Headers
)
if(WIN32)
  target_link_libraries(wkbai
    Diligent-GraphicsEngineD3D12-static
    ws2_32
    bcrypt
    winmm
    winhttp
    iphlpapi
    mfplat
    mfreadwrite
    mfuuid
    ole32
  )
else()
  # (the matchmaking plugins: dlopen)
  target_link_libraries(wkbai ${CMAKE_DL_LIBS} Threads::Threads)
endif()

# AMD FidelityFX FSR 3.1's upscaler shaders (FidelityFX/: the SDK 1.1.4's passes and the headers
# they include, MIT licence), embedded in the exe as byte arrays (FidelityFXShaders.inc), each
# under the names the includes use: its path in gpu/ and its file name. Regenerated when one
# changes.
file(GLOB_RECURSE FFX_SHADER_FILES RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/FidelityFX" CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/FidelityFX/gpu/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/FidelityFX/passes/*.hlsl")
set(FFX_BYTES_PER_LINE "")
foreach(i RANGE 31)
  string(APPEND FFX_BYTES_PER_LINE "0x[0-9a-f][0-9a-f],")
endforeach()
set(FFX_ARRAYS "")
set(FFX_ENTRIES "")
set(FFX_INDEX 0)
foreach(FFX_FILE ${FFX_SHADER_FILES})
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/FidelityFX/${FFX_FILE}" FFX_HEX HEX)
  string(LENGTH "${FFX_HEX}" FFX_LENGTH)
  math(EXPR FFX_LENGTH "${FFX_LENGTH} / 2")
  string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," FFX_HEX "${FFX_HEX}")
  string(REGEX REPLACE "(${FFX_BYTES_PER_LINE})" "\\1\n" FFX_HEX "${FFX_HEX}")
  string(APPEND FFX_ARRAYS "static const unsigned char ffxShader${FFX_INDEX}[] = {\n${FFX_HEX}0 };\n")
  string(REGEX REPLACE "^(gpu|passes)/" "" FFX_NAME "${FFX_FILE}")
  get_filename_component(FFX_BARE "${FFX_FILE}" NAME)
  string(APPEND FFX_ENTRIES "\t{ \"${FFX_NAME}\", ffxShader${FFX_INDEX}, ${FFX_LENGTH} },\n")
  if(NOT FFX_BARE STREQUAL FFX_NAME)
    string(APPEND FFX_ENTRIES "\t{ \"${FFX_BARE}\", ffxShader${FFX_INDEX}, ${FFX_LENGTH} },\n")
  endif()
  math(EXPR FFX_INDEX "${FFX_INDEX} + 1")
endforeach()
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/FidelityFXShaders.inc"
  CONTENT "// generated by CMakeLists.txt from FidelityFX/\n${FFX_ARRAYS}struct FfxShaderFile { const char* name; const unsigned char* data; unsigned length; };\nstatic const FfxShaderFile ffxShaderFiles[] = {\n${FFX_ENTRIES}};\n"
  @ONLY)

# buildinfo.h (BuildIdentity): the source commit and whether it has uncommitted changes, written
# at every build (and only when it changes) by cmake/buildinfo.cmake
add_custom_target(wkbai_buildinfo
  COMMAND ${CMAKE_COMMAND} -DSRC=${CMAKE_CURRENT_SOURCE_DIR} -DOUT=${CMAKE_CURRENT_BINARY_DIR}/generated/buildinfo.h -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/buildinfo.cmake
  BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/generated/buildinfo.h
  COMMENT "wkbai build info")
add_dependencies(wkbai wkbai_buildinfo)
target_include_directories(wkbai PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
# a sampling heap profiler (util/HeapProfile.cpp; WKB_HEAPPROF=<file> writes its reports): -DWKBRE2_HEAPPROF=ON
option(WKBRE2_HEAPPROF "Build with the sampling heap profiler" OFF)
target_sources(wkbai PRIVATE "util/HeapProfile.cpp")
if(WKBRE2_HEAPPROF)
  target_compile_definitions(wkbai PRIVATE WKBRE2_HEAPPROF=1)
endif()
# "official" builds come from the release workflow alone: -DWKBAI_OFFICIAL_BUILD=ON
option(WKBAI_OFFICIAL_BUILD "A release workflow's build" OFF)
if(WKBAI_OFFICIAL_BUILD)
  target_compile_definitions(wkbai PRIVATE WKBAI_OFFICIAL_BUILD=1)
endif()
target_include_directories(wkbai
  PRIVATE
  "${CMAKE_CURRENT_BINARY_DIR}"
  ${ENET_INCLUDE_DIR}
  $<$<BOOL:${USE_DISCORD}>:${DISCORDRPC_INCLUDE_DIR}>
  ${LUA_INCLUDE_DIR}
)

# The Lua UI scripts are read from "redata" beside the exe (the working directory): copy them on
# every build, so a run from the build folder never uses an older copy
add_custom_command(TARGET wkbai POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/redata" "$<TARGET_FILE_DIR:wkbai>/redata"
)
# The sample mods beside the exe too: test 158 reads samples/JarlsFord there (tools/package.py
# doesn't ship them)
add_custom_command(TARGET wkbai POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/samples" "$<TARGET_FILE_DIR:wkbai>/samples"
)

# TODO: Ajoutez des tests et installez des cibles si nécessaire.
