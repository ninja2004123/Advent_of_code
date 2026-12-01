#include "Puzzle.h"

#include <fstream>
#include <stdexcept>

void Puzzle::parsePart1(const std::string &path)
{
	lines = readLines(path);
}

void Puzzle::parsePart2(const std::string &path)
{
	lines = readLines(path);
}

std::string Puzzle::solvePart1() const
{
	return "0";
}

std::string Puzzle::solvePart2() const
{
	return "0";
}

std::vector<std::string> Puzzle::readLines(const std::string &path)
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("Cannot open " + path);
	}

	std::vector<std::string> result;
	for (std::string line; std::getline(file, line);)
	{
		result.push_back(line);
	}
	return result;
}
