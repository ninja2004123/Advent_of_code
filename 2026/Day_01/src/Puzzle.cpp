#include "Puzzle.h"

#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <map>

using namespace std;

void Puzzle::parsePart1(const string &path)
{
	lines = readLines(path);
}

void Puzzle::parsePart2(const string &path)
{
	lines = readLines(path);
}

string Puzzle::solvePart1() const
{
	return to_string( multiplyItems(identifyMostCommonItems()) );
}

vector<long long> Puzzle::identifyMostCommonItems() const
{
	vector<long long> items;
	map<long long, int> count_of;

	for (const auto &item_str : lines)
	{
		long long item = stol(item_str);

		if (count_of[item] == 0)
			items.push_back(item);

		count_of[item]++;
	}

	stable_sort(items.begin(), items.end(),
			[&count_of](long long a, long long b) { return count_of[a] > count_of[b]; }
	);

	if (items.size() > 3)
		items.resize(3);

	return items;
}

long long Puzzle::multiplyItems(const vector<long long> &items) const
{
	long long product = 1;
	for (auto item : items)
		product *= item;
	return product;
}

string Puzzle::solvePart2() const
{
	return to_string( multiplyItems( identifyLeastCommonItems() ));
}

vector<long long> Puzzle::identifyLeastCommonItems() const
{
	vector<long long> items;
	map<long long, int> count_of;

	for (const auto &item_str : lines)
	{
		long long item = stol(item_str);

		if (count_of[item] == 0)
			items.push_back(item);

		count_of[item]++;
	}

	stable_sort(items.begin(), items.end(),
			[&count_of](long long a, long long b) { return count_of[a] < count_of[b]; }
	);

	if (items.size() > 3)
		items.resize(3);

	return items;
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

