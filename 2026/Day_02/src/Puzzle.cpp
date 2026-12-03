#include "Puzzle.h"

#include <fstream>
#include <stdexcept>
#include <map>
#include <algorithm>

using namespace std;

void Puzzle::parsePart1(const string &path)
{
	lines = readLines(path);
	setRobotProgram(lines[0]);
}

void Puzzle::parsePart2(const string &path)
{
	lines = readLines(path);
}

long long Puzzle::solvePart1() const
{
	map<char, int> distance_from_red_to = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

	long long sum = 0;
	char previous= '\0';
	for (char current : robot_program)
	{
		if (distance_from_red_to[current] > distance_from_red_to[previous])
		{
			sum += (distance_from_red_to[current] - distance_from_red_to[previous]);
		}
		else
		{
			sum += (6 - distance_from_red_to[previous] + distance_from_red_to[current]);
		}
		previous = current;
	}
	return sum;
}

long long Puzzle::solvePart2() const
{
	map<char, int> distance_from_red_to = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

	distance_from_red_to['r'] = 6;
	string optimized_robot_program = robot_program;
	sort(optimized_robot_program.begin(), optimized_robot_program.end(),
			[&distance_from_red_to](const char &a, const char &b) {

				return distance_from_red_to[a] > distance_from_red_to[b];

			}
	);
	distance_from_red_to['r'] = 0;

	long long sum = 0;
	char previous= '\0';
	for (char current : optimized_robot_program)
	{
		if (distance_from_red_to[current] > distance_from_red_to[previous])
		{
			sum += (distance_from_red_to[current] - distance_from_red_to[previous]);
		}
		else
		{
			sum += (6 - distance_from_red_to[previous] + distance_from_red_to[current]);
		}
		previous = current;
	}
	return sum;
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

void Puzzle::setRobotProgram(string robot_program)
{
	this->robot_program = robot_program;
}
