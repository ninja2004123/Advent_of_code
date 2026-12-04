#include "Puzzle.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <queue>
#include <iostream>

using namespace std;

void Puzzle::parsePart1(const std::string &path)
{
	barcodes  = readLines(path);
}

void Puzzle::parsePart2(const std::string &path)
{
	barcodes  = readLines(path);
}

long long Puzzle::solvePart1() const
{
	long long sum = 0;
	for (string barcode : barcodes)
		sum += find_smallest_repeating_sequence_that_makes_up(barcode).size();

	return sum;
}

string Puzzle::find_smallest_repeating_sequence_that_makes_up(string barcode) const
{
	queue<string> queue;

	queue.push("");
	while (!queue.empty())
	{
		string smallest_repeating_sequence = queue.front();
		queue.pop();

		string recreation = extend_sequence_to_length(smallest_repeating_sequence, barcode.size());
		if (areIdentical(barcode, recreation))
			return smallest_repeating_sequence;
		
		if (smallest_repeating_sequence.size() >= barcode.size())
			continue;

		char symbol = barcode[smallest_repeating_sequence.size()];	
		if (symbol == '?')
		{
			vector<char> options = {'r', 'o', 'g', 'b', 'y', 'v'};
			for (char option : options)
				queue.push(smallest_repeating_sequence + option);
		}
		else
		{
			queue.push(smallest_repeating_sequence + symbol);
		}
	}

	return barcode;
}

string Puzzle::extend_sequence_to_length(string sequence, size_t length) const
{
	if (sequence == "")
		return "";

	string result = "";
	while (result.size() < length)
		result += sequence;
	
	result.resize(length);
	return result;
}

bool Puzzle::areIdentical(string broken_barcode, string new_barcode) const
{
	if (broken_barcode.size() != new_barcode.size())
		return false;

	for (unsigned int i = 0; i < broken_barcode.size(); i++)
	{
		if (broken_barcode[i] != new_barcode[i] && broken_barcode[i] != '?')
			return false;
	}

	return true;
}

long long Puzzle::solvePart2() const
{
	string big_barcode = "";
	for (string barcode : barcodes)
		big_barcode += barcode;

	return find_smallest_repeating_sequence_that_makes_up(big_barcode).size();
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

void Puzzle::setBarcodes(vector<string> barcodes)
{
	this->barcodes = barcodes;
}
