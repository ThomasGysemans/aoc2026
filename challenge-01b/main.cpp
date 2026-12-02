#include <iostream>
#include <fstream>
#include <map>
#include <array>

using namespace std;

int main() {
    string line;
    map<int, int> appearances;
    ifstream file("../challenge-01b/input.txt");

    while (getline(file, line)) {
        int id = stoi(line);
        int n = appearances.contains(id) ? appearances.at(id) + 1 : 1;
        appearances.insert_or_assign(id, n);
    }

    file.close();

    array<int, 3> targets = { -1, -1, -1 };
    int least_common_id = -1;

    for (int i = 0; i < 3; i++) {
        for (auto [id, n] : appearances) {
            if (least_common_id == -1) {
                least_common_id = id;
            } else {
                if (appearances.at(least_common_id) > n) {
                    least_common_id = id;
                }
            }
        }
        targets[i] = least_common_id;
        appearances.erase(least_common_id);
        least_common_id = -1;
    }

    int result = targets[0] * targets[1] * targets[2];
    cout << result << endl;

    return 0;
}