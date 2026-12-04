add_executable(${DAY}_test)

target_sources(${DAY}_test
	PRIVATE
		AllTests.cpp
		PuzzleTest.cpp
)

target_link_libraries(${DAY}_test
	PRIVATE
		CppUTest
		${DAY}_lib
)

add_test(NAME ${DAY} COMMAND ${DAY}_test)
