#include "advent.hpp"

char grid_is_tree(vector<string>& grid, i64 row, i64 col) {
    if (row < 0 || row >= grid.size()) {
        return false;
    }
    if (col < 0 || col >= grid[row].size()) {
        return false;
    }
    return grid[row][col] == '#';
}


u64 solve(vector<string>& grid, bool part2) {
    u64 res = 0;
    for (i64 row = 0; row < grid.size(); ++row) {
        for (i64 col = 0; col < grid[row].size(); ++col) {
            bool is_tree = grid_is_tree(grid, row, col);
            if (not is_tree) {
                continue;
            }

            for (i64 row2 = row; row2 < grid.size(); ++row2) {
                for (i64 col2 = col; col2 < grid[row2].size(); ++col2) {
                    char other = grid[row2][col2];
                    if (not grid_is_tree(grid, row2, col2)) {
                        continue;
                    }
                    i64 drow = row2 - row;
                    i64 dcol = col2 - col;
                    if (drow == 0 or dcol == 0) {
                        continue;
                    }

                    if (drow == dcol &&
                        grid_is_tree(grid, row, col) &&
                        grid_is_tree(grid, row2, col) &&
                        grid_is_tree(grid, row, col2) &&
                        grid_is_tree(grid, row2, col2)) {
                        res++;
                    }

                    if (part2 &&
                        grid_is_tree(grid, row, col) &&
                        grid_is_tree(grid, row2, col2) &&
                        grid_is_tree(grid, row + dcol, col - drow) &&
                        grid_is_tree(grid, row + dcol + drow, col - drow + dcol)) {
                        res++;
                    }
                }
            }
        }
    }
    return res;
}

int main() {
    string line;
    vector<string> grid;
    while (cin >> line) {
        grid.push_back(line);
    }

    println("{}", solve(grid, false));
    println("{}", solve(grid, true));
}
