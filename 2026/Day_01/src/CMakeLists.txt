add_executable(${DAY})

target_sources(${DAY}
	PRIVATE
		main.cpp
)

target_compile_definitions(${DAY}
	PRIVATE
		INPUT_FILE="${PROJECT_SOURCE_DIR}/../inputs/2026/${DAY}/input.txt"
)

target_link_libraries(${DAY}
	PRIVATE
		${DAY}_lib
)
