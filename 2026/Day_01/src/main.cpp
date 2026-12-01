#include "Puzzle.h"

#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
	try
	{
		// An optional argument overrides the default input path.
		const auto lines = readLines(argc > 1 ? argv[1] : INPUT_FILE);

		for (const auto &line : lines)
		{
			std::cout << line << '\n';
		}
		std::cout << "Read " << lines.size() << " lines\n";
	}
	catch (const std::exception &error)
	{
		std::cerr << error.what() << '\n';
		return 1;
	}
}
