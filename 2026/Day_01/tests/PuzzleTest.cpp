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

TEST(Puzzle, IdentifiesMostCommonItemInAListOfOne)
{
	puzzle.setLines({"57"});
	CHECK_EQUAL("57", puzzle.solvePart1());
	
	puzzle.setLines({"23"});
	CHECK_EQUAL("23", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonItemInAListOfRepeatingOne)
{
	puzzle.setLines({"1", "1", "1", "1"});
	CHECK_EQUAL("1", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonItemsInAListOfTwo)
{
	puzzle.setLines({"57", "10"});
	CHECK_EQUAL("570", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonItemsInAListOfThree)
{
	puzzle.setLines({"7", "8", "10"});
	CHECK_EQUAL("560", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonThreeElementsInAUniqueListOfFour)
{
	puzzle.setLines({"7", "8", "10", "11"});
	CHECK_EQUAL("560", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonThreeElementsInADuplicateListOfTheSameThree)
{
	puzzle.setLines({"7", "7", "8", "8", "10", "10"});
	CHECK_EQUAL("560", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonItemsInAListOfThreeWhereTheMostCommonComesLater)
{
	puzzle.setLines({"2", "3", "4", "5", "5"});
	CHECK_EQUAL("30", puzzle.solvePart1());
}

TEST(Puzzle, IdentifiesMostCommonItemsInAOCExample)
{
	puzzle.setLines({"57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43", "76", "43", "78", "57", "45", "57", "76", "43", "43", "76"});
	CHECK_EQUAL("186276", puzzle.solvePart1());
}


TEST(Puzzle, IdentifiesLeastCommonItemInAListOfOne)
{
	puzzle.setLines({"57"});
	CHECK_EQUAL("57", puzzle.solvePart2());
	
	puzzle.setLines({"23"});
	CHECK_EQUAL("23", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonItemInAListOfRepeatingOne)
{
	puzzle.setLines({"1", "1", "1", "1"});
	CHECK_EQUAL("1", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonItemsInAListOfTwo)
{
	puzzle.setLines({"57", "10"});
	CHECK_EQUAL("570", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonItemsInAListOfThree)
{
	puzzle.setLines({"7", "8", "10"});
	CHECK_EQUAL("560", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonThreeElementsInAUniqueListOfFour)
{
	puzzle.setLines({"7", "8", "10", "11"});
	CHECK_EQUAL("560", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonThreeElementsInADuplicateListOfTheSameThree)
{
	puzzle.setLines({"7", "7", "8", "8", "10", "10"});
	CHECK_EQUAL("560", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonItemsInAListOfThreeWhereTheLeastCommonComesLater)
{
	puzzle.setLines({"2", "3", "4", "5", "5"});
	CHECK_EQUAL("24", puzzle.solvePart2());
}

TEST(Puzzle, IdentifiesLeastCommonItemsInAOCExample)
{
	puzzle.setLines({"57", "57", "55", "57", "76", "78", "57", "45", "43", "78", "43", "76", "43", "78", "57", "45", "57", "76", "43", "43", "76"});
	CHECK_EQUAL("193050", puzzle.solvePart2());
}
