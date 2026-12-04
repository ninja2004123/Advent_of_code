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

TEST(Part1, WhenGridIsTooSmall_ReturnsZeroSquares)
{
	puzzle.setLines({});
	CHECK_EQUAL(0, puzzle.solvePart1());
	
	puzzle.setLines({"#"});
	CHECK_EQUAL(0, puzzle.solvePart1());

	puzzle.setLines({
		"#########"
	});
	CHECK_EQUAL(0, puzzle.solvePart1());
	
	puzzle.setLines({
		"#",
		"#",
		"#",
		"#"
	});
	CHECK_EQUAL(0, puzzle.solvePart1());
}

TEST(Part1, MinimumSquareGrid_WithASquare_ReturnsOneSquare)
{
	puzzle.setLines({
		"##",
		"##"
	});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, MinimumSquareGrid_WithoutASquare_ReturnsZeroSquares)
{
	puzzle.setLines({
		".#",
		"##"
	});
	CHECK_EQUAL(0, puzzle.solvePart1());
}

TEST(Part1, OneSquareInABiggerGrid_ReturnsOneSquare)
{
	puzzle.setLines({
		"...",
		".##",
		".##"
	});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, FourTreesButNotFormingASquare_ReturnsZeroSquares)
{
	puzzle.setLines({
		"...",
		"#.#",
		".##"
	});
	CHECK_EQUAL(0, puzzle.solvePart1());
	
	puzzle.setLines({
		"...",
		".##",
		"##."
	});
	CHECK_EQUAL(0, puzzle.solvePart1());
}

TEST(Part1, TwoOverlappingSquaresInOneGrid_ReturnsTwoSquares)
{
	puzzle.setLines({
		"###",
		"###",
		"..."
	});
	CHECK_EQUAL(2, puzzle.solvePart1());
}

TEST(Part1, OneBigSquareInAThreeByThreeGrid_ReturnsOneSquare)
{
	puzzle.setLines({
		"#.#",
		"...",
		"#.#"
	});
	CHECK_EQUAL(1, puzzle.solvePart1());
}

TEST(Part1, BiggerGridsFromAoCPuzzleInput_RetunCorrectResults)
{
	puzzle.setLines({
		"#.###",
		".##.#",
		"##.##",
		".#.#.",
		".##.#"
	});
	CHECK_EQUAL(1, puzzle.solvePart1());
	
	puzzle.setLines({
		"#.#.#",
		".....",
		"#.#.#",
		".....",
		"#.#.#"
	});
	CHECK_EQUAL(5, puzzle.solvePart1());
	
	puzzle.setLines({
		"#####",
		"#####",
		"#####",
		"#####",
		"#####"
	});
	CHECK_EQUAL(30, puzzle.solvePart1());
}


TEST_GROUP(Part2)
{
	Puzzle puzzle;
};

TEST(Part2, WhenGridIsTooSmall_ReturnsZeroSquares)
{
	puzzle.setLines({});
	CHECK_EQUAL(0, puzzle.solvePart2());
	
	puzzle.setLines({"#"});
	CHECK_EQUAL(0, puzzle.solvePart2());

	puzzle.setLines({
		"#########"
	});
	CHECK_EQUAL(0, puzzle.solvePart2());
	
	puzzle.setLines({
		"#",
		"#",
		"#",
		"#"
	});
	CHECK_EQUAL(0, puzzle.solvePart2());
}

TEST(Part2, MinimumSquareGrid_WithoutASquare_ReturnsZeroSquares)
{
	puzzle.setLines({
		".#",
		"##"
	});
	CHECK_EQUAL(0, puzzle.solvePart2());
}

TEST(Part2, FourTreesButNotFormingASquare_ReturnsZeroSquares)
{
	puzzle.setLines({
		"...",
		"#.#",
		".##"
	});
	CHECK_EQUAL(0, puzzle.solvePart2());
}

TEST(Part2, RotationOfBigTree_ReturnsOneSquare)
{
	puzzle.setLines({
		".#...",
		"....#",
		".....",
		"#....",
		"...#."
	});
	CHECK_EQUAL(1, puzzle.solvePart2());

	puzzle.setLines({
		"..#..",
		".....",
		"#...#",
		".....",
		"..#..",
	});
	CHECK_EQUAL(1, puzzle.solvePart2());
}
