#include "Input.h"

#include <sstream>
#include <stdexcept>

std::ifstream Input::open(const std::string &path)
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("Cannot open " + path);
	}
	return file;
}

std::vector<std::string> Input::lines(std::istream &input)
{
	std::vector<std::string> result;
	for (std::string line; std::getline(input, line); )
	{
		// Files saved on Windows end their lines in "\r\n".
		if (!line.empty() && line.back() == '\r')
		{
			line.pop_back();
		}
		result.push_back(line);
	}
	return result;
}

std::vector<std::string> Input::words(std::istream &input)
{
	std::vector<std::string> result;
	for (std::string word; input >> word; )
	{
		result.push_back(word);
	}
	return result;
}

std::vector<std::string> Input::words(const std::string &text)
{
	std::istringstream input(text);
	return words(input);
}

std::vector<std::string> Input::words(std::istream &input, char delimiter)
{
	std::vector<std::string> result;
	for (std::string word; std::getline(input, word, delimiter); )
	{
		result.push_back(word);
	}
	return result;
}

std::vector<std::string> Input::words(const std::string &text, char delimiter)
{
	std::istringstream input(text);
	return words(input, delimiter);
}
