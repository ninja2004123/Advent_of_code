#pragma once

#include <string>
#include <vector>

class Puzzle
{
public:
	// Both throw std::runtime_error if the file cannot be opened.
	void parsePart1(const std::string &path);
	void parsePart2(const std::string &path);

	long long solvePart1() const;
	long long solvePart2() const;

	void setLines(const std::vector<std::string> &lines);

private:
	bool isPointInsideGrid(unsigned int row, unsigned int col) const;
	bool doPointsMakeSquare(unsigned int Ra, unsigned int Ca, unsigned int Rb, unsigned int Cb) const;

private:
	static std::vector<std::string> readLines(const std::string &path);

	std::vector<std::string> lines;
};
