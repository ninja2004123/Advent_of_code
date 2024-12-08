#include <iostream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

#define ll unsigned long long

int main() {
	ll part_1 = 0;

	vector<string> grid;

	string line;
	while (cin >> line)
	{
		grid.push_back(line);
	}

	map<char, vector<pair<int, int>>> antena_locations;
	for (int i = 0; i < grid.size(); i++) 
	{
		for (int j = 0; j < grid[0].size(); j++) {
			if (grid[i][j] != '.')
			{
				antena_locations[grid[i][j]].push_back({i, j});
			}
		}
	}
	/*
	set<pair<int, int>> unique_antinodes;
	for (auto antenas_key_value : antena_locations)
	{
		vector<pair<int, int>> antena = antenas_key_value.second;
		for (int i = 0; i < antena.size(); i++)
		{
			for (int j = 0; j < antena.size(); j++)
			{
				if (i == j)	continue;

				int x_pos = antena[i].first + (antena[i].first - antena[j].first);
				int y_pos = antena[i].second + (antena[i].second - antena[j].second);
				pair<int, int> antinode = {x_pos, y_pos};
			
				if (antinode.first >= 0 && antinode.first < grid.size() && antinode.second >= 0 && antinode.second < grid[0].size())
				{
					unique_antinodes.insert(antinode);
				}
			}
		}
	}
	*/


	set<pair<int, int>> unique_antinodes;
	for (auto antenas_key_value : antena_locations)
	{
		vector<pair<int, int>> antena = antenas_key_value.second;
		for (int i = 0; i < antena.size(); i++)
		{
			for (int j = 0; j < antena.size(); j++)
			{
				if (i == j)	continue;

				int distance_x = (antena[i].first - antena[j].first);
				int distance_y = (antena[i].second - antena[j].second);
				
				int multiplier = 0;

				pair<int, int> antinode = {antena[i].first + distance_x * multiplier, antena[i].second + distance_y * multiplier};
				while (antinode.first >= 0 && antinode.first < grid.size() && antinode.second >= 0 && antinode.second < grid[0].size())
				{
					unique_antinodes.insert(antinode);
					multiplier++;
					antinode = {antena[i].first + distance_x * multiplier, antena[i].second + distance_y * multiplier};
				}
			
			}
		}
	}




	cout << "\n\n\n";
	for (auto antinode : unique_antinodes)
		grid[antinode.first][antinode.second] = '#';
	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid.size(); j++)
		{
			cout << grid[i][j];	
		}
		cout << endl;
	}	
	
	cout << "Part 1: " << unique_antinodes.size() << endl;

	return 0;
}

	
