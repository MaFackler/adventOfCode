#include "advent.hpp"

using Coord = pair<i64, i64>;

int main() {
    vector<vector<string>> grids;
    vector<vector<Coord>> robots;
    vector<set<Coord>> shelters;
    vector<set<Coord>> walls;

    grids.push_back({});
    robots.push_back({});
    shelters.push_back({});
    walls.push_back({});

    string line;
    size_t i = 0;
    size_t row = 0;
    while (getline(cin, line)) {
        auto &grid = grids[i];

        if (line.empty()) {
            grids.push_back({});
            robots.push_back({});
            shelters.push_back({});
            walls.push_back({});
            i++;
            row = 0;
            continue;
        }
        grid.push_back(line);
        for (i64 col = 0; col < line.size(); ++col) {
            char c = grid[row][col];
            if (c == '@') {
                robots[i].push_back(Coord{row, col});
            }
            if (c == 'S') {
                shelters[i].insert(Coord{row, col});
            }
            if (c == '#') {
                walls[i].insert(Coord{row, col});
            }
        }
        row++;
    }



    i64 res1 = 1;
    for (int i = 0; i < grids.size(); ++i) {
        priority_queue<tuple<i64, vector<Coord>, set<Coord>>> q;
        auto cell = [&](Coord coord) -> char {
            return grids[i][coord.first][coord.second];
        };


        q.push({0, robots[i], {}});

        while (not q.empty()) {
            auto [distance, robots, seen] = q.top();
            q.pop();

            if (robots.size() == 0) {
                res1 *= distance;
                break;
            }

            auto coord = *robots.begin();
            assert(cell(coord) != '#');
            if (cell(coord) == 'S') {
                robots.erase(robots.begin());
                q.push({distance, robots, {}});
            } else {
                for (Coord offset : vector{Coord{1, 0}, Coord{-1, 0}, Coord{0, 1}, Coord{0, -1}}) {
                    Coord dst = Coord{coord.first + offset.first, coord.second + offset.second};
                    if ((cell(dst) == '.' or cell(dst) == 'S') and not seen.contains(dst)) {
                        seen.insert(dst);
                        *robots.begin() = dst;
                        q.push({distance + 1, robots, seen});
                    }
                }
            }
        }

    }
    println("{}", res1);
}
