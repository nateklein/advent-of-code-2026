#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <regex>
#include <set>
#include <numeric>

using namespace std;

string toOct(int n) {
    if (n == 0) return "0";
    
    string octal = "";
    while (n > 0) {
        octal += std::to_string(n % 8);
        n /= 8;
    }
    
    std::reverse(octal.begin(), octal.end());
    return octal;
}

string applyButton(string input, string button) {
    regex divide_pattern(R"(/\d)");
    regex mult_pattern(R"(\*\d)");
    regex replace_pattern(R"(\d->\d)");
    regex digit_pattern(R"(^\d+$)");
    if (regex_match(button, divide_pattern)) {
        int init_val = stoi(input);
        int button_val = stoi(button.substr(1));
        return to_string(init_val / button_val);
    } else if (regex_match(button, mult_pattern)) {
        int init_val = stoi(input);
        int button_val = stoi(button.substr(1));
        return to_string(init_val * button_val);
    } else if (regex_match(button, digit_pattern)) {
        return input + button;
    } else if (regex_match(button, replace_pattern)) {
        char old_num = button.at(0);
        char new_num = button.at(3);
        replace(input.begin(), input.end(), old_num, new_num);
        return input;
    } else if (button == "oct") {
        return toOct(stoi(input));
    } else if (button == "bksp") {
        input.pop_back();
        if (input == "") {
            input = "0";
        }
        return input;
    }
}

int main() {

    ifstream inputFile("input.txt");
    vector<string> buttons;
    string button_text = "";
    char ch;
    while (inputFile.get(ch)) {
        if (ch == '[') {
            button_text = "";
        } else if (ch == ']') {
            buttons.push_back(button_text);
        } else {
            button_text += ch;
        }
    }
    inputFile.close();

    vector<string> starts;
    regex digit_pattern(R"(^\d+$)");
    regex replace_zero_pattern(R"(0->\d)");
    for (string b : buttons) {
        if (regex_match(b, digit_pattern) || regex_match(b, replace_zero_pattern)) {
            starts.push_back(b);
        }
    }

    set<int> results = {0};
    for (string first_button : starts) {
        for (string second_button : buttons) {
            for (string third_button : buttons) {
                int result = stoi(applyButton(applyButton(applyButton("0", first_button), second_button), third_button));
                results.insert(result);
            }
        }
    }

    int sum = accumulate(results.begin(), results.end(), 0);
    cout << sum << endl;
    return 0;
}