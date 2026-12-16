find_package(Python3 COMPONENTS Interpreter REQUIRED)

# creates the test of the current folder, named after it
function(add_game_test)
    get_filename_component(name "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
    set(target "tests_${name}")
    set(test_dir "${CMAKE_BINARY_DIR}/tests/${name}")
    set(scripts "${CMAKE_SOURCE_DIR}/scripts/test")

    add_executable(${target} "${CMAKE_SOURCE_DIR}/runtime/main.c")
    target_link_libraries(${target} PRIVATE grngame)
    set_target_properties(${target} PROPERTIES
            OUTPUT_NAME "Runtime-${GRNGAME_TAG}"
            RUNTIME_OUTPUT_DIRECTORY "${test_dir}")

    # copy the test files next to the executable
    if (GRNGAME_COOKED_ASSETS)
        set(prepare "${scripts}/embedded_pipeline.py" "tests/${name}" "${test_dir}"
                "${CMAKE_SOURCE_DIR}" "${GRNGAME_OUTPUT_DIR}/cooker/$<LOWER_CASE:$<CONFIG>>")
    else ()
        set(prepare "${scripts}/dev_pipeline.py" "tests/${name}" "${test_dir}")
    endif ()
    add_custom_target(${target}_prepare
            COMMAND ${Python3_EXECUTABLE} ${prepare}
            WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
            VERBATIM)
    add_dependencies(${target} ${target}_prepare)
    if (TARGET host_cooker)
        add_dependencies(${target}_prepare host_cooker)
    endif ()
    add_test(NAME ${target} COMMAND ${target} WORKING_DIRECTORY "${test_dir}")
endfunction()

add_subdirectory(engine_work)
add_subdirectory(save)
add_subdirectory(pad_connect)
add_subdirectory(mouse)
add_subdirectory(window)