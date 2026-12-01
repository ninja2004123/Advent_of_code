#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

#define ll unsigned long long

ll combine_digits(ll num1, ll num2) {
	string num1_str = to_string(num1);
	string num2_str = to_string(num2);

	for (char c : num2_str)
		num1_str += c;	

	try {
		return stoi(num1_str);
	} catch (out_of_range e ) { return 0; } 
}

ll try_to_solve(ll test, vector<ll> nums, int index, ll sum) {
	if (sum > test)
		return 0;

	if (index == nums.size()) 
	{
		return (sum == test) ? sum : 0;
	}

	return max(try_to_solve(test, nums, index+1, sum + nums[index]),
				max(try_to_solve(test, nums, index+1, sum * nums[index]),
					try_to_solve(test, nums, index+1, combine_digits(sum, nums[index]))));
}

int main() {
	ll part_1 = 0;
	
	string line;
	while(true)
	{
		getline(cin, line);
		if (line == "S")
			break;

		stringstream ss(line);
		string t;

		getline(ss, t, ':');
		ll test = stol(t);
		

		vector<ll> nums;
	    while (getline(ss, t, ' ')) {
			try
			{
				nums.push_back(stol(t));
			}
			catch (invalid_argument e) {};
		}

		part_1 += try_to_solve(test, nums, 1, nums[0]);		
	}

	cout << "Part 1: " << part_1 << endl;

	return 0;
}

	
