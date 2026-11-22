cmake_minimum_required(VERSION 3.21)

get_property(_multiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT _multiConfig AND NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED ENV{CMAKE_BUILD_TYPE})
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Debug, Release, RelWithDebInfo or MinSizeRel")
endif()

project(Vibreit VERSION 2.0.0 LANGUAGES CXX)

option(VIBREIT_FETCH_SONORE_SDK "Fetch Sonore SDK from GitHub if no local checkout is found" OFF)
option(VIBREIT_SANITIZE "Enable AddressSanitizer and UndefinedBehaviorSanitizer for native builds" OFF)
if(EMSCRIPTEN)
  option(VIBREIT_BUILD_WASM "Build standalone WebAssembly DSP module" ON)
else()
  option(VIBREIT_BUILD_WASM "Build standalone WebAssembly DSP module" OFF)
endif()

# Portable Sonore SDK resolution:
set(_vibreit_sdk_default "")
if(DEFINED ENV{SONORE_SDK_SOURCE} AND EXISTS "$ENV{SONORE_SDK_SOURCE}/CMakeLists.txt")
  set(_vibreit_sdk_default "$ENV{SONORE_SDK_SOURCE}")
elseif(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../sonore-sdk/sdk/CMakeLists.txt")
  set(_vibreit_sdk_default "${CMAKE_CURRENT_LIST_DIR}/../sonore-sdk/sdk")
elseif(EXISTS "C:/Users/dell/Documents/stoneridge-dom/build/_deps/sonore_sdk_repo-src/sdk/CMakeLists.txt")
  set(_vibreit_sdk_default "C:/Users/dell/Documents/stoneridge-dom/build/_deps/sonore_sdk_repo-src/sdk")
elseif(EXISTS "/home/antigravity/sonore-sdk/sdk/CMakeLists.txt")
  set(_vibreit_sdk_default "/home/antigravity/sonore-sdk/sdk")
endif()

set(SONORE_SDK_SOURCE "${_vibreit_sdk_default}" CACHE PATH
    "The sdk/ folder of a Sonore SDK checkout; empty to fetch or use an installed SDK")

if(TARGET sonore_sdk)
  # Already provided by enclosing superbuild.
elseif(SONORE_SDK_SOURCE AND EXISTS "${SONORE_SDK_SOURCE}/CMakeLists.txt")
  if(VIBREIT_BUILD_WASM OR EMSCRIPTEN)
    add_library(sonore_sdk INTERFACE)
    target_include_directories(sonore_sdk INTERFACE
      "${SONORE_SDK_SOURCE}/include"
      "${SONORE_SDK_SOURCE}/third_party/clap/include")
    target_compile_features(sonore_sdk INTERFACE cxx_std_17)
  else()
    add_subdirectory("${SONORE_SDK_SOURCE}" sonore-sdk EXCLUDE_FROM_ALL)
  endif()
elseif(VIBREIT_FETCH_SONORE_SDK)
  include(FetchContent)
  FetchContent_Declare(
    sonore_sdk_repo
    GIT_REPOSITORY https://github.com/SonorieAI/sonore-sdk.git
    GIT_TAG        530e3662ef20753c968418b3aec98156ecae3549
  )
  FetchContent_Populate(sonore_sdk_repo)
  set(SONORE_SDK_SOURCE "${sonore_sdk_repo_SOURCE_DIR}/sdk" CACHE PATH
      "Fetched Sonore SDK sdk/ directory" FORCE)
  if(VIBREIT_BUILD_WASM OR EMSCRIPTEN)
    add_library(sonore_sdk INTERFACE)
    target_include_directories(sonore_sdk INTERFACE
      "${SONORE_SDK_SOURCE}/include"
      "${SONORE_SDK_SOURCE}/third_party/clap/include")
    target_compile_features(sonore_sdk INTERFACE cxx_std_17)
  else()
    add_subdirectory("${SONORE_SDK_SOURCE}" sonore-sdk EXCLUDE_FROM_ALL)
  endif()
else()
  find_package(SonoreSDK 1.0 REQUIRED)
endif()

include(cmake/FaustCompile.cmake)
add_faust_dsp(NAME ShoeboxHallDsp   DSP dsp/shoebox_hall.dsp   OUT_HEADER _hdr_hall)
add_faust_dsp(NAME StudioChamberDsp DSP dsp/studio_chamber.dsp OUT_HEADER _hdr_chamber)
add_faust_dsp(NAME SteelPlateDsp    DSP dsp/steel_plate.dsp    OUT_HEADER _hdr_plate)
add_faust_dsp(NAME SpringTankDsp    DSP dsp/spring_tank.dsp    OUT_HEADER _hdr_spring)
add_faust_dsp(NAME CathedralTankDsp DSP dsp/cathedral_tank.dsp OUT_HEADER _hdr_cathedral)

get_filename_component(_faust_inc_dir "${_hdr_hall}" DIRECTORY)
include_directories("${_faust_inc_dir}" "${CMAKE_CURRENT_LIST_DIR}/src")

set(VIBREIT_ENGINE_SOURCES
  src/dsp/engines/ShoeboxHallEngine.cpp
  src/dsp/engines/StudioChamberEngine.cpp
  src/dsp/engines/SteelPlateEngine.cpp
  src/dsp/engines/SpringTankEngine.cpp
  src/dsp/engines/CathedralTankEngine.cpp
  "${_hdr_hall}"
  "${_hdr_chamber}"
  "${_hdr_plate}"
  "${_hdr_spring}"
  "${_hdr_cathedral}"
)

option(VIBREIT_USE_FAUST_REF "Use legacy scalar Faust headers instead of AVX2 SIMD engines" OFF)
if(NOT VIBREIT_BUILD_WASM AND NOT EMSCRIPTEN)
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "AMD64|x86_64|x64")
    if(MSVC)
      add_compile_options(/arch:AVX2 /fp:fast)
    else()
      add_compile_options(-mavx2 -mfma -ffast-math)
    endif()
  endif()
