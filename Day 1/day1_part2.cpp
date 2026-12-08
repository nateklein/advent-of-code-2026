#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

int main() {
    int max_int = numeric_limits<int>::max();
    int counts[1000];
    fill(counts, counts+1000, max_int);
    ifstream inputFile("input.txt");
    string id_str;
    while (getline (inputFile, id_str)) {
        int id = stoi(id_str);
        if (counts[id] == max_int) {
            counts[id] = 0;
        }
        counts[id] = counts[id] + 1;
    }
    inputFile.close();
    
    int final = 1;
    for (int i=0; i < 3; i++) {
        auto min_it = min_element(counts, counts+1000);
        int min_idx = min_it - counts;
        final = final * min_idx;
        counts[min_idx] = max_int;
    }

    cout << final << endl;
    return final;
}