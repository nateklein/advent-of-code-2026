#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <sstream>

using namespace std;

map<int, set<int>> reduceGrid(map<int, set<int>> grid) {

    set<int> removed_ids;
    for (const auto& pair : grid) {
        if (pair.second.size() < 4) {
            removed_ids.insert(pair.first);
        }
    }

    for (int id : removed_ids) {
        grid.erase(id);
    }

    for (const auto& pair : grid) {
        for (int key : removed_ids) {
            grid[pair.first].erase(key);
        }
    }

    return grid;
}

vector<int> splitByComma(const string& str) {
    vector<int> tokens;
    stringstream ss(str);
    string item;

    // Read characters up to each comma
    while (getline(ss, item, ',')) {
        tokens.push_back(stoi(item));
    }

    return tokens;
}

int main() {

    map<int, set<int>> grid;
    string connection;
    ifstream inputFile("input.txt");
    while (getline(inputFile, connection)) {
        int id = stoi(connection.substr(0, connection.find("-")));
        vector<int> conns = splitByComma(connection.substr(connection.find("-")+1, connection.length()));
        grid[id].insert(conns.begin(), conns.end());
        for (int i : conns) {
            grid[i].insert(id);
        }
    }
    inputFile.close();

    map<int, set<int>> reduced_grid = reduceGrid(grid);
    while (reduced_grid.size() > 1) {
        reduced_grid = reduceGrid(reduced_grid);
    }

    for (const auto& pair : reduced_grid) {
        cout << pair.first << endl;
    }

    return 0;
}