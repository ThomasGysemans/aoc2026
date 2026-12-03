#include <iostream>
#include <fstream>
#include <map>
#include <array>

using namespace std;

constexpr string pattern = "roygbv";

static int run(const string& program) {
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

// The robot always starts at "r", and the furthest waypoint from "r" is "r".
// Therefore, the solution will always start with every single "r" of the program : "rrrrr....".
// Then, once all red waypoints have been visited, the furthest possible distance is 5.
// Knowing we're still on a red waypoint, the furthest one is "v".
// Once we're on "v", the furthest waypoint is itself, "v",
// and once again, all violet waypoints will repeat themselves in a row.
// And so on.
// This means that the greatest distance possible is taken by visiting all red waypoints,
// then visiting all of the other waypoints backwards, but still starting at r : "rvbgyo".
// The program then turns into : rrrrrrvvvvvbbbbbbgggggyyyyyyoooo and so on.
// It's just a matter of counting the occurrences of each letter in the input and aligning them.
static string rearrange(const string& program) {
    string result;
    map<char, int> m = { {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0} };

    for (auto &ch : program) {
        m.insert_or_assign(ch, m.at(ch) + 1);
    }

    for (int i = 0; i < m.at('r'); i++) result += 'r';
    for (int i = 0; i < m.at('v'); i++) result += 'v';
    for (int i = 0; i < m.at('b'); i++) result += 'b';
    for (int i = 0; i < m.at('g'); i++) result += 'g';
    for (int i = 0; i < m.at('y'); i++) result += 'y';
    for (int i = 0; i < m.at('o'); i++) result += 'o';

    return result;
}

int main() {
    string line;
    ifstream file("../challenge-02b/input.txt");
    getline(file, line);
    file.close();

    const array<string, 4> tests = { "rybryb", "vrvbvg", "groovyyoyo", "roygbvroygbvroygbv" };

    for (const auto& test : tests) {
        cout << test << " -> " << rearrange(test) << " : " << run(rearrange(test)) << endl;
    }

    cout << "real input : " << run(rearrange(line)) << endl;
}