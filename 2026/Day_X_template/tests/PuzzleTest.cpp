#include "Puzzle.h"

#include <stdexcept>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>

TEST_GROUP(Puzzle)
{
	Puzzle puzzle;
};

TEST(Puzzle, ParsesTheInputForPart1)
{
	puzzle.parsePart1(INPUT_FILE);
}

TEST(Puzzle, ParsesTheInputForPart2)
{
	puzzle.parsePart2(INPUT_FILE);
}

TEST(Puzzle, ThrowsWhenTheFileIsMissing)
{
	CHECK_THROWS(std::runtime_error, puzzle.parsePart1(INPUT_FILE ".missing"));
	CHECK_THROWS(std::runtime_error, puzzle.parsePart2(INPUT_FILE ".missing"));
}
