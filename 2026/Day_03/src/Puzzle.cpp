#include "Puzzle.h"

#include <fstream>
#include <stdexcept>

using namespace std;

void Puzzle::parsePart1(const string &path)
{
	lines = readLines(path);
}

void Puzzle::parsePart2(const string &path)
{
	lines = readLines(path);
}

long long Puzzle::solvePart1() const
{
	int num_of_sqaures = 0;
	for (unsigned int row = 0; row < lines.size(); row++)
	{
		for (unsigned int col = 0; col < lines[row].size(); col++)
		{
			int distance = 1;
			while (isPointInsideGrid(row+distance, col+distance))
			{
				if (doPointsMakeSquare(row, col, row+distance, col+distance))
					num_of_sqaures++;
				distance++;
			}
		}
	}

	return num_of_sqaures;
}

bool Puzzle::isPointInsideGrid(unsigned int row, unsigned int col) const
{
	return (row < lines.size() && col < lines[0].size());
}

bool Puzzle::doPointsMakeSquare(unsigned int Ra, unsigned int Ca, unsigned int Rb, unsigned int Cb) const
{
	return (lines[Ra][Ca] == '#' && lines[Ra][Cb] == '#' && 
			lines[Rb][Ca] == '#' && lines[Rb][Cb] == '#');
}

long long Puzzle::solvePart2() const
{
	return -1;
}

vector<string> Puzzle::readLines(const string &path)
{
	ifstream file(path);
	if (!file)
	{
		throw runtime_error("Cannot open " + path);
	}

	vector<string> result;
	for (string line; getline(file, line);)
	{
		result.push_back(line);
	}
	return result;
}

void Puzzle::setLines(const vector<string> &lines)
{
	this->lines = lines;
}
