include(dependencies.cmake)

file(GLOB_RECURSE GRNGAME_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
)
# cooker code also used by the engine
file(GLOB_RECURSE COOKER_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/cooker/*.c"
        "${CMAKE_SOURCE_DIR}/cooker/*.h"
)
list(REMOVE_ITEM COOKER_SOURCES "${CMAKE_SOURCE_DIR}/cooker/main.c")

add_library(grngame STATIC ${GRNGAME_SOURCES} ${COOKER_SOURCES})
set_target_properties(grngame PROPERTIES ARCHIVE_OUTPUT_DIRECTORY "${GRNGAME_OUTPUT_DIR}")
target_include_directories(grngame PUBLIC "${CMAKE_SOURCE_DIR}")

target_link_libraries(grngame PUBLIC
        SDL3::SDL3-static
        SDL3_image::SDL3_image-static
        SDL3_mixer::SDL3_mixer-static
        klib
        cglm
        freetype
        sqlite3
        hwy
        yyjson
        pocketpy
        wren
)

# flags (PUBLIC: also used by Runtime, Cooker and the tests)
if (MSVC)
    target_compile_options(grngame PUBLIC /W4)
else ()
    target_compile_options(grngame PUBLIC -Wall -Wextra)
endif ()

if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_options(grngame PUBLIC
            $<$<COMPILE_LANGUAGE:CXX>:-frtti>
            $<$<COMPILE_LANGUAGE:CXX>:-fexceptions>)
endif ()

# definitions
target_compile_definitions(grngame PRIVATE WITH_SDL3_STATIC)
target_compile_definitions(grngame PUBLIC
        CGLM_USE_ANONYMOUS_STRUCT=1
        $<$<CONFIG:Debug>:GRNGAME_DEBUG>
        $<$<CONFIG:Release>:GRNGAME_RELEASE>
)

if (CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|x64)$")
    target_compile_definitions(grngame PUBLIC GRNGAME_X64)
endif ()

if (IS_DESKTOP)
    target_link_libraries(grngame PUBLIC haclog)
    target_compile_definitions(grngame PUBLIC GRNGAME_DESKTOP)
endif ()

if (IS_DEV)
    target_link_libraries(grngame PRIVATE tinydir dmon)
    target_compile_definitions(grngame PUBLIC GRNGAME_DEV_MODE GRNGAME_HOT_RELOAD_ENABLE)
endif ()

if (GRNGAME_SOFTWARE_RENDERER)
    target_compile_definitions(grngame PUBLIC GRNGAME_SOFTWARE)
endif ()

if (GRNGAME_PIXEL_INT_POSITION)
    target_compile_definitions(grngame PUBLIC PIXEL_INT_ONLY)
endif ()

if (GRNGAME_COOKED_ASSETS)
    target_compile_definitions(grngame PUBLIC GRNGAME_COOKED_ASSETS)
endif ()

# platform specifics
if (EMSCRIPTEN)
    target_compile_definitions(grngame PUBLIC GRNGAME_WASM)
    target_link_options(grngame PUBLIC
            -sASYNCIFY
            -sINITIAL_MEMORY=1024MB
    )
    if (GRNGAME_WASM_THREADS)
        target_link_options(grngame PUBLIC "-sPTHREAD_POOL_SIZE=navigator.hardwareConcurrency")
    else ()
        target_compile_definitions(grngame PUBLIC NO_THREADS_WASM)
    endif ()
elseif (ANDROID)
    set_target_properties(grngame PROPERTIES POSITION_INDEPENDENT_CODE ON)
    target_compile_definitions(grngame PUBLIC GRNGAME_ANDROID)
    target_link_options(grngame PUBLIC
            -Wl,--export-dynamic
            -rdynamic
            -Wl,-u,JNI_OnLoad
            -Wl,-u,SDL_main
    )
    target_link_libraries(grngame PUBLIC log)
elseif (CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_compile_definitions(grngame PUBLIC GRNGAME_IOS)
elseif (APPLE)
    target_compile_definitions(grngame PUBLIC GRNGAME_MACOS)
elseif (WIN32)
    target_compile_definitions(grngame PUBLIC GRNGAME_WINDOWS)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(grngame PUBLIC GRNGAME_LINUX _GNU_SOURCE)
endif ()