endif()
if(VIBREIT_USE_FAUST_REF)
  add_compile_definitions(VIBREIT_USE_FAUST_REF=1)
endif()

if(VIBREIT_BUILD_WASM OR EMSCRIPTEN)
  add_executable(VibreitWasm wasm/vibreit_wasm.cpp ${VIBREIT_ENGINE_SOURCES})
  target_link_libraries(VibreitWasm PRIVATE sonore_sdk)
  target_include_directories(VibreitWasm PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src" "${_faust_inc_dir}")
  set_target_properties(VibreitWasm PROPERTIES
    OUTPUT_NAME "vibreit"
    SUFFIX ".wasm"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  )
  set(_vibreit_wasm_exports
    "_sonore_init,_sonore_process,_sonore_in_ptr,_sonore_out_ptr,_sonore_params_ptr,_sonore_num_params,_sonore_max_frames,_sonore_channels,_sonore_midi_ptr,_sonore_midi_count,_sonore_wants_midi,_sonore_sidechain_ptr,_sonore_set_transport,_sonore_set_time_sig,_sonore_latency,_sonore_output_guard_trips,_sonore_gain_reduction,_sonore_detected_hz,_sonore_detected_conf,_sonore_detected_note,_sonore_stereo_corr,_sonore_rt60,_sonore_edt,_sonore_c80,_sonore_d50,_sonore_iacc"
  )
  target_compile_options(VibreitWasm PRIVATE -O3 -fno-exceptions -fno-rtti)
  target_link_options(VibreitWasm PRIVATE
    --no-entry
    -sSTANDALONE_WASM=1
    -sINITIAL_MEMORY=67108864
    -sALLOW_MEMORY_GROWTH=1
    -sERROR_ON_UNDEFINED_SYMBOLS=1
    "-sEXPORTED_FUNCTIONS=${_vibreit_wasm_exports}"
  )
  return()
endif()

if(VIBREIT_SANITIZE AND NOT MSVC)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()
if(MSVC)
  add_compile_options(/utf-8 $<$<CONFIG:Release>:/O2> $<$<CONFIG:Release>:/Oi> $<$<CONFIG:Release>:/Ot>)
endif()

# Standalone desktop application (`VibreitApp --verify` runs offline verification).
sonore_add_standalone(VibreitApp SOURCES src/plugin.cpp ${VIBREIT_ENGINE_SOURCES}
  NAME "Vibreit" BUNDLE_ID com.stoneridge.vibreit VERSION ${PROJECT_VERSION}
  UI_DIR ui UI_ENTRY index.html)

# Multi-format commercial plugin bundles.
sonore_add_plugin(Vibreit SOURCES src/plugin.cpp ${VIBREIT_ENGINE_SOURCES}
  CLAP Vibreit
  VST3 VibreitVST3
  AU   VibreitAU
  AUV3 VibreitAUv3
  LV2  VibreitLV2
  AAX  VibreitAAX
  AU_TYPE aumf AU_SUBTYPE "Vbrt" AU_MANUFACTURER "Ston"
  AU_VENDOR "Stoneridge" AU_NAME "Vibreit" AU_BUNDLE_ID com.stoneridge.vibreit
  AUV3_SUBTYPE "Vbr3" AUV3_CONTAINER VibreitApp
  AAX_MANUFACTURER "Ston" AAX_PRODUCT "Vbrt"
  VERSION ${PROJECT_VERSION}
  UI_DIR ui UI_ENTRY index.html)

enable_testing()
add_test(NAME verify COMMAND VibreitApp --verify)

add_executable(VibreitTest tests/vibreit_dsp_test.cpp ${VIBREIT_ENGINE_SOURCES})
target_link_libraries(VibreitTest PRIVATE sonore_sdk)
add_test(NAME dsp COMMAND VibreitTest)

if(SONORE_SDK_SOURCE AND EXISTS "${SONORE_SDK_SOURCE}")
  sonore_add_rt_test(VibreitRt SOURCES src/plugin.cpp ${VIBREIT_ENGINE_SOURCES})
  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT MSVC)
    get_target_property(_vibreit_rt_sources VibreitRt SOURCES)
    foreach(_src IN LISTS _vibreit_rt_sources)
      if(_src MATCHES "rt_safety_test\\.cpp$")
        set_source_files_properties("${_src}" PROPERTIES COMPILE_OPTIONS "-O0")
      endif()
    endforeach()
  endif()
  add_test(NAME realtime COMMAND VibreitRt)
endif()

# Dedicated VST3 / CLAP / LV2 host tester (`VibreitVstHost` / `VibreitVstHost.exe`).
add_executable(VibreitVstHost src/vst_host_main.cpp)
target_link_libraries(VibreitVstHost PRIVATE sonore_sdk)
target_compile_features(VibreitVstHost PRIVATE cxx_std_17)
sonore_enable_hosting(VibreitVstHost)
if(WIN32)
  target_link_libraries(VibreitVstHost PRIVATE ole32 user32 gdi32 shell32)
endif()
add_test(NAME vst_host COMMAND VibreitVstHost --self-test)

# Headless audit & preset calibration CLI + CPU benchmark.
add_executable(VibreitAudit tests/vibreit_audit_main.cpp ${VIBREIT_ENGINE_SOURCES})
target_link_libraries(VibreitAudit PRIVATE sonore_sdk)
target_compile_features(VibreitAudit PRIVATE cxx_std_17)

add_executable(VibreitBench tests/BenchmarkReverb.cpp ${VIBREIT_ENGINE_SOURCES})
target_link_libraries(VibreitBench PRIVATE sonore_sdk)
target_compile_features(VibreitBench PRIVATE cxx_std_17)
