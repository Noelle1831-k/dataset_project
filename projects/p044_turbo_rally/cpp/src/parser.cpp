#include "app.hpp"

#include <sstream>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string piece;
    while (stream >> piece) {
        tokens.push_back(piece);
    }
    return tokens;
}

bool parse_integer(const string &text, int &out) {
    if (text.empty() || static_cast<int>(text.size()) > INT_TEXT_MAX) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        return false;
    }
    if (index >= text.size()) {
        return false;
    }
    int value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    out = sign * value;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool parse_word(const string &text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

int lookup(const vector<string> &table, const string &word) {
    for (size_t i = 0; i < table.size(); i += 1) {
        if (table[i] == word) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool parse_count(const vector<string> &tokens, int least, int most) {
    int n = static_cast<int>(tokens.size());
    return n >= least && n <= most;
}

int clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
