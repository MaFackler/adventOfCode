#include "advent.hpp"

bool try_match(const string &barcode, const string &part) {

    size_t part_index = 0;
    for (size_t i = 0; i < barcode.size(); ++i) {
        char c = part[part_index++ % part.size()];
        if (barcode[i] == '?' or c == barcode[i]) {
        } else {
            return false;
        }
    }
    return true;
}

bool try_match2(const string &barcode, size_t n) {
    string part = barcode.substr(0, n);
    for (size_t i = 0; i < n; ++i) {
        char c = part[i];
        size_t barcode_index = i;
        set<char> chars;
        while (barcode_index < barcode.size()) {
            chars.insert(barcode[barcode_index]);
            barcode_index += n;
        }
        chars.erase('?');
        if (chars.size() > 1) {
            return false;
        }
    }

    return true;
}

#if 0
u64 calculate_instructions(string &barcode) {
    u64 res = 0;

    for (size_t i = 1; i < barcode.size(); ++i) {
        string part = barcode.substr(0, i);
        if (try_match(barcode, part)) {
            res = part.size();
            break;
        }
    }

    return res;
}
#endif

inline void enqueue_string(deque<string> &q, string_view str) {
    if (str.ends_with('?')) {
        for (char c : {'r', 'o', 'y', 'g', 'b', 'v'}) {
            string to_enqueue{str};
            to_enqueue[to_enqueue.size() - 1] = c;
            q.push_back(to_enqueue);
        }
    } else {
        q.push_back(string(str));
    }
}


u64 calculate_instructions(string &barcode) {
    u64 res = 0;
    deque<string> q;
    enqueue_string(q, barcode.substr(0, 1));

    bool found = false;
    while (not found) {

        string part = q.front();
        q.pop_front();
        // println("try match {}", part);
        found = try_match(barcode, part);
        if (found) {
            res = part.size();
            break;
        } else {
            part += barcode[part.size()];
            enqueue_string(q, part);
        }
    }

    return res;
}

u64 calculate_instructions2(const string &barcode) {
    size_t n = 1;
    bool found = false;
    while (not found) {
        if (try_match2(barcode, n)) {
            break;
        }
        n++;
    }
    return n;
}

int main() {
    string line;
    vector<string> instructions;
    u64 res = 0;
    string long_instruction;
    while (cin >> line) {
        u64 value = calculate_instructions(line);
        // println("{} {}", line, value);
        res += value;
        long_instruction += line;
    }

    println("{}", res);
    println("{}", calculate_instructions2(long_instruction));
}
