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

	void setBarcodes(std::vector<std::string> barcodes);

private:
	std::string extend_sequence_to_length(std::string sequence, size_t length) const;
	std::string find_smallest_repeating_sequence_that_makes_up(std::string barcode) const;
	bool areIdentical(std::string broken_barcode, std::string new_barcode) const;
	std::string replace_wildcards_with_upcoming_letter_if_exists(std::string sequence_with_wildcards, std::string barcode) const;

private:
	static std::vector<std::string> readLines(const std::string &path);

	std::vector<std::string> barcodes;
};
