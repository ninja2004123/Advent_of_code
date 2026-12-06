#include "Input.h"
#include "Puzzle.h"

#include <iostream>

int main()
{
	std::ifstream input = Input::open(INPUT_FILE);

	Puzzle puzzle;
	puzzle.parse(input);

	std::cout << "Part 1: " << puzzle.solvePart1() << '\n';
	std::cout << "Part 2: " << puzzle.solvePart2() << '\n';
}
