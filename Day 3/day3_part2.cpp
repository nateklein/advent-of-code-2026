#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

int main() {
    vector<vector<char>> grid;
    ifstream inputFile("input.txt");
    string line;
    while (getline(inputFile, line)) {
        vector<char> row(line.begin(), line.end());
        grid.push_back(row);
    }
    inputFile.close();

    int squares = 0;
    for (int row = 0 ; row < grid.size() ; row++) {
        for (int col = 0 ; col < grid.at(0).size() ; col++) {
            char ch = grid.at(row).at(col);
            if (ch == '#') {
                int max_side = min(grid.size() - row, grid.at(row).size() - col);
                for (int s = 1 ; s < max_side ; s++) {
                    if (grid.at(row+s).at(col+s) == '#' && grid.at(row).at(col+s) == '#' && grid.at(row+s).at(col) =='#') {
                        squares++;
                    }
                }
            }
        }
    }

    cout << squares << endl;
    return 0;
}