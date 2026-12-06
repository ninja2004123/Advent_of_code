#include "Puzzle.h"

#include "Input.h"

#include <queue>

using std::queue;
using std::set;
using std::stoi;
using std::string;
using std::vector;

void Puzzle::parse(std::istream &input)
{
	/*
     * Input format: light-connection1,connection2,...
     * Example: 6-9,8 means light 6 is connected to lights 9 and 8.
     */
	for (string line : Input::lines(input))
	{
		auto parts = Input::words(line, '-');

		if (parts.size() != 2)
			return;

		uint32_t light = stoi(parts[0]);
		
		for (const auto &connection : Input::words(parts[1], ','))
		{
			uint32_t connected_light = std::stoi(connection);

			light_connections[light].insert(connected_light);
			light_connections[connected_light].insert(light);
		}
	}
}

std::set<uint32_t> Puzzle::getCornerLights() const
{
	std::set<uint32_t> corner_lights;
	
	for (auto const& [light, connections] : light_connections)
	{
		// Corners only have two neighbours
		if (connections.size() == 2)
			corner_lights.insert(light);
	}

	return corner_lights;
}
	
std::map<uint32_t, std::set<uint32_t>> Puzzle::getLightConnections() const
{
	return light_connections;
}

uint64_t Puzzle::solvePart1() const
{
	queue<uint32_t> queue;
	set<uint32_t> visited;

	for (auto corner : getCornerLights())
	{
		queue.push(corner);
	}
	
	uint32_t  last_visited_light;
	while (!queue.empty())
	{
		auto current_light = queue.front();
		queue.pop();

		if (!visited.insert(current_light).second)
			continue;
		
		last_visited_light = current_light;
		for (const auto &neighbour : light_connections.at(current_light))
		{
			queue.push(neighbour);
		}

	}

	return last_visited_light;
}

uint64_t Puzzle::solvePart2() const
{
	return 0;
}
