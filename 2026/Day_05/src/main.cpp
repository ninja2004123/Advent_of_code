#include "Puzzle.h"

#include <iostream>

int main()
{
	Puzzle puzzle;

	std::ifstream input = Puzzle::openInput(INPUT_FILE);
	puzzle.parse(input);

	std::cout << "Part 1: " << puzzle.solvePart1() << '\n';

	std::cout << "Part 2: " << puzzle.solvePart2() << '\n';
}
