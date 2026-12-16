#include "advent.hpp"



char get_char(const string &seed, i64 i) {

    // i = k * (k + 1) / 2
    // i = (k^2 + k) / 2 
    // 2i = k^2 + k
    // 0 = k^2 + k - 2m
    // x = -1 + sqrt(1 + 8i) / 2

    i64 length = seed.size();
    while (i >= length) {
        i -= length;
        i64 k = (-1 + (i64) sqrt(1 + 8 * i)) / 2;
        i64 index_in_string = i - (k * (k + 1) / 2);
        i = 2 * k - index_in_string;
    }
    return seed.at(i);
}


int main() {
    string line;
    getline(cin, line);
    auto splitted = views::split(line, ' ')
        | ranges::to<vector<string>>();
    string seed = splitted.back(); 
    getline(cin, line);
    splitted = views::split(line, ' ')
        | ranges::to<vector<string>>();
    i64 start = stoll(splitted.back());
    getline(cin, line);
    splitted = views::split(line, ' ')
        | ranges::to<vector<string>>();
    i64 length = stoll(splitted.back());


    string buffer = seed;
    i64 i = 0;
    while (buffer.size() < start + length) {
        string toadd;
        reverse_copy(buffer.begin() + i,
                     buffer.begin() + i + (i + 1),
                     back_inserter(toadd));
              
        buffer += toadd;
        i++;
    }


    string pw = buffer.substr(start - 1, length);
    println("{}", pw);

    string pw2;
    constexpr i64 offset = 100000000000000;
    for (i64 i = 0; i < length; ++i) {
        pw2 += get_char(seed, start + offset + i - 1);
    }
    println("{}", pw2);
}
