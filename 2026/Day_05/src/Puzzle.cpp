#include "Puzzle.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <queue>
#include <set>
#include <utility>

std::ifstream Puzzle::openInput(const std::string &path)
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("Cannot open " + path);
	}
	return file;
}

const std::vector<Puzzle::Instruction> &Puzzle::parse(std::istream &input)
{
	buttons.clear();
	for (std::string button; input >> button; )
	{
		buttons.push_back(parseButton(button));
	}

	return buttons;
}

uint64_t Puzzle::solvePart1() const
{
	uint64_t sum = 0;

	std::queue<std::pair<uint64_t, uint8_t>> queue;
	std::set<uint64_t> visited;

	queue.push({0, 0});
	while (!queue.empty())
	{
		const auto [number, depth] = queue.front();
		queue.pop();

		if (depth > 3)
			continue;

		if (!visited.insert(number).second)
			continue;

		sum += number;

		for (const auto &button : buttons)
		{
			Microwave next(number);
			next.press(button);
			queue.push({next.getDisplayedNumber(), depth + 1});
		}
	}

	return sum;
}

uint64_t Puzzle::solvePart2() const
{
	uint64_t sum = 0;

	std::queue<uint64_t> queue;
	std::set<uint64_t> visited;

	queue.push(0);
	while (!queue.empty())
	{
		const auto number = queue.front();
		queue.pop();

		if (!visited.insert(number).second)
			continue;

		sum += number;

		for (const auto &button : buttons)
		{
			Microwave next(number, kDisplayLimit);
			next.press(button);
			queue.push(next.getDisplayedNumber());
		}
	}

	return sum;
}

void Puzzle::Microwave::append(int32_t A)
{
	displayed_number *= 10;
	displayed_number += A;
}

void Puzzle::Microwave::multiply(int32_t A)
{
	displayed_number *= A;
}

void Puzzle::Microwave::divide(int32_t A)
{
	displayed_number /= A;
}

void Puzzle::Microwave::replace(int32_t A, int32_t B)
{
	std::string str_displayed_number = std::to_string(displayed_number);
	char char_A = A + '0';
	char char_B = B + '0';

	std::replace(str_displayed_number.begin(), str_displayed_number.end(), char_A, char_B);

	displayed_number = std::stoull(str_displayed_number);
}

void Puzzle::Microwave::oct()
{
	std::ostringstream octal_displayed_number;
	octal_displayed_number << std::oct << displayed_number;
	
	displayed_number = std::stoull(octal_displayed_number.str());
}

void Puzzle::Microwave::bksp()
{
	displayed_number /= 10;
}


Puzzle::Instruction Puzzle::parseButton(const std::string &button)
{
	std::string operation = button.substr(1, button.size()-2);
	
	if (operation == "bksp")
	{
		return Puzzle::Instruction(Puzzle::Operation::Bksp);
	}

	if (operation == "oct")
	{
		return Puzzle::Instruction(Puzzle::Operation::Oct);
	}

	if (operation[0] == '*')
	{
		return Puzzle::Instruction(Puzzle::Operation::Multiply, std::stoi(operation.substr(1)));
	}
	
	if (operation[0] == '/')
	{
		return Puzzle::Instruction(Puzzle::Operation::Divide, std::stoi(operation.substr(1)));
	}

	const auto arrow = operation.find("->");
	if (arrow != std::string::npos)
	{
		return Puzzle::Instruction(
				Puzzle::Operation::Replace,
				std::stoi(operation.substr(0, arrow)),
				std::stoi(operation.substr(arrow+2))
			);
	}

	return Puzzle::Instruction(Puzzle::Operation::Append, std::stoi(operation));
}

void Puzzle::Microwave::press(const Instruction &instruction)
{
	uint64_t backup = displayed_number;
	switch(instruction.operation)
	{
		case Operation::Append:
			append(instruction.a);
			break;

		case Operation::Multiply:
			multiply(instruction.a);
			break;

		case Operation::Divide:
			divide(instruction.a);
			break;

		case Operation::Replace:
			replace(instruction.a, instruction.b);
			break;
		
		case Operation::Oct:
			oct();
			break;
		
		case Operation::Bksp:
			bksp();
			break;
	}
	
	if (displayed_number > max_number)
		displayed_number = backup;
}

uint64_t Puzzle::Microwave::getDisplayedNumber() const
{
	return displayed_number;
}
