add_executable(${DAY}_test)

target_sources(${DAY}_test
	PRIVATE
		AllTests.cpp
		PuzzleTest.cpp
)

target_compile_definitions(${DAY}_test
	PRIVATE
		TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)

target_link_libraries(${DAY}_test
	PRIVATE
		CppUTest
		${DAY}_lib
)

add_test(NAME ${DAY} COMMAND ${DAY}_test)
