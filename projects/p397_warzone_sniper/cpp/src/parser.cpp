#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    if (text[index] == '+' || text[index] == '-') {
        index += 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX) {
            return false;
        }
    }
    if (text[0] == '-') {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_identifier(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool word = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!word && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool within(int value, int low, int high) {
    return value >= low && value <= high;
}
