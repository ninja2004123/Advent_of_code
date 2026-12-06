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

TEST(Puzzle, ParsesTheInputIntoInstructions)
{
	std::istringstream input("[9] [*9]");
	const auto &buttons = puzzle.parse(input);
	CHECK_EQUAL(2, buttons.size());
	CHECK(buttons[0].operation == Puzzle::Operation::Append);
	CHECK_EQUAL(9, buttons[0].a);
	CHECK(buttons[1].operation == Puzzle::Operation::Multiply);
	CHECK_EQUAL(9, buttons[1].a);
}

TEST(Puzzle, ThrowsWhenTheFileIsMissing)
{
	CHECK_THROWS(std::runtime_error, Puzzle::openInput(INPUT_FILE ".missing"));
}

static uint64_t press(Puzzle::Microwave &microwave, const char *button)
{
	microwave.press(Puzzle::parseButton(button));
	return microwave.getDisplayedNumber();
}

TEST_GROUP(Part1)
{
	Puzzle puzzle;
	Puzzle::Microwave microwave;
};

TEST(Part1, AppendInstruction_AppendsAToDisplay)
{
	CHECK_EQUAL(3, press(microwave, "[3]"));
	CHECK_EQUAL(33, press(microwave, "[3]"));
}

TEST(Part1, MultiplyInstruction_MultipliesDisplayByA)
{
	CHECK_EQUAL(0, press(microwave, "[*11]"));

	Puzzle::Microwave started(123);
	CHECK_EQUAL(1353, press(started, "[*11]"));
}

TEST(Part1, DivisionInstruction_DividesDisplayByAWhileFlooringResult)
{
	Puzzle::Microwave started(118);

	CHECK_EQUAL(16, press(started, "[/7]"));
	CHECK_EQUAL(2, press(started, "[/7]"));
}

TEST(Part1, ReplaceInstruction_ReplacesAllInstancesOfAWithB)
{
	Puzzle::Microwave started(101);

	CHECK_EQUAL(808, press(started, "[1->8]"));
	CHECK_EQUAL(101, press(started, "[8->1]"));
}

TEST(Part1, OCTInstruction_ReplacesDisplayedValueWithDigitsFromItsOctalRepresentation)
{
	Puzzle::Microwave started(123);

	CHECK_EQUAL(173, press(started, "[oct]"));
}

TEST(Part1, BKSPInstruction_RemovesLastCharacterOrFallsBackToZero)
{
	Puzzle::Microwave started(26);

	CHECK_EQUAL(2, press(started, "[bksp]"));
	CHECK_EQUAL(0, press(started, "[bksp]"));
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
	CHECK_EQUAL(5, press(microwave, "[5]"));
	CHECK_EQUAL(45, press(microwave, "[*9]"));
	CHECK_EQUAL(15, press(microwave, "[/3]"));
	CHECK_EQUAL(95, press(microwave, "[1->9]"));
	CHECK_EQUAL(137, press(microwave, "[oct]"));
	CHECK_EQUAL(13, press(microwave, "[bksp]"));
}

TEST(Part1, FindsAllPossibleNumbersCreatedFromPressingEachButtonInThreeTries)
{
	std::istringstream input("[9] [*9] [/2] [1->9] [oct] [bksp]");
	puzzle.parse(input);
	
	CHECK_EQUAL(4268, puzzle.solvePart1());
}

TEST_GROUP(Part2)
{
	Puzzle puzzle;
};

TEST(Part2, Press_DoesNothingWhenTheResultWouldExceedFourDigits)
{
	Puzzle::Microwave microwave(4096, Puzzle::kDisplayLimit);

	microwave.press(Puzzle::parseButton("[*2]"));
	CHECK_EQUAL(8192, microwave.getDisplayedNumber());

	microwave.press(Puzzle::parseButton("[*2]"));
	CHECK_EQUAL(8192, microwave.getDisplayedNumber());
}

TEST(Part2, Press_HasNoLimitUnlessOneIsGiven)
{
	Puzzle::Microwave microwave(8192);

	microwave.press(Puzzle::parseButton("[*2]"));
	CHECK_EQUAL(16384, microwave.getDisplayedNumber());
}

TEST(Part2, SumsEveryNumberReachableWithAnyNumberOfPresses)
{
	std::istringstream input("[9] [*9] [/2] [1->9] [oct] [bksp]");
	puzzle.parse(input);

	CHECK_EQUAL(35332647, puzzle.solvePart2());
}
