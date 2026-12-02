#include <filesystem>
#include <iostream>
#include <fstream>
#include <map>
#include <array>

using namespace std;

int main() {
    string line;
    map<int, int> appearances;
    ifstream file("../challenge-01a/input.txt");

    while (getline(file, line)) {
        int id = stoi(line);
        int n = appearances.contains(id) ? appearances.at(id) + 1 : 1;
        appearances.insert_or_assign(id, n);
    }

    file.close();

    array<int, 3> targets = { -1, -1, -1 };
    int most_common_id = -1;

    for (int i = 0; i < 3; i++) {
        for (auto [id, n] : appearances) {
            if (most_common_id == -1) {
                most_common_id = id;
            } else {
                if (appearances.at(most_common_id) < n) {
                    most_common_id = id;
                }
            }
        }
        targets[i] = most_common_id;
        appearances.erase(most_common_id);
        most_common_id = -1;
    }

    int result = targets[0] * targets[1] * targets[2];
    cout << result << endl;

    return 0;
}