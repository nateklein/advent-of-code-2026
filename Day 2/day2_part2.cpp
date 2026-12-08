#include <iostream>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

int main() {

    int dist[6] = {1,2,3,4,5,6};
    char colors[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    
    string moves;
    int total = 0;
    int shift = 0;
    int idx = 0;
    char curr = 'r';

    ifstream inputFile("input.txt");
    getline(inputFile, moves);
    inputFile.close();
    
    string transitions = "";
    for (char color : colors) {
        if (moves.find(color) != string::npos) {
            transitions += color;
        }
    }
    for (char ch : transitions) {
        switch (curr) {
            case 'r':
                shift = 5;
                break;
            case 'o':
                shift = 4;
                break;
            case 'y':
                shift = 3;
                break;
            case 'g':
                shift = 2;
                break;
            case 'b':
                shift = 1;
                break;
            case 'v':
                shift = 0;
                break;
        }

        switch (ch) {
            case 'r':
                idx = 0;
                break;
            case 'o':
                idx = 1;
                break;
            case 'y':
                idx = 2;
                break;
            case 'g':
                idx = 3;
                break;
            case 'b':
                idx = 4;
                break;
            case 'v':
                idx = 5;
                break;
        }
        rotate(dist, dist + shift, dist + 6);
        total = total + dist[idx];
        rotate(dist, dist + (6-shift), dist + 6);
        curr = ch;
    }
    total = total + 6*(moves.length() - 5);

    cout << total << endl;
    return 0;
}