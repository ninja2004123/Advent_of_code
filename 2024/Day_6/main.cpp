#include <bits/stdc++.h>

using namespace std;

#define GREEN "\x1B[36m"
#define RESET "\x1B[37m"

#define ll long long


int main() {
    vector<string> grid_original;


    string line;
    while (cin >> line) {
        grid_original.push_back(line);
    }   

    pair<int, int> guard;
    for (int i = 0; i < grid_original.size(); i++)
    {
        for (int j = 0; j < grid_original[i].size(); j++) {
            if (grid_original[i][j] == '^' || grid_original[i][j] == '>' || grid_original[i][j] == '<' || grid_original[i][j] == 'V')
            {
                guard.first = i;
                guard.second = j;
            }
        }
    }

    pair<int, int> guard_start = guard;

    int iterations;
    int sum = 0;
    for (int i = 0; i < grid_original.size(); i++)
    {
        for (int j = 0; j < grid_original[0].size(); j++)
        {
            if (grid_original[i][j] != '^' && grid_original[i][j] != '>' && grid_original[i][j] != 'V' && grid_original[i][j] != '<' && grid_original[i][j] != '#')
            { 
                vector<string> grid = grid_original;
                grid[i][j] = '#';

                iterations = 10000;
                guard = guard_start;
                while (guard.first > 0 && guard.first < grid.size()-1 && guard.second > 0 && guard.second < grid[0].size()-1 && iterations > 0) {
                    iterations--;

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

                grid[i][j] = '.';
                
                
                if (iterations == 0)
                    sum++;
            }
            
        }
    }


    cout << sum << endl;

    return 0;
}
