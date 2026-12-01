#include "Puzzle.h"

#include <stdexcept>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>

TEST_GROUP(Puzzle)
{
};

TEST(Puzzle, ReadsEveryLineOfAFile)
{
	const auto lines = readLines(TEST_DATA_DIR "/sample.txt");

	LONGS_EQUAL(2, lines.size());
	STRCMP_EQUAL("first line", lines[0].c_str());
	STRCMP_EQUAL("second line", lines[1].c_str());
}

TEST(Puzzle, ThrowsWhenTheFileIsMissing)
{
	CHECK_THROWS(std::runtime_error, readLines(TEST_DATA_DIR "/missing.txt"));
}
