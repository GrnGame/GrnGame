add_executable(Cooker main.c)
set_target_properties(Cooker PROPERTIES
        OUTPUT_NAME "Cooker-${GRNGAME_TAG}"
        RUNTIME_OUTPUT_DIRECTORY "${GRNGAME_OUTPUT_DIR}/cooker/$<LOWER_CASE:$<CONFIG>>")
target_link_libraries(Cooker PRIVATE grngame)
