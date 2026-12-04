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


TEST_GROUP(Part1)
{
	Puzzle puzzle;
};

TEST(Part1, EmptyBarcode_TakesZeroInstructions)
{
	puzzle.setBarcodes({""});
	CHECK_EQUAL(0, puzzle.solvePart1());
}

TEST(Part1, BarcodeOfSizeOne_TakesOneInstruction)
{
	puzzle.setBarcodes({"r"});
	CHECK_EQUAL(1, puzzle.solvePart1());
	
	puzzle.setBarcodes({"o"});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, BarcodeWithNRepeatingCharacters_TakesOneInstruction)
{
	puzzle.setBarcodes({"rrrrrrrrr"});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, BarcodeWithOneRepeatingAndThreeDifferentCharacters_TakesFourInstructions)
{
	puzzle.setBarcodes({"rggb"});
	CHECK_EQUAL(4, puzzle.solvePart1());
}

TEST(Part1, BarcodeWithTwoAlternatingCharacters_TakesTwoInstructions)
{
	puzzle.setBarcodes({"roro"});
	CHECK_EQUAL(2, puzzle.solvePart1());
}

TEST(Part1, BarcodeMadeFromOneWildCard_TakesOneInstruction)
{
	puzzle.setBarcodes({"?"});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, BarcodeMadeFromOneCharAndOneWildcard_TakesOneInstruction)
{
	puzzle.setBarcodes({"a?"});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, BarcodeMadeFromMixedWildcardsAndChars_ReturnsAppropriateInstructions)
{
	puzzle.setBarcodes({"??bg?v??"});
	CHECK_EQUAL(4, puzzle.solvePart1());
}

TEST(Part1, BarcodeExamplesFromAoC_ReturnsCorrectResponse)
{
	puzzle.setBarcodes({"o??v???y"});
	CHECK_EQUAL(5, puzzle.solvePart1());

	puzzle.setBarcodes({"??b?????"});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, MultipleBarcodesInLine_ReturnsSumOfAllInstructions)
{
	puzzle.setBarcodes({"o??v???y", "??b?????"});
	CHECK_EQUAL(6, puzzle.solvePart1());
}

