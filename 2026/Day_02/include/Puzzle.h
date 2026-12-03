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

	// For testing of the input
	void setRobotProgram(std::string robot_program);

private:
	static std::vector<std::string> readLines(const std::string &path);

private:
	std::vector<std::string> lines;

	std::string robot_program;
};
