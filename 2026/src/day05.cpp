#include "advent.hpp"


i64 calculate(i64 res, string instruction) {
    string part = instruction.substr(1, instruction.size() - 2);
    // println("{} {}", instruction, res);
    if (part.starts_with('*')) {
        i64 value = stoll(string{part}.substr(1, part.size()));
        res *= value;
    } else if (part.starts_with('/')) {
        i64 value = stoll(string{part}.substr(1, part.size()));
        res /= value;
    } else if (part.contains("->")) {
        char first = 0;
        char second = 0;
        string tmp = to_string(res);
        sscanf(part.c_str(), "%c->%c", &first, &second);
        for (size_t i = 0; i < tmp.size(); ++i) {
            if (tmp[i] == first) {
                tmp[i] = second;
            }
        }
        res = stoll(tmp);
    } else if (part == "oct") {
        stringstream ss;
        ss << oct << res;
        res = stoll(ss.str());
    } else if (part == "bksp") {
        string tmp = to_string(res);
        if (tmp.size() > 1) {
            tmp = tmp.substr(0, tmp.size() - 1);
            res = stoll(tmp);
        } else {
            res = 0;
        }
    } else {
        assert(part.size() == 1);
        i64 value = stoll(string{part}); 
        if (res == 0) {
            res = value;
        } else {
            res = res * 10 + value;
        }
    }
    return res;
}


i64 calculate_sequence(const vector<string> &sequence) {
    i64 res = 0;
    for (auto &part : sequence) {
        res = calculate(res, part);
    }
    return res;
}

int main() {

    string word;
    i64 res1 = 0;
    vector<string> buttons;
    while(cin >> word) {
        // res1 = calculate(res1, word); 
        buttons.push_back(word);
        // println("{} {}", word, res1);
    }

    set<i64> numbers;
    numbers.insert(0);

    deque<vector<string>> q;
    for (auto button : buttons) {
        q.push_back({button});
    }

    while (not q.empty()) {
        vector<string> sequence = q.front();
        q.pop_front();
        i64 value = calculate_sequence(sequence);
        numbers.insert(value);
        if (sequence.size() < 3) {
            for (auto button : buttons) {
                auto to_add = sequence;
                to_add.push_back(button);
                q.push_back(to_add);
            }
        }
    
    }


    // println("{}", numbers);
    println("{}", accumulate(numbers.begin(), numbers.end(), 0));
}
