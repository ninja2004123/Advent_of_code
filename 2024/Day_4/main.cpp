#include <iostream>
#include <vector>

using namespace std;

#define GREEN "\x1B[36m"
#define RESET "\x1B[37m"

int main() {
    vector<string> grid;
    string line_of_input;
    while (cin >> line_of_input)
    {
        grid.push_back(line_of_input);    
    }
    

    int part_1_answer = 0;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            string row, col, main_dig, second_dig;

            for (int k = 0; k <= 3; k++) {
                if (j+k < grid[i].size())
                    row += grid[i][j+k];
                
                if (i+k < grid.size())
                    col += grid[i+k][j];
                
                if (i + k < grid.size() && j + k < grid[i].size())
                    main_dig += grid[i+k][j+k];

                if (i + k < grid.size() && j + 3 - k < grid[i].size())
                    second_dig += grid[i+k][j+3-k];
            }

            if (row == "XMAS" || row == "SAMX")
                part_1_answer++;
            
            if (col == "XMAS" || col == "SAMX")
                part_1_answer++;
            
            if (main_dig == "XMAS" || main_dig == "SAMX")
                part_1_answer++; 

            if (second_dig == "XMAS" || second_dig == "SAMX")
                part_1_answer++;
        }
    }

    cout << "Part 1: " << part_1_answer << endl;

    return 0;
}