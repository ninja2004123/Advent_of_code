#include "Puzzle.h"

#include <sstream>
#include <stdexcept>

// CppUTest goes last: its macros can clash with standard headers.
#include <CppUTest/TestHarness.h>

using namespace std;

TEST_GROUP(Puzzle)
{
	Puzzle puzzle;
};

TEST(Puzzle, ParsesTheInputForPart1)
{
	std::istringstream input("[9] [*9]");
	vector<string> buttons = puzzle.parsePart1(input);
	CHECK_EQUAL(2, buttons.size());
	CHECK_EQUAL("[9]", buttons[0]);
	CHECK_EQUAL("[*9]", buttons[1]);
}

TEST(Puzzle, ParsesTheInputForPart2)
{
	std::istringstream input("Test Input");
	puzzle.parsePart2(input);
}

TEST(Puzzle, ThrowsWhenTheFileIsMissing)
{
	CHECK_THROWS(std::runtime_error, Puzzle::openInput(INPUT_FILE ".missing"));
}

TEST_GROUP(Part1)
{
	Puzzle puzzle;
};

TEST(Part1, AppendInstruction_AppendsAToDisplay)
{
	puzzle.microwave.append(3);
	CHECK_EQUAL(3, puzzle.microwave.getDisplayedNumber());

	puzzle.microwave.append(3);
	CHECK_EQUAL(33, puzzle.microwave.getDisplayedNumber());
}

TEST(Part1, MultiplyInstruction_MultipliesDisplayByA)
{
	puzzle.microwave.multiply(11);
	CHECK_EQUAL(0, puzzle.microwave.getDisplayedNumber());

	puzzle.microwave.append(123);
	puzzle.microwave.multiply(11);
	CHECK_EQUAL(1353, puzzle.microwave.getDisplayedNumber());
}

TEST(Part1, DivisionInstruction_DividesDisplayByAWhileFlooringResult)
{
	puzzle.microwave.append(118);

	puzzle.microwave.divide(7);
	CHECK_EQUAL(16, puzzle.microwave.getDisplayedNumber());
	
	puzzle.microwave.divide(7);
	CHECK_EQUAL(2, puzzle.microwave.getDisplayedNumber());
}

TEST(Part1, ReplaceInstruction_ReplacesAllInstancesOfAWithB)
{
	puzzle.microwave.append(101);

	puzzle.microwave.replace(1, 8);
	CHECK_EQUAL(808, puzzle.microwave.getDisplayedNumber());
	
	puzzle.microwave.replace(8, 1);
	CHECK_EQUAL(101, puzzle.microwave.getDisplayedNumber());
}

TEST(Part1, OCTInstruction_ReplacesDisplayedValueWithDigitsFromItsOctalRepresentation)
{
	puzzle.microwave.append(123);

	puzzle.microwave.oct();
	CHECK_EQUAL(173, puzzle.microwave.getDisplayedNumber());
}

TEST(Part1, BKSPInstruction_RemovesLastCharacterOrFallsBackToZero)
{
	puzzle.microwave.append(26);

	puzzle.microwave.bksp();
	CHECK_EQUAL(2, puzzle.microwave.getDisplayedNumber());
	
	puzzle.microwave.bksp();
	CHECK_EQUAL(0, puzzle.microwave.getDisplayedNumber());
}


TEST(Part1, ParseButton_RecognisesEveryButtonShape)
{
	using Operation = Puzzle::Operation;

	CHECK(Puzzle::parseButton("[5]").operation == Operation::Append);
	CHECK_EQUAL(5, Puzzle::parseButton("[5]").a);

	CHECK(Puzzle::parseButton("[*7]").operation == Operation::Multiply);
	CHECK_EQUAL(7, Puzzle::parseButton("[*7]").a);

	CHECK(Puzzle::parseButton("[/3]").operation == Operation::Divide);
	CHECK_EQUAL(3, Puzzle::parseButton("[/3]").a);

	CHECK(Puzzle::parseButton("[1->9]").operation == Operation::Replace);
	CHECK_EQUAL(1, Puzzle::parseButton("[1->9]").a);
	CHECK_EQUAL(9, Puzzle::parseButton("[1->9]").b);

	CHECK(Puzzle::parseButton("[oct]").operation == Operation::Oct);
	CHECK(Puzzle::parseButton("[bksp]").operation == Operation::Bksp);
}

TEST(Part1, Press_RunsTheMatchingInstruction)
{
	auto press = [this](const char *button)
	{
		puzzle.microwave.press(Puzzle::parseButton(button));
		return puzzle.microwave.getDisplayedNumber();
	};

	CHECK_EQUAL(5, press("[5]"));
	CHECK_EQUAL(45, press("[*9]"));
	CHECK_EQUAL(15, press("[/3]"));
	CHECK_EQUAL(95, press("[1->9]"));
	CHECK_EQUAL(137, press("[oct]"));
	CHECK_EQUAL(13, press("[bksp]"));
}

TEST(Part1, FindsAllPossibleNumbersCreatedFromPressingEachButtonInThreeTries)
{
	std::istringstream input("[9] [*9] [/2] [1->9] [oct] [bksp]");
	puzzle.parsePart1(input);
	
	CHECK_EQUAL(4268, puzzle.solvePart1());
}

TEST_GROUP(Part2)
{
};

TEST(Part2, Press_DoesNothingWhenTheResultWouldExceedFourDigits)
{
	Puzzle::Microwave microwave(4096);

	microwave.press(Puzzle::parseButton("[*2]"));
	CHECK_EQUAL(8192, microwave.getDisplayedNumber());

	microwave.press(Puzzle::parseButton("[*2]"));
	CHECK_EQUAL(8192, microwave.getDisplayedNumber());
}
