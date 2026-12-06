add_library(${DAY}_lib)

target_sources(${DAY}_lib
	PRIVATE
		../src/Input.cpp
		../src/Puzzle.cpp

	PUBLIC
		FILE_SET HEADERS
		FILES
			Input.h
			Puzzle.h
)

# PUBLIC, so main and the tests read the same file.
target_compile_definitions(${DAY}_lib
	PUBLIC
		INPUT_FILE="${PROJECT_SOURCE_DIR}/../inputs/2026/${DAY}/input.txt"
)
