#pragma once

#include <cstdint>
#include <istream>
#include <string>
#include <vector>

class Puzzle
{
public:
	// Reads the puzzle input: the file in main, an std::istringstream in tests.
	// Turn the text into the data the solvers need here, once, so they don't
	// re-parse strings in their loops.
	void parse(std::istream &input);

	uint64_t solvePart1() const;
	uint64_t solvePart2() const;

private:
	std::vector<std::string> lines; // Filled by parse.
};
