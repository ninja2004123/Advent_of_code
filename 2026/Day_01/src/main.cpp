#include "Puzzle.h"

#include <iostream>

int main()
{
	Puzzle puzzle;

	puzzle.parsePart1(INPUT_FILE);
	std::cout << "Part 1: " << puzzle.solvePart1() << '\n';

	puzzle.parsePart2(INPUT_FILE);
	std::cout << "Part 2: " << puzzle.solvePart2() << '\n';
}
