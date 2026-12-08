#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main() {

    ifstream inputFile("input.txt");
    string button_string;
    getline(inputFile, button_string);
    inputFile.close();

    

    return 0;
}