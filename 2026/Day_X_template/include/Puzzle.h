#pragma once

#include <string>
#include <vector>

class Puzzle
{
public:
	// Both throw std::runtime_error if the file cannot be opened.
	void parsePart1(const std::string &path);
	void parsePart2(const std::string &path);

	std::string solvePart1() const;
	std::string solvePart2() const;

private:
	static std::vector<std::string> readLines(const std::string &path);

	std::vector<std::string> lines;
};
