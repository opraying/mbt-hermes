cmake_minimum_required(VERSION 3.21.0)

# Must precede project() so CMake resolves SDK names/paths cleanly on Apple.
if(DEFINED HERMES_APPLE_SYSROOT_PATH AND NOT "${HERMES_APPLE_SYSROOT_PATH}" STREQUAL "")
  set(CMAKE_OSX_SYSROOT "${HERMES_APPLE_SYSROOT_PATH}" CACHE PATH "Apple SDK sysroot" FORCE)
endif()

project(hermes-kit-builder LANGUAGES C CXX)

if(MSVC)
  set(CMAKE_CXX_STANDARD 20)
  add_compile_options(/utf-8)
else()
  set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT DEFINED HERMES_SRC_DIR OR NOT EXISTS "${HERMES_SRC_DIR}/CMakeLists.txt")
  message(FATAL_ERROR "HERMES_SRC_DIR must point to a Hermes checkout")
endif()

if(ANDROID AND NOT HERMES_IS_ANDROID)
  include_directories("${CMAKE_CURRENT_SOURCE_DIR}/android_nofbjni")
endif()

if(HERMES_KIT_TARGET_NAME MATCHES "^watchos")
  include_directories(BEFORE SYSTEM "${CMAKE_CURRENT_SOURCE_DIR}/watchos_shims")
endif()

# Keep native TypeScript type-stripping & JSI Worker/ISerialization enabled across all slices
set(JSI_UNSTABLE ON CACHE BOOL "Enable Hermes Worker and ISerialization" FORCE)
add_compile_definitions(HERMES_PARSE_TS=1 HERMES_PARSE_FLOW=1)

# Skip ~150 unused upstream Node-API test-suite `.node` targets (fixes Windows
# Ninja import-lib collision on `test_exception.lib` and speeds up generation).
# Must be a `macro` (not `function`) so `set(... PARENT_SCOPE)` in subdirectories works!
macro(add_subdirectory _hms_dir)
  if("${_hms_dir}" STREQUAL "node-api-cts/implementors/hermes")
    add_custom_target(check-napi-cts)
  elseif("${_hms_dir}" STREQUAL "node-api-tests/hermes")
    add_custom_target(check-napi-node-tests)
  else()
    _add_subdirectory("${_hms_dir}" ${ARGN})
  endif()
endmacro()

add_subdirectory("${HERMES_SRC_DIR}" "${CMAKE_BINARY_DIR}/hermes")

if(CMAKE_DL_LIBS)
  target_link_libraries(hermesNapi ${CMAKE_DL_LIBS})
endif()

list(APPEND CMAKE_MODULE_PATH "${HERMES_SRC_DIR}/cmake/modules/")
include(Hermes)

if(NOT MSVC)
  add_compile_options(-ffunction-sections -fdata-sections)
endif()

if(HERMES_ENABLE_ADDRESS_SANITIZER)
  add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address)
endif()

option(HERMES_KIT_LEAN "Link compiler-free hermesvmlean_a for .hbc/SHUnit production shells" OFF)

add_library(hermesKitBridge STATIC kit_c_bridge.cpp)
if(NOT MSVC)
  target_compile_options(hermesKitBridge PRIVATE -fvisibility=hidden -fvisibility-inlines-hidden)
endif()
target_include_directories(hermesKitBridge PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}"
  "${HERMES_SRC_DIR}/include"
  "${HERMES_SRC_DIR}/API"
  "${HERMES_SRC_DIR}/API/jsi"
  "${HERMES_SRC_DIR}/API/napi"
  "${HERMES_SRC_DIR}/public"
)
target_compile_definitions(hermesKitBridge PRIVATE
  NAPI_VERSION=10
  JSI_UNSTABLE=1
  HERMESVM_ALLOW_JIT=${HERMESVM_ALLOW_JIT}
)
if(HERMES_ENABLE_DEBUGGER)
  target_compile_definitions(hermesKitBridge PRIVATE HERMES_ENABLE_DEBUGGER=1)
endif()
if(HERMES_KIT_LEAN)
  target_compile_definitions(hermesKitBridge PRIVATE HERMES_KIT_LEAN=1)
  target_link_libraries(hermesKitBridge PUBLIC
    hermesNapi
    hermesapi
    hermesPublic
    jsi
    hermesvmlean_a
  )
else()
  target_link_libraries(hermesKitBridge PUBLIC
    hermesNapi
    hermesNapiCompile
    hermesapi
    hermesPublic
    jsi
    hermesvm_a
  )
endif()

function(hermes_kit_link_setup target)
  target_link_libraries(${target} hermesKitBridge)
  if(APPLE)
    target_link_libraries(${target} -force_load hermesNapi)
    target_link_options(${target} PRIVATE -Wl,-dead_strip)
  elseif(MSVC)
    target_link_libraries(${target} hermesNapi)
    target_link_options(${target} PRIVATE /WHOLEARCHIVE:hermesNapi)
  else()
    target_link_libraries(${target}
      -Wl,--whole-archive
      hermesNapi
      -Wl,--no-whole-archive
    )
    target_link_options(${target} PRIVATE -Wl,--gc-sections)
  endif()
endfunction()

set(HERMES_KIT_OUT_DIR "${CMAKE_BINARY_DIR}/kit-out" CACHE PATH "Output directory for cut kit")
set(HERMES_KIT_TARGET_NAME "host" CACHE STRING "Logical target name for kit.json")
set(HERMES_KIT_COMMIT "unknown" CACHE STRING "Pinned Hermes git commit")

find_package(Python COMPONENTS Interpreter REQUIRED)

add_hermes_tool(hermes-kit-probe kit_probe_main.cpp)
hermes_kit_link_setup(hermes-kit-probe)
set_target_properties(hermes-kit-probe PROPERTIES
  EXCLUDE_FROM_ALL TRUE
  RUNTIME_OUTPUT_DIRECTORY "${HERMES_KIT_OUT_DIR}"
  OUTPUT_NAME kit.stamp
  RULE_LAUNCH_LINK
    "${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../scripts/make-kit.py \
     --kit-dir ${HERMES_KIT_OUT_DIR} \
     --target-name ${HERMES_KIT_TARGET_NAME} \
     --hermes-commit ${HERMES_KIT_COMMIT} \
     --jit-mode ${HERMESVM_ALLOW_JIT} \
     --abi-header ${CMAKE_CURRENT_SOURCE_DIR}/hermes_kit_abi.h \
     --hermes-src ${HERMES_SRC_DIR} \
     --hermes-build ${CMAKE_BINARY_DIR}/hermes --"
)
