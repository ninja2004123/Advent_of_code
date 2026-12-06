#include "Input.h"
#include "Puzzle.h"

#include <map>
#include <set>
#include <sstream>
#include <string>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>
	
using std::map;
using std::set;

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

TEST(Puzzle, ParsesTheInputLineIntoAnAdjecencyList)
{
	map<uint32_t, set<uint32_t>> lights = parsed("6-9,8").getLightConnections();

	CHECK(lights[6].contains(9));
	CHECK(lights[6].contains(8));
}

TEST(Puzzle, TheParsedInputLineDoesNotHaveDirections)
{
	map<uint32_t, set<uint32_t>> lights = parsed("6-9,8").getLightConnections();

	CHECK(lights[9].contains(6));
	CHECK(lights[8].contains(6));
}

TEST(Puzzle, ParsesMultipleLineInputIntoAnAdjecencylist)
{
	map<uint32_t, set<uint32_t>> lights = parsed("6-9,8\n7-1,2").getLightConnections();
	
	CHECK(lights[6].contains(9));
	CHECK(lights[6].contains(8));
	CHECK(lights[9].contains(6));
	CHECK(lights[8].contains(6));

	CHECK(lights[7].contains(1));
	CHECK(lights[7].contains(2));
	CHECK(lights[1].contains(7));
	CHECK(lights[2].contains(7));
}

TEST_GROUP(Part1)
{
	Puzzle puzzle = parsed("7-8\n6-9,8\n1-4,6\n5-7,6,2\n9-2,4\n3-1\n8-3");
};

TEST(Part1, FindsCornerElements)
{
	set<uint32_t> lights = puzzle.getCornerLights();
	CHECK(lights.contains(2));
	CHECK(lights.contains(3));
	CHECK(lights.contains(4));
	CHECK(lights.contains(7));
}

TEST(Part1, FindsMiddleElementWithBFS)
{
	CHECK_EQUAL(6, puzzle.solvePart1());
}

TEST_GROUP(Part2)
{
};
