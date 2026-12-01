#pragma once

#include <string>
#include <vector>

class Puzzle
{
public:
	// Both throw runtime_error if the file cannot be opened.
	void parsePart1(const std::string &path);
	void parsePart2(const std::string &path);

	long long solvePart1() const;
	long long solvePart2() const;

	// For testing with specific lines instead of an input file.
	void setLines(const std::vector<std::string> &lines);

private:
	static std::vector<std::string> readLines(const std::string &path);

	std::vector<long long> identifyMostCommonItems() const;
	long long multiplyItems(const std::vector<long long> &items) const;
	std::vector<long long> identifyLeastCommonItems() const;

	std::vector<std::string> lines;
};
