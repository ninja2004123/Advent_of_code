#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace std::chrono;

#define ll unsigned long long


int main() {
	vector<int> file_system;	
	vector<pair<int, int>> id_block;
	int ID = 0;
	char file;
	bool is_free_space = false;
	while(cin >> file)
	{
		if (is_free_space)
		{
			for (int i = 0; i < file - '0'; i++)
				file_system.push_back(-1);
			id_block.push_back({-1, file - '0'});
		}
		else
		{
			for (int i = 0; i < file - '0'; i++)	
				file_system.push_back(ID);	
			id_block.push_back({ID, file - '0'});
			ID++;
		}

		is_free_space = !is_free_space;
	}

	int left = 0;
	int right = file_system.size()-1;

	while (left < right)
	{
		while (left < file_system.size() && file_system[left] != -1)
			left++;

		while (right > 0 && file_system[right] == -1)
			right--;

		if (left >= right)
			break;

		swap(file_system[left], file_system[right]);
	}
	
	ll part_1 = 0;
	for (int i = 0; i < file_system.size(); i++)
	{
		if (file_system[i] == -1)
			continue;
		part_1 += (i * (ll) file_system[i]);
	}

	cout << "Part 1: " << part_1 << endl;


	auto start = high_resolution_clock::now();
	ID--;
	while (ID >= 0)
	{
		int right = id_block.size() - 1;
		while (id_block[right].first != ID)
			right--;
		ID--;

		for (int i = 0; i < right; i++)
		{
			if (id_block[i].first == -1 && id_block[i].second >= id_block[right].second)
			{
				id_block[i].second -= id_block[right].second;
				pair<int, int> tmp = id_block[right];
				id_block[right].first = -1;
				id_block.insert(id_block.begin()+i, tmp);
				break;
			}
		}	
	}
	

	ll part_2 = 0;
	int index = 0;
	for (auto i : id_block)
	{
		if (i.first == -1)
		{
			index += i.second;
			continue;	
		}

		for (int j = 0; j < i.second; j++)
		{
			part_2 += (index * i.first);
			index++;
		}
	}

	cout << "Part 2: " << part_2 << endl;
	auto stop = high_resolution_clock::now();

	auto duration = duration_cast<microseconds>(stop - start);
	cout << "Execution Time: " << duration.count() / 1000.0 << endl;

	return 0;
}

	
