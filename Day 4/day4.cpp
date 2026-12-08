#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

bool isPrintable(string inst_str, string barcode) {
    for (int i=0 ; i < barcode.length() ; i++) {
        char c = barcode[i];
        char inst = inst_str[i % inst_str.length()];
        if (c != '?' && inst == '?') {
            string str{c};
            inst_str.replace(i % inst_str.length(), 1, str);
            return isPrintable(inst_str, barcode);
        } else if (c != '?' && c != inst) {
            return false;
        }
    }
    return true;
}

int getMinInstructions(string barcode) {
    int min_instructions = 0;
    bool printable = false;
    while (!printable) {
        min_instructions++;
        string inst = barcode.substr(0, min_instructions);
        printable = isPrintable(inst, barcode);
    }

    cout << min_instructions << endl;
    return min_instructions;
}

int main() {

    vector<string> barcodes;
    ifstream inputFile("input.txt");
    string code;
    while (getline(inputFile, code)) {
        barcodes.push_back(code);
    }
    inputFile.close();

    int total = 0;
    for (string barcode : barcodes) {
        total += getMinInstructions(barcode);
    }

    cout << total << endl;
    return 0;
}