#include "advent.hpp"
#include <algorithm>


int main() {
    string line;
    map<i64, set<i64>> connections;
    map<i64, set<i64>> resolved_connections;
    while (cin >> line) {
        istringstream ss{line};
        i64 start = 0;
        ss >> start;

        set<i64> connection;
        do {
            char c = ss.get();
            assert(c == '-' or c == ',');
            i64 value = 0;
            ss >> value;
            connection.insert(value);
            resolved_connections[start].insert(value);
            resolved_connections[value].insert(start);
        } while (ss.peek() == ',');

        connections[start] = connection;
    }




    auto max_connection = ranges::max_element(
        resolved_connections,
        {},
        [&](auto &item) {
            return item.second.size();
        }
    )->second.size();
    set<i64> ids;
    for (auto &[id, connection] : resolved_connections) {
        if (connection.size() == max_connection) {
            ids.insert(id);
        }
    }
    assert(max_connection == 4);

    while (ids.size() != 1) {

        set<i64> to_remove;
        for (i64 id : ids) {
            i64 count = 0;
            for (auto other_id : resolved_connections[id]) {
                if (ids.contains(other_id) and resolved_connections[other_id].size() == max_connection) {
                    count++;
                }
            }
            if (count != max_connection) {
                to_remove.insert(id);
            }

        }

        for (i64 id : to_remove) {
            ids.erase(id);
        }

    }

    println("{}", *ids.begin());

}
