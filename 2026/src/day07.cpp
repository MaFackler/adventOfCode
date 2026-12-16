#include "advent.hpp"

using Coord = pair<i64, i64>;

enum struct LocationKind {
    Unknown,
    At,
    From,
    Between,
};

struct Location {
    LocationKind kind;
    string point;
    string ref1;
    string ref2;
    Coord coord;
};

Coord operator+(const Coord &a, const Coord &b) {
    return {
        a.first + b.first,
        a.second + b.second,
    };
}

Coord operator-(const Coord &a, const Coord &b) {
    return {
        a.first + b.first,
        a.second + b.second,
    };
}

Coord get_coord(const map<string, Location> &locations, map<string, Coord> &known_coords, const string &name) {
    if (known_coords.contains(name)) {
        return known_coords.at(name);
    }
    auto &loc = locations.at(name);
    if (loc.kind == LocationKind::From) {
        known_coords[name] = get_coord(locations, known_coords, loc.ref1) + loc.coord;
    } else if (loc.kind == LocationKind::Between) {
        auto a = get_coord(locations, known_coords, loc.ref1);
        auto b = get_coord(locations, known_coords, loc.ref2);
        auto diff = a - b;
        known_coords[name] = Coord{
            diff.first / 2,
            diff.second / 2,
        };
    } else {
        throw std::runtime_error("NOT POSSIBLE");
    }
    return known_coords[name];
}

int main() {
    string line;
    map<string, Coord> known_coords;
    map<string, Location> locations;
    set<string> to_resolve;

    while (getline(cin, line)) {
        auto words = views::split(line, ' ')
            | ranges::to<vector<string>>();
        Location loc{};

        auto parse_coord = [](const string &a) -> pair<i64, i64> {
            auto splitted = views::split(a, ',')
                | ranges::to<vector<string>>();
            return {
                stoll(splitted[0]),
                stoll(splitted[1]),
            };
        };

        switch (words.size()) {
            case 4: {
                // at
                loc.kind = LocationKind::At;
                loc.point = words[0];
                loc.coord = parse_coord(words[3]);
            } break;
            case 5: {
                // from
                loc.kind = LocationKind::From;
                loc.point = words[0];
                loc.coord = parse_coord(words[2]);
                loc.ref1 = words[4];
            } break;
            case 6: {
                // between
                loc.kind = LocationKind::Between;
                loc.point = words[0];
                loc.ref1 = words[3];
                loc.ref2 = words[5];
            } break;
            default: {
                throw std::runtime_error("Unknown size");
            } break;
        }

        locations[loc.point] = loc;
        if (loc.kind == LocationKind::At) {
            known_coords[loc.point] = loc.coord;
        }
    }
    auto res = get_coord(locations, known_coords, "SHOVEL");
    println("{},{}", res.first, res.second);
}
