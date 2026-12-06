#pragma once

#include <cstdint>
#include <fstream>
#include <istream>
#include <limits>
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

	// Largest number the four-digit screen can show.
	static constexpr uint64_t kDisplayLimit = 9999;

	static Instruction parseButton(const std::string &button);

	// Throws std::runtime_error if the file cannot be opened.
	static std::ifstream openInput(const std::string &path);

	const std::vector<Instruction> &parse(std::istream &input);

	uint64_t solvePart1() const;
	uint64_t solvePart2() const;

public:
	class Microwave
	{
	public:
		Microwave() = default;
		explicit Microwave(uint64_t start, uint64_t max = std::numeric_limits<uint64_t>::max())
			: displayed_number(start), max_number(max) {}

		void press(const Instruction &instruction);
		uint64_t getDisplayedNumber() const;

	private:
		void append(int32_t A);
		void multiply(int32_t A);
		void divide(int32_t A);
		void replace(int32_t A, int32_t B);
		void oct();
		void bksp();

		uint64_t displayed_number = 0;
		uint64_t max_number = std::numeric_limits<uint64_t>::max();
	};

private:
	std::vector<Instruction> buttons; // Filled by parse.
};
