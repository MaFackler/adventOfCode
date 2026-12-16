#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <print>
#include <map>
#include <functional>
#include <ranges>
#include <algorithm>
#include <queue>
#include <deque>
#include <set>
#include <map>
#include <cassert>
#include <cmath>
#include <sstream>
#include <numeric>

using namespace std;

using u64 = uint64_t;
using i64 = int64_t;


struct Line {
    string data;
    friend std::istream& operator>>(std::istream& is, Line& l) {
        return getline(is, l.data);
    }
};

