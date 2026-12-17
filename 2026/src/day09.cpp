#include "advent.hpp"

vector<string> grid;
i64 width = 0;

enum struct Direction {
    Left,
    Right,
    Top,
    Bottom,
};

auto cell(int row, int col) -> char& {
    if (col < 0) {
        col = width + col;
    }
    if (row < 0) {
        row = grid.size() + row;
    }
    return grid.at(row).at(col);
};

bool in_range(int row, int col) {
    return row >= 0 && row < grid.size() && col >= 0 && col < width;
}

bool set_if_in_range(int row, int col, char c) {
    char &ce = cell(row, col);
    bool res = false;
    if (in_range(row, col) && ce != c) {
        ce = c;
        res = true;
    }
    return res;
}

set<Direction> get_free_directions(int row, int col) {
    set<Direction> res;
    if (in_range(row - 1, col)
        and cell(row - 1, col) != 'L'
        and cell(row - 1, col) != 'J'
        and cell(row - 1, col) == '.') {
        res.insert(Direction::Top);
    }
    if (in_range(row + 1, col)
        and cell(row + 1, col) != '7'
        and cell(row + 1, col) != 'F'
        and cell(row + 1, col) == '.') {
        res.insert(Direction::Bottom);
    }
    if (in_range(row, col - 1)
        and cell(row, col - 1) != 'J'
        and cell(row, col - 1) != '7'
        and cell(row, col - 1) == '.') {
        res.insert(Direction::Left);
    }
    if (in_range(row, col + 1)
        and cell(row, col + 1) != 'F'
        and cell(row, col + 1) != 'L'
        and cell(row, col + 1) == '.') {
        res.insert(Direction::Right);
    }
    return res;
}

bool extend_mainboard() {
    bool res = false;
    for (int row = 0; row < grid.size(); ++row) {
        for (int col = 0; col < width; ++col) {
            auto dirs = get_free_directions(row, col);
            println("{} {} {}", row, col, dirs.size());
            if (dirs == set{Direction::Top, Direction::Bottom}) {
                res |= set_if_in_range(row, col, '-');
            }

#if 0
            if (c == '#') {
                if (row == 0) {
                    res |= set_if_in_range(row, lcol, '7');
                    res |= set_if_in_range(row, rcol, 'F');
                } else if (row == grid.size() - 1) {
                    res |= set_if_in_range(row, lcol, 'J');
                    res |= set_if_in_range(row, rcol, 'L');
                }
            }

            if (c == '.') {
                if (in_range(row, lcol) && in_range(row, rcol)) {
                    if (cell(row, lcol) == 'L' && cell(row, rcol) == 'J') {
                        res |= set_if_in_range(row, col, '-');
                    } else if (cell(row, lcol) == 'F' && cell(row, rcol) == '7') {
                        res |= set_if_in_range(row, col, '-');
                    }
                }
            }
#endif
        }
    }
    return res;
}


int main() {
    string line;
    while (getline(cin, line)) {
        grid.push_back(line);
        width = max(width, (i64) line.size());
    }


#if 0
    cell(0, 0) = 'F';
    cell(0, -1) = '7';
    cell(-1, 0) = 'L';
    cell(-1, -1) = 'J';
#endif

    while (extend_mainboard()) {
    }



    for (auto &line : grid) {
        println("{}", line);
    }



}
