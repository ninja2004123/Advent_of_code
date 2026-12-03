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

TEST(Puzzle, EmptyRobotProgram_ReturnsDistanceOf0ForPart1)
{
	puzzle.setRobotProgram("");
	CHECK_EQUAL(0, puzzle.solvePart1());
}

TEST(Puzzle, OneChracterProgram_ReturnsDistanceToThatCharacterStartingFromRedForPart1)
{
	puzzle.setRobotProgram("o");
	CHECK_EQUAL(1, puzzle.solvePart1());

	puzzle.setRobotProgram("y");
	CHECK_EQUAL(2, puzzle.solvePart1());
	
	puzzle.setRobotProgram("g");
	CHECK_EQUAL(3, puzzle.solvePart1());
	
	puzzle.setRobotProgram("b");
	CHECK_EQUAL(4, puzzle.solvePart1());
	
	puzzle.setRobotProgram("v");
	CHECK_EQUAL(5, puzzle.solvePart1());
	
	puzzle.setRobotProgram("r");
	CHECK_EQUAL(6, puzzle.solvePart1());
}

TEST(Puzzle, RepeatingCharacterProgram_ReturnsSummedDistanceForPart1)
{
	puzzle.setRobotProgram("rrrrr");
	CHECK_EQUAL(30, puzzle.solvePart1());
}

TEST(Puzzle, TwoCharacterProgram_ReturnsDistanceIfFirstEndsUpDifferentThanRedForPart1)
{
	puzzle.setRobotProgram("oy");
	CHECK_EQUAL(2, puzzle.solvePart1());

}

TEST(Puzzle, TwoCharacterProgram_ReturnsProeprDistanceWhenOverlapHappensForPart1)
{
	puzzle.setRobotProgram("gy");
	CHECK_EQUAL(8, puzzle.solvePart1());

}

TEST(Puzzle, FiveCharacterProgram_GivesDistanceAsPerAOCExamplesForPart1)
{
	// roygbvroygbv
	// r->r(6) + r->o(1) + o->y(1) + y->g(1) + g->b(1) + b->v(1) = 11
	puzzle.setRobotProgram("roygbv");
	CHECK_EQUAL(11, puzzle.solvePart1());
	
	// roygbvroygbv
	// r->v(5) + v->b(5) + b->g(5) + g->y(5) + y->o(5) + o->r(5)
	puzzle.setRobotProgram("vbgyor");
	CHECK_EQUAL(30, puzzle.solvePart1());
}




TEST(Puzzle, EmptyRobotProgram_ReturnsDistanceOf0ForPart2)
{
	puzzle.setRobotProgram("");
	CHECK_EQUAL(0, puzzle.solvePart2());
}

TEST(Puzzle, OneChracterProgram_ReturnsDistanceToThatCharacterStartingFromRedForPart2)
{
	puzzle.setRobotProgram("o");
	CHECK_EQUAL(1, puzzle.solvePart2());

	puzzle.setRobotProgram("y");
	CHECK_EQUAL(2, puzzle.solvePart2());
	
	puzzle.setRobotProgram("g");
	CHECK_EQUAL(3, puzzle.solvePart2());
	
	puzzle.setRobotProgram("b");
	CHECK_EQUAL(4, puzzle.solvePart2());
	
	puzzle.setRobotProgram("v");
	CHECK_EQUAL(5, puzzle.solvePart2());
	
	puzzle.setRobotProgram("r");
	CHECK_EQUAL(6, puzzle.solvePart2());
}

TEST(Puzzle, RepeatingCharacterProgram_ReturnsSummedDistanceForPart2)
{
	puzzle.setRobotProgram("rrrrr");
	CHECK_EQUAL(30, puzzle.solvePart2());
}

TEST(Puzzle, TwoCharacterProgram_ChoosesLongerRouteForPart2)
{
	puzzle.setRobotProgram("go");
	long long longer_route = puzzle.solvePart1();

	puzzle.setRobotProgram("og");
	CHECK_EQUAL(longer_route, puzzle.solvePart2());
}

TEST(Puzzle, TwoCharacterProgram_ChoosesLongerRouteWithOverflowingForPart2)
{
	puzzle.setRobotProgram("rgo");
	long long longer_route = puzzle.solvePart1();

	puzzle.setRobotProgram("org");
	CHECK_EQUAL(longer_route, puzzle.solvePart2());
}

TEST(Puzzle, FiveCharacterProgram_GivesDistanceAsPerAOCExamplesForPart2)
{
	puzzle.setRobotProgram("vrvbvg");
	CHECK_EQUAL(33, puzzle.solvePart2());
	
	puzzle.setRobotProgram("groovyyoyo");
	CHECK_EQUAL(55, puzzle.solvePart2());

	puzzle.setRobotProgram("roygbvroygbvroygbv");
	CHECK_EQUAL(103, puzzle.solvePart2());
}
