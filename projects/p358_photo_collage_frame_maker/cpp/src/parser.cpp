#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parse_int(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX) {
            return false;
        }
        index += 1;
    }
    value = value * sign;
    if (value < INT_MIN) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool int_args(const vector<string> &args, size_t count, vector<int> &out) {
    if (args.size() != count) {
        return false;
    }
    out.clear();
    for (size_t i = 0; i < args.size(); ++i) {
        int value = 0;
        if (!parse_int(args[i], value)) {
            out.clear();
            return false;
        }
        out.push_back(value);
    }
    return true;
}
