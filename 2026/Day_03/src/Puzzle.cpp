#include "Puzzle.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

#include <iostream>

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
	int num_of_squares = 0;
	for (unsigned int row = 0; row < lines.size(); row++)
	{
		for (unsigned int col = 0; col < lines[row].size(); col++)
		{
			for (unsigned int distance = 1; ; distance++)
			{
				const Square square(lines, Point{row, col}, distance);
				if (!square.isInsideGrid())
					break;

				if (square.isFilledWithTrees())
					num_of_squares++;
			}
		}
	}

	return num_of_squares;
}

Puzzle::Square::Square(const vector<string> &grid, Point topLeft, unsigned int distance)
	: grid(grid)
{
	A = topLeft;
	B = Point(topLeft.row, topLeft.col+distance);
	C = Point(topLeft.row+distance, topLeft.col);
	D = Point(topLeft.row+distance, topLeft.col+distance);
}
	
bool Puzzle::Square::isInsideGrid() const
{
	return (isPointInsideGrid(A) && isPointInsideGrid(B) && isPointInsideGrid(C) && isPointInsideGrid(D));
}

bool Puzzle::Square::isFilledWithTrees() const
{
	return (isTree(A) && isTree(B) && isTree(C) && isTree(D));
}

bool Puzzle::Square::operator==(const Square &other) const
{
	// Same set of corners, whatever letters they have.
	const Point mine[] = {A, B, C, D};
	const Point theirs[] = {other.A, other.B, other.C, other.D};
	return is_permutation(begin(mine), end(mine), begin(theirs));
}

bool Puzzle::Point::operator==(const Point &other) const
{
	return (row == other.row && col == other.col);
}

bool Puzzle::Square::isPointInsideGrid(Point p) const
{
	return (p.row < grid.size() && p.col < grid[0].size());
}

bool Puzzle::Square::isTree(Point p) const
{
	return grid[p.row][p.col] == '#';
}

long long Puzzle::solvePart2() const
{
	vector<Square> visited;
	int num_of_squares = 0;
	for (unsigned int row = 0; row < lines.size(); row++)
	{
		for (unsigned int col = 0; col < lines[row].size(); col++)
		{
			unsigned int distance = 1;
			while (true)
			{
				Square square(lines, Point(row, col), distance);
				if (!square.isInsideGrid())
					break;
				
				if (square.isFilledWithTrees() && find(visited.begin(), visited.end(), square) == visited.end())
				{
					visited.push_back(square);
					num_of_squares++;
				}
			
				// Check All rotations	
				while (true)
				{
					square.rotate();
					if (!square.isInsideGrid())
						break;
					
					if (square.isFilledWithTrees() && find(visited.begin(), visited.end(), square) == visited.end())
					{
						num_of_squares++;
						visited.push_back(square);
					}
				}

				distance++;
			}
		}
	}

	return num_of_squares;
}

void Puzzle::Square::rotate()
{
	A.col++;
	B.row++;
	C.row--;
	D.col--;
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
