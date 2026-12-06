#include "Input.h"

#include <sstream>
#include <stdexcept>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>

TEST_GROUP(Input)
{
};

TEST(Input, Open_ReadsTheInputFile)
{
	std::ifstream input = Input::open(INPUT_FILE);
	CHECK(input.good());
}

TEST(Input, Open_ThrowsWhenTheFileIsMissing)
{
	CHECK_THROWS(std::runtime_error, Input::open(INPUT_FILE ".missing"));
}

TEST(Input, Lines_SplitsOnNewlinesWithOrWithoutAFinalOne)
{
	for (const char *text : {"ab\ncd\n", "ab\ncd"})
	{
		std::istringstream input(text);

		const auto lines = Input::lines(input);
		CHECK_EQUAL(2, lines.size());
		CHECK_EQUAL("ab", lines[0]);
		CHECK_EQUAL("cd", lines[1]);
	}
}

TEST(Input, Lines_KeepsEmptyLinesAndDropsWindowsLineEndings)
{
	std::istringstream input("ab\r\n\r\ncd\r\n");

	const auto lines = Input::lines(input);
	CHECK_EQUAL(3, lines.size());
	CHECK_EQUAL("ab", lines[0]);
	CHECK_EQUAL("", lines[1]);
	CHECK_EQUAL("cd", lines[2]);
}

TEST(Input, Words_SplitsOnAnyWhitespace)
{
	std::istringstream input("[9] [*9]\n  [oct]\n");

	const auto words = Input::words(input);
	CHECK_EQUAL(3, words.size());
	CHECK_EQUAL("[9]", words[0]);
	CHECK_EQUAL("[*9]", words[1]);
	CHECK_EQUAL("[oct]", words[2]);
}

TEST(Input, Words_SplitsASingleLine)
{
	const auto words = Input::words("  12 ab  ");
	CHECK_EQUAL(2, words.size());
	CHECK_EQUAL("12", words[0]);
	CHECK_EQUAL("ab", words[1]);
}
