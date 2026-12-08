#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

int main() {
    int counts[1000] = {0};
    ifstream inputFile("input.txt");
    string id_str;
    while (getline (inputFile, id_str)) {
        int id = stoi(id_str);
        counts[id] = counts[id] + 1;
        cout << counts[id] << endl;
    }
    inputFile.close();
    
    int final = 1;
    for (int i=0; i < 3; i++) {
        auto max_it = max_element(counts, counts+1000);
        int max_idx = max_it - counts;
        final = final * max_idx;
        counts[max_idx] = 0;
    }

    cout << final << endl;
    return final;
}