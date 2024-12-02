#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


int main() {
    vector<long long> left_nums;
    vector<long long> right_nums;

    long long left_num;
    long long right_num;
    while (cin >> left_num && cin >> right_num) {
        left_nums.push_back(left_num);
        right_nums.push_back(right_num);
    }

    sort(left_nums.begin(), left_nums.end());
    sort(right_nums.begin(), right_nums.end());
    
    // Part 1:
    long long difference = 0;
    for (int i = 0; i < left_nums.size(); i++) {
        difference += abs(left_nums[i] - right_nums[i]);
    }

    cout << "Part 1: " << difference << endl;

    // Part 2:
    long long sum = 0;
    for (int i = 0; i < left_nums.size(); i++) {
        sum += (left_nums[i] * count(right_nums.begin(), right_nums.end(), left_nums[i]));
    }

    cout << "Part 2: " << sum << endl;

    return 0;
}