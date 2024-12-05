#include <iostream>
#include <vector>
#include <map>
#include <bits/stdc++.h>

using namespace std;

#define GREEN "\x1B[36m"
#define RESET "\x1B[37m"

#define ll long long

int is_correct(vector<ll> &nums, map<ll, vector<ll>> &rules)
{
    vector<ll> visited;
    for (int i = 0; i < nums.size(); i++) {
        visited.push_back(nums[i]);
        for (ll past : rules[nums[i]])
            if (count(visited.begin(), visited.end(), past) > 0)
                return i;
    }

    return -1;
}

int main() {
    map<ll, vector<ll>> rules;

    ll sum_part_1 = 0;
    ll sum_part_2 = 0;
    string line;
    while (cin >> line) {
        if (count(line.begin(), line.end(), '|') > 0) {
            stringstream ss(line);
            string t;
            ll input[2];
            int i = 0;
            while (getline(ss, t, '|'))
            {
                input[i++] = stol(t);
            }


            rules[input[0]].push_back(input[1]);
        }
        else if (count(line.begin(), line.end(), ',') > 0) {
            vector<ll> nums;

            stringstream ss(line);
            string t;
            while (getline(ss, t, ','))
            {
                nums.push_back(stol(t));
            }

            if (is_correct(nums, rules) == -1) { 
                sum_part_1 += nums[nums.size() / 2];
            } else {
                int index = is_correct(nums, rules);
                while (index != -1)
                {
                    for (int i = 0; i < index; i++)
                    {
                        for (int j = 0; j < rules[nums[index]].size(); j++)
                            if (nums[i] == rules[nums[index]][j])
                            {
                                swap(nums[i], nums[index]);
                            }
                    }
                    index = is_correct(nums, rules);
                }

                sum_part_2 += nums[nums.size() / 2];
            }
        }
    }

    cout << sum_part_1 << endl;
    cout << sum_part_2 << endl;


    return 0;
}