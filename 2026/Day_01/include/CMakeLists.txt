add_library(${DAY}_lib)

target_sources(${DAY}_lib
	PRIVATE
		../src/Puzzle.cpp

	PUBLIC
		FILE_SET HEADERS
		FILES
			Puzzle.h
)
