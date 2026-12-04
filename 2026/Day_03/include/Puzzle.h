#pragma once

#include <string>
#include <vector>
#include <iostream>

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
	static std::vector<std::string> readLines(const std::string &path);

	std::vector<std::string> lines;

public:	
	struct Point
	{
		unsigned int row;
		unsigned int col;

		bool operator==(const Point &) const;
	};

	class Square
	{
	public:
		Square(const std::vector<std::string> &grid, Point topLeft, unsigned int distance);

		bool isInsideGrid() const;
		bool isFilledWithTrees() const;
		bool operator==(const Square &other) const;
		void rotate();
		// Temporary debug helper: draws the corners as '#' on a grid-sized map.
		// Corners outside the grid are not shown.
		void printGrid() const
		{
			for (unsigned int row = 0; row < grid.size(); row++)
			{
				for (unsigned int col = 0; col < grid[row].size(); col++)
				{
					const Point p{row, col};
					const bool isCorner = p == A || p == B || p == C || p == D;
					std::cout << (isCorner ? '#' : '.');
				}
				std::cout << std::endl;
			}
			std::cout << "________________________________________" << std::endl;
		}
		void print()
		{
			std::cout << "{" << A.row << ", " << A.col << "}" << std::endl;
			std::cout << "{" << B.row << ", " << B.col << "}" << std::endl;
			std::cout << "{" << C.row << ", " << C.col << "}" << std::endl;
			std::cout << "{" << D.row << ", " << D.col << "}" << std::endl;
			std::cout << "________________________________________" << std::endl;
		}
	
	private:	
		const std::vector<std::string> &grid;
		Point A, B, C, D;

	private:
		bool isPointInsideGrid(Point p) const;
		bool isTree(Point p) const;
	};
};
