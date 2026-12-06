#include "Input.h"
#include "Puzzle.h"

#include <sstream>
#include <string>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>

// A puzzle parsed from text written in the test, such as the puzzle's example.
[[maybe_unused]] static Puzzle parsed(const std::string &text)
{
	std::istringstream input(text);
	Puzzle puzzle;
	puzzle.parse(input);
	return puzzle;
}

TEST_GROUP(Puzzle)
{
	Puzzle puzzle;
};

TEST(Puzzle, ParsesTheInputFile)
{
	std::ifstream input = Input::open(INPUT_FILE);
	puzzle.parse(input);
}

TEST_GROUP(Part1)
{
};

// TEST(Part1, SolvesTheExample)
// {
// 	CHECK_EQUAL(42, parsed("first line\nsecond line").solvePart1());
// }

TEST_GROUP(Part2)
{
};
