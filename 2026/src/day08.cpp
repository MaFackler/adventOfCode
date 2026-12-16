#include "advent.hpp"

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
}
