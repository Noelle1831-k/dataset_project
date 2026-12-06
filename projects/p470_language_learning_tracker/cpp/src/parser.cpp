#include "app.hpp"
#include <cctype>
#include <climits>
#include <cstdlib>
#include <stdexcept>
using namespace std;

vector<string> split_args(const string &line) {
    vector<string> args;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
            pos++;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
            pos++;
        }
        args.push_back(line.substr(start, pos - start));
    }
    return args;
}

bool parse_int(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    try {
        long long parsed = stoll(text);
        if (parsed < -1000000000LL || parsed > 1000000000LL) {
            return false;
        }
        value = static_cast<int>(parsed);
        return true;
    } catch (const exception &) {
        return false;
    }
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_term(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        bool safe = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!safe) {
            return false;
        }
    }
    return true;
}

bool require_argc(const vector<string> &args, size_t count) {
    return args.size() == count;
}
