#include <iostream>
#include <array>
#include <fstream>
#include <assert.h>
#include <vector>

using namespace std;

static void test();

static int run(const vector<string>& lines) {
    int squares = 0;

    for (int y = 0; y < lines.size(); y++) {
        for (int x = 0; x < lines[y].length(); x++) {
            if (lines[y][x] == '#') {
                int j = x + 1;
                while (j < lines[y].length()) {
                    int tx = j;
                    int square_size = 0;
                    while (tx < lines[y].length()) {
                        if (lines[y][tx] == '#') {
                            square_size = tx - x;
                            break;
                        }
                        tx++;
                    }
                    const int ty = y + square_size;
                    if (square_size != 0 && ty < lines.size()) {
                        const char bottom_right_corner = lines[ty][tx];
                        const char bottom_left_corner = lines[ty][x];
                        if (bottom_left_corner == '#' && bottom_right_corner == '#') {
                            squares++;
                            j = tx + 1;
                            continue;
                        }
                    }
                    j++;
                }
            }
        }
    }

    return squares;
}

int main() {
    string line;
    vector<string> lines;
    ifstream file("../challenge-03a/input.txt");

    while (getline(file, line)) {
        lines.push_back(line);
    }

    file.close();

    cout << "result is " << run(lines) << endl;

    return 0;
}

void test() {
    const array<vector<string>, 4> one_square = {
        {
            {
                "#...#",
                ".....",
                ".....",
                ".....",
                "#...#",
            },
            {
                ".#..#",
                ".....",
                ".....",
                ".#..#",
                ".....",
            },
            {
                ".....",
                ".....",
                ".##..",
                ".##..",
                ".....",
            },
            {
                "#.###",
                ".##.#",
                "##.##",
                ".#.#.",
                ".##.#",
            }
        }
    };

    const array<vector<string>, 4> two_squares = {
        {
            {
                "#..#",
                ".##.",
                ".##.",
                "#..#",
            },
            {
                "#...#",
                ".....",
                "..#.#",
                ".....",
                "#.#.#",
            },
            {
                "#...#..",
                ".......",
                "..#...#",
                ".......",
                "#...#..",
                ".......",
                "..#...#",
            },
            {
                ".##..",
                ".##.#",
                ".....",
                "#.##.",
                "..##.",
            },
        },
    };

    const vector<string> five_squares = {
        {
            "#.#.#",
            ".....",
            "#.#.#",
            ".....",
            "#.#.#",
        }
    };

    const vector<string> thirty_squares = {
        {
            "#####",
            "#####",
            "#####",
            "#####",
            "#####",
        }
    };

    for (int i = 0; i < 4; i++) {
        assert(run(one_square[i])==1);
        cout << "one square of index " << i << " passed." << endl;
    }

    for (int i = 0; i < 4; i++) {
        assert(run(two_squares[i])==2);
        cout << "two squares of index " << i << " passed." << endl;
    }

    assert(run(five_squares)==5);
    cout << "five squares passed." << endl;

    assert(run(thirty_squares)==30);
    cout << "thirty squares passed." << endl;

    cout << "All tests passed" << endl;
}
