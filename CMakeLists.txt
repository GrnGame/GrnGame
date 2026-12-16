cmake_minimum_required(VERSION 3.22)
project(GrnGame C CXX)

if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(CMAKE_MACOSX_BUNDLE OFF)
endif ()

if (MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:/FS>)
endif ()

enable_testing()

# platform
if (CMAKE_SYSTEM_NAME MATCHES "^(Windows|Linux|Darwin)$")
    set(IS_DESKTOP ON)
    set(COOKED_DEFAULT OFF)
else ()
    set(IS_DESKTOP OFF)
    set(COOKED_DEFAULT ON)
endif ()

# options
option(GRNGAME_COOKED_ASSETS "Generate cooked assets" ${COOKER_DEFAULT})
option(GRNGAME_SOFTWARE_RENDERER "Use software renderer" OFF)
option(GRNGAME_PIXEL_INT_POSITION "Use integer pixel positions" ON)
option(GRNGAME_WASM_THREADS "Enable threads for wasm" OFF)

if (IS_DESKTOP AND NOT GRNGAME_COOKED_ASSETS)
    set(IS_DEV ON)
else ()
    set(IS_DEV OFF)
endif ()

# compiler settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

# must be set before the dependencies are added
if (EMSCRIPTEN AND GRNGAME_WASM_THREADS)
    add_compile_options(-pthread -matomics -mbulk-memory)
    add_link_options(-pthread)
endif ()

# output names
string(TOLOWER "${CMAKE_SYSTEM_NAME}" GRNGAME_PLAT)
if (GRNGAME_PLAT STREQUAL "darwin")
    set(GRNGAME_PLAT "macosx")
elseif (GRNGAME_PLAT STREQUAL "emscripten")
    set(GRNGAME_PLAT "wasm")
elseif (GRNGAME_PLAT STREQUAL "ios")
    set(GRNGAME_PLAT "iphoneos")
endif ()

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" GRNGAME_ARCH)
if (GRNGAME_ARCH MATCHES "^(amd64|x86_64)$")
    if (GRNGAME_PLAT STREQUAL "windows")
        set(GRNGAME_ARCH "x64")
    else ()
        set(GRNGAME_ARCH "x86_64")
    endif ()
elseif (GRNGAME_ARCH MATCHES "^(aarch64|arm64)$")
    set(GRNGAME_ARCH "arm64")
endif ()

set(BIN_PLAT "${GRNGAME_PLAT}")
if (BIN_PLAT STREQUAL "macosx")
    set(BIN_PLAT "macos")
elseif (BIN_PLAT STREQUAL "iphoneos")
    set(BIN_PLAT "ios")
endif ()

set(BIN_ARCH "${GRNGAME_ARCH}")
if (BIN_ARCH STREQUAL "x86_64")
    set(BIN_ARCH "x64")
endif ()

if (GRNGAME_COOKED_ASSETS)
    set(GRNGAME_SUFFIX "embedded")
    set(GRNGAME_KIND "runtime")
else ()
    set(GRNGAME_SUFFIX "")
    set(GRNGAME_KIND "desktop")
endif ()

set(GRNGAME_TAG "${GRNGAME_PLAT}-${GRNGAME_ARCH}-$<LOWER_CASE:$<CONFIG>>${GRNGAME_SUFFIX}")

if (EMSCRIPTEN)
    set(GRNGAME_BIN_NAME "${GRNGAME_KIND}-wasm")
else ()
    set(GRNGAME_BIN_NAME "${GRNGAME_KIND}-${BIN_PLAT}-${BIN_ARCH}")
endif ()

set(GRNGAME_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/build")

# engine
add_subdirectory(grngame)

# asset generator, built for the host in dev mode
if (IS_DEV AND NOT CMAKE_CROSSCOMPILING)
    add_subdirectory(cooker)
endif ()

# cooked mode: Cooker comes from a second build with the option forced to OFF
if (IS_DESKTOP AND GRNGAME_COOKED_ASSETS)
    set(HOST_DIR "${CMAKE_BINARY_DIR}/host_cooker")
    add_custom_target(host_cooker
            COMMAND ${CMAKE_COMMAND} -S "${CMAKE_SOURCE_DIR}" -B "${HOST_DIR}" -G "${CMAKE_GENERATOR}"
            -DCMAKE_BUILD_TYPE=$<CONFIG> -DGRNGAME_COOKED_ASSETS=OFF
            COMMAND ${CMAKE_COMMAND} --build "${HOST_DIR}" --config $<CONFIG> --target Cooker
            USES_TERMINAL VERBATIM)
endif ()

# runtime
if (ANDROID)
    add_library(Runtime SHARED runtime/main.c)
    set_target_properties(Runtime PROPERTIES
            OUTPUT_NAME "GrnGame"
            LIBRARY_OUTPUT_DIRECTORY "${GRNGAME_OUTPUT_DIR}/runtime/$<LOWER_CASE:$<CONFIG>>")
else ()
    add_executable(Runtime runtime/main.c)
    set_target_properties(Runtime PROPERTIES
            OUTPUT_NAME "${GRNGAME_BIN_NAME}"
            RUNTIME_OUTPUT_DIRECTORY "${GRNGAME_OUTPUT_DIR}/runtime/$<LOWER_CASE:$<CONFIG>>"
            MACOSX_BUNDLE OFF)
endif ()
target_link_libraries(Runtime PRIVATE grngame)

# tests (built in tests_cmake so build/tests/ only holds the test files)
if (IS_DESKTOP)
    add_subdirectory(tests tests_cmake)
endif ()
