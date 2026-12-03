#include <iostream>
#include <fstream>

using namespace std;

static int run(const string& program) {
    const string pattern = "roygbv";

    int abs_pos = 1;
    int rel_pos = 0;
    int result = 0;

    for (auto &target : program) {
        while (true) {
            const char waypoint = pattern[abs_pos++ % pattern.length()];
            if (target == waypoint) {
                result += rel_pos + 1;
                rel_pos = 0;
                break;
            }
            rel_pos++;
        }
    }

    return result;
}

int main() {
    string line;
    ifstream file("../challenge-02a/input.txt");
    getline(file, line);
    file.close();

    cout << "obbvb : " << run("obbvb") << endl;
    cout << "roygbv : " << run("roygbv") << endl;
    cout << "vbgyor : " << run("vbgyor") << endl;
    cout << "vvvvvv : " << run("vvvvvv") << endl;
    cout << "file input : " << run(line) << endl;
}