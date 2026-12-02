#include "advent.hpp"


u64 find_char(auto& it, auto start, auto end, char c) {
    u64 res = 0;
    do {
        res++;
        it++;
        if (it == end) {
            it = start;
        }
    } while (*it != c);
    return res;
}

auto iter_circle_advance(auto &it, u64 offset, auto start, auto end) {
    for (u64 i = 0; i < offset; ++i) {
        it++;
        if (it == end) {
            it = start;
        }
    }
}

u64 execute_program(string_view program, string_view waypoints) {
    u64 res = 0;
    auto it = waypoints.begin();
    for (char c : program) {
        u64 n = find_char(it, waypoints.begin(), waypoints.end(), c);
        res += n;
        // println("{} {}", c, n);
    }
    return res;
}


int main() {

    string waypoints{"roygbv"};
    string program;
    cin >> program;


    map<char, u64> program_letter_count;
    map<char, vector<pair<char, u64>>> weights;

    for (char a : waypoints) {
        for (char b : waypoints) {
            auto it = find(waypoints.begin(), waypoints.end(), a);
            u64 value = find_char(it, waypoints.begin(), waypoints.end(), b);
            weights[a].push_back(make_pair(b, value));
        }
        sort(weights[a].begin(), weights[a].end(), [](auto& a, auto &b) {
            return a.second > b.second;
        });
    }

    for (char c : program) {
        program_letter_count[c]++;
    }
    

    auto it = waypoints.begin();
    auto end = waypoints.end();

    u64 res1 = execute_program(program, waypoints);
    println("{}", res1);

    bool quit = false;
    auto it2 = waypoints.begin();
    u64 res2 = 0;
    while (not quit) {
        char c = *it;
        bool found = false;
        for (auto& [other, value] : weights[c]) {
            if (program_letter_count[other] > 0) {
                program_letter_count[other]--;
                res2 += value;
                iter_circle_advance(it, value, waypoints.begin(), waypoints.end());
                found = true;
                break;
            }
        }

        quit = not found;
    }
    println("{}", res2);

}
