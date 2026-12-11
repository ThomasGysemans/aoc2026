#include <assert.h>
#include <cmath>
#include <iostream>
#include <fstream>
#include <set>
#include <optional>
#include <vector>
#include <ranges>

using namespace std;
namespace views = std::ranges::views;

enum ButtonType {
    VOID, // no action
    ADD, // appends to displayed value or replaces 0 if no digit
    MUL, // multiplies the displayed value
    DIV, // divides the displayed value and rounds down
    REP, // replaces all instances of a digit in the displayed value
    OCT, // replaces the displayed value with its octal representation
    BKSP, // removes the rightmost digit of the displayed value
};

struct Button {
    ButtonType type;
    optional<int> digit;
    optional<int> replacement;
};

constexpr auto void_button = Button { .type = VOID };

static string debug_button(const Button& button) {
    string result = "[";
    switch (button.type) {
        case VOID: break;
        case ADD: result += to_string(button.digit.value()); break;
        case MUL: result += '*' + to_string(button.digit.value()); break;
        case DIV: result += '/' + to_string(button.digit.value()); break;
        case REP: result += to_string(button.digit.value()) + "->" + to_string(button.replacement.value()); break;
        case OCT: result += "oct"; break;
        case BKSP: result += "bksp"; break;
    }
    return result + "]";
}

static int oct(const int a) {
    string result;
    int r;
    int n = a;

    do {
        r = n % 8;
        n /= 8;
        if (n != 0) {
            result += to_string(r);
        }
    } while (n != 0);

    result += to_string(r);

    assert(!result.empty());

    return stoi(string(result.rbegin(), result.rend()));
}

static int compute(const Button& a, const Button& b, const Button& c) {
    const vector buttons = {a, b, c};
    int value = 0;

    for (const auto& button : buttons) {
        switch (button.type) {
            case VOID: break;
            case ADD: value = value == 0 ? button.digit.value() : stoi(to_string(value) + to_string(button.digit.value())); break;
            case MUL: value *= button.digit.value(); break;
            case DIV: value = floor(value / button.digit.value()); break;
            case OCT: value = value == 0 ? 0 : oct(value); break;
            case REP:
                if (value == 0) {
                    value = button.replacement.value();
                } else {
                    string str = to_string(value);
                    string dig = to_string(button.digit.value());
                    string rep = to_string(button.replacement.value());
                    replace(str.begin(), str.end(), dig[0], rep[0]);
                    value = stoi(str);
                }
                break;
            case BKSP:
                if (value < 10) {
                    value = 0;
                } else {
                    string str = to_string(value);
                    string bksp = str.substr(0, str.length() - 1);
                    value = stoi(bksp);
                }
                break;
        }
    }

    return value;
}

static int run(const string& input) {
    set<int> answers;
    vector<Button> buttons;

    int i = 0;
    while (i < input.length()) {
        if (input[i] == '[') {
            Button button;
            const auto a = input[++i];
            const auto b = input[++i];
            if (a == '*') {
                button.type = MUL;
                button.digit = b - '0';
                i+=2;
            }
            if (a == '/') {
                button.type = DIV;
                button.digit = b - '0';
                i+=2;
            }
            if (a == 'o') {
                button.type = OCT;
                i+=3;
            }
            if (a == 'b') {
                button.type = BKSP;
                i+=4;
            }
            if (b == '-') {
                button.type = REP;
                button.digit = a - '0';
                button.replacement = input[i+=2] - '0';
                i+=2;
            }
            if (b == ']') {
                button.type = ADD;
                button.digit = a - '0';
                i++;
            }
            buttons.push_back(button);
        } else if (input[i] == ' ') {
            i++;
        }
    }

    auto starters = buttons | views::filter([](const Button &a){ return a.type == ADD || (a.type == REP && a.digit.value() == 0); });

    for (auto& a : starters) {
        for (auto& b : buttons) {
            for (auto& c : buttons) {
                answers.emplace(compute(a, b, c));
            }
            answers.emplace(compute(a, b, void_button));
        }
        answers.emplace(compute(a, void_button, void_button));
    }

    int res = 0;
    for (const auto& key : answers) {
        res += key;
    }

    return res;
}

int main() {
    string line;
    ifstream file("../challenge-05a/input.txt");
    getline(file, line);
    file.close();

    assert(oct(156)==234);
    assert(oct(8)==10);
    assert(run("[9] [*9] [/2] [1->9] [oct] [bksp]")==4268);

    cout << run(line) << endl;

    return 0;
}