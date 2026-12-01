# Target names come from the folder name, so a day can be copied without edits.
get_filename_component(DAY ${CMAKE_CURRENT_SOURCE_DIR} NAME)

add_subdirectory(include)
add_subdirectory(src)
add_subdirectory(tests)
