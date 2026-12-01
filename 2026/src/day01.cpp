#include "advent.hpp"

int main(int argc, const char* argv[]) {
    bool part1 = argc != 2; 

    std::function<bool(u64, u64)> cmp = [](u64 a, u64 b) {
        return a < b;
    };

    if (not part1) {
        cmp = [](u64 a, u64 b) {
            return a > b;
        };
    }

    string line;
    map<u64, u64> counter;
    while (cin >> line) {
        u64 id = stoull(line);
        counter[id]++;
    }
    u64 res = 1;
    for (int i = 0; i < 3; ++i) {
        auto it = max_element(
            counter.begin(),
            counter.end(),
            [&cmp](auto& a, auto &b) { return cmp(a.second, b.second); });

        res *= it->first;
        counter.erase(it);
    }
    println("{}", res);

}
