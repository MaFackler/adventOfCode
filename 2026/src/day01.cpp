#include "advent.hpp"

int main(int argc, const char* argv[]) {
    auto counter = ranges::fold_left(
        views::istream<u64>(cin),
        map<u64, u64>{},
        [](auto acc, u64 id) {
            acc[id]++;
            return acc;
        }
    );

    vector<pair<u64, u64>> sorted(counter.begin(), counter.end());
    sort(sorted.begin(), sorted.end(), [](auto& a, auto& b) {
         return a.second < b.second;
    });
    constexpr int offset = 3;

    u64 res1 = ranges::fold_left(
        sorted.end() - offset,
        sorted.end(),
        u64{1},
        [](u64 acc, auto& value) {
            return acc * value.first;
        }
    );
    u64 res2 = ranges::fold_left(
        sorted.begin(),
        sorted.begin() + offset,
        u64{1},
        [](u64 acc, auto& value) {
            return acc * value.first;
        }
    );
    // println("{}", sorted);
    println("{}", res1);
    println("{}", res2);

}
