#include <bits/stdc++.h>

using namespace std;

#define GREEN "\x1B[36m"
#define RESET "\x1B[37m"

#define ll long long


int main() {
    vector<string> grid;


    string line;
    while (cin >> line) {
        grid.push_back(line);
    }   

    pair<int, int> guard;
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == '^' || grid[i][j] == '>' || grid[i][j] == '<' || grid[i][j] == 'V')
            {
                guard.first = i;
                guard.second = j;
            }
        }
    }

    
    while (guard.first > 0 && guard.first < grid.size()-1 && guard.second > 0 && guard.second < grid[0].size()-1) {
        if (grid[guard.first][guard.second] == '^') {
            if (grid[guard.first-1][guard.second] != '#')
            {
                grid[guard.first-1][guard.second] = '^';
                grid[guard.first][guard.second] = 'X';
                guard.first--;
            }
            else
            {
                grid[guard.first][guard.second] = '>';
            }
        }
        else if (grid[guard.first][guard.second] == '>')
        {
            if (grid[guard.first][guard.second+1] != '#')
            {
                
                grid[guard.first][guard.second+1] = '>';
                grid[guard.first][guard.second] = 'X';
                guard.second++;
            }
            else
            {
                grid[guard.first][guard.second] = 'V';
            }
        }
        else if (grid[guard.first][guard.second] == 'V')
        {
            if (grid[guard.first+1][guard.second] != '#')
            {
                
                grid[guard.first+1][guard.second] = 'V';
                grid[guard.first][guard.second] = 'X';
                guard.first++;
            }
            else
            {
                grid[guard.first][guard.second] = '<';
            }
        }
        else if (grid[guard.first][guard.second] == '<')
        {
            if (grid[guard.first][guard.second-1] != '#')
            {
                
                grid[guard.first][guard.second-1] = '<';
                grid[guard.first][guard.second] = 'X';
                guard.second--;
            }
            else
            {
                grid[guard.first][guard.second] = '^';
            }
        } 
    }

    int sum = 0;
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid[0].size(); j++)
        {
            if (grid[i][j] == 'X')
                sum++;
        }
    }

    cout << sum+1 << endl;

    return 0;
}
