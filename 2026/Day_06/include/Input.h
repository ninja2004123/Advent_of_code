#pragma once

#include <fstream>
#include <istream>
#include <string>
#include <vector>

// Reading helpers shared by every day. They take an std::istream, so the
// same code reads the real input file and the strings written in the tests.
namespace Input
{
	// Throws std::runtime_error if the file cannot be opened.
	std::ifstream open(const std::string &path);

	// One entry per line, without the line ending ('\n' or "\r\n").
	std::vector<std::string> lines(std::istream &input);

	// Every whitespace-separated word; newlines count as spaces.
	std::vector<std::string> words(std::istream &input);

	// The words of a single line, such as one entry of lines().
	std::vector<std::string> words(const std::string &text);
	
	// Every delimiter-separated word;
	std::vector<std::string> words(std::istream &input, char delimiter);

	// The words of a single line, such as one entry of lines().
	std::vector<std::string> words(const std::string &text, char delimiter);
}
