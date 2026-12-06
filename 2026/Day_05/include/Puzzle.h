#pragma once

#include <cstdint>
#include <fstream>
#include <istream>
#include <string>
#include <vector>

class Puzzle
{
public:
	enum class Operation
	{
		Append,
		Multiply,
		Divide,
		Replace,
		Oct,
		Bksp
	};

	struct Instruction
	{
		Operation operation;
		int32_t a = 0;
		int32_t b = 0; // Only used by Replace.
	};

	static Instruction parseButton(const std::string &button);

	// Throws std::runtime_error if the file cannot be opened.
	static std::ifstream openInput(const std::string &path);

	std::vector<std::string> parsePart1(std::istream &input);
	std::vector<std::string> parsePart2(std::istream &input);

	uint64_t solvePart1() const;
	uint64_t solvePart2() const;

public:
	class Microwave
	{
	public:
		Microwave() = default;
		explicit Microwave(uint64_t start) : displayed_number(start) {}

		void press(const Instruction &instruction);
		void append(int32_t A);
		void multiply(int32_t A);
		void divide(int32_t A);
		void replace(int32_t A, int32_t B);
		void oct();
		void bksp();

		uint64_t getDisplayedNumber() const;
		
	private:
		uint64_t displayed_number = 0;
	};

public:
	Microwave microwave;

private:
	std::vector<std::string> buttons; // Filled by parsePart1.
};
