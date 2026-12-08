#include <iostream>
#include <array>
#include <fstream>
#include <assert.h>
#include <format>
#include <vector>

using namespace std;

static void test();

static int straight_squares(const int x, const int y, const vector<string>& lines) {
    int squares = 0;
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
    return squares;
}

static int rotated_squares(const int x, const int y, const vector<string>& lines) {
    const unsigned long max_y = lines.size();
    const unsigned long max_x = lines[0].length();
    int squares = 0;
    if (lines[y][x] == '#') {
        int top_x_shift = 1;
        int top_y_shift = 1;
        int top_x_pos = x + 1;
        int top_y_pos = y + 1;
        while (top_x_pos < max_x) {
            while (top_y_pos < max_y) {
                if (lines[top_y_pos][top_x_pos] == '#') {
                    const int brc_y = top_y_pos+top_x_shift;
                    const int brc_x = top_x_pos-top_y_shift;
                    const int blc_y = y+top_x_shift;
                    const int blc_x = x-top_y_shift;
                    if (brc_y < max_y && brc_x < max_x && blc_y < max_y && blc_x < max_x) {
                        const char bottom_right_corner = lines[brc_y][brc_x];
                        const char bottom_left_corner = lines[blc_y][blc_x];
                        if (bottom_left_corner == '#' && bottom_right_corner == '#') {
                            squares++;
                        }
                    }
                }
                top_y_pos++;
                top_y_shift++;
            }
            top_x_pos++;
            top_x_shift++;
            top_y_shift = 1;
            top_y_pos = y + 1;
        }
    }
    return squares;
}

static int run(const vector<string>& lines) {
    int squares = 0;

    for (int y = 0; y < lines.size(); y++) {
        for (int x = 0; x < lines[y].length(); x++) {
            squares += straight_squares(x, y, lines);
            squares += rotated_squares(x, y, lines);
        }
    }

    return squares;
}

int main() {
    string line;
    vector<string> lines;
    ifstream file("../challenge-03b/input.txt");

    while (getline(file, line)) {
        lines.push_back(line);
    }

    file.close();

    // test();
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
                ".#...",
                "....#",
                ".....",
                "#....",
                "...#.",
            },
            {
                "..#..",
                ".....",
                "#...#",
                ".....",
                "..#..",
            },
            {
                "....#..",
                ".......",
                "#......",
                ".......",
                "......#",
                ".......",
                "..#....",
            }
        }
    };

    const array<vector<string>, 2> six_squares = {
        {
            {
                "#..#..#",
                ".......",
                ".......",
                "#..#..#",
                ".......",
                ".......",
                "#..#..#",
            },
            {
                "..#....",
                "....#..",
                ".#....#",
                "...#...",
                "#....#.",
                "..#....",
                "....#..",
            },
        },
    };

    const vector<string> five_squares = {
        {
            "#.###",
            ".##.#",
            "##.##",
            ".#.#.",
            ".##.#",
        }
    };

    const vector<string> many_squares = {
        {
            "#######",
            "#######",
            "#######",
            "#######",
            "#######",
            "#######",
            "#######",
        }
    };

    for (int i = 0; i < 4; i++) {
        assert(run(one_square[i])==1);
        cout << "one square of index " << i << " passed." << endl;
    }

    for (int i = 0; i < 2; i++) {
        assert(run(six_squares[i])==6);
        cout << "six squares of index " << i << " passed." << endl;
    }

    assert(run(five_squares)==5);
    cout << "five squares passed." << endl;

    assert(run(many_squares)==196);
    cout << "many squares passed." << endl;

    cout << "All tests passed" << endl;
}
