#include "Puzzle.h"

#include <iostream>

int main()
{
	Puzzle puzzle;

	std::ifstream input1 = Puzzle::openInput(INPUT_FILE);
	puzzle.parsePart1(input1);
	std::cout << "Part 1: " << puzzle.solvePart1() << '\n';

	std::ifstream input2 = Puzzle::openInput(INPUT_FILE);
	puzzle.parsePart2(input2);
	std::cout << "Part 2: " << puzzle.solvePart2() << '\n';
}
