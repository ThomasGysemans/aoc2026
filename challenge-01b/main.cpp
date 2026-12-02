#include <iostream>
#include <fstream>
#include <map>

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

    int result = 1;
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
        result *= least_common_id;
        appearances.erase(least_common_id);
        least_common_id = -1;
    }

    cout << result << endl;

    return 0;
}