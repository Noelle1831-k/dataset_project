#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parseInteger(const string &token, long long &out) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }

    const long long LIMIT = 1000000000000000000LL;
    long long value = 0;
    for (size_t i = start; i < token.size(); i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        long long digit = ch - '0';
        if (value > (LIMIT - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    out = token[0] == '-' ? -value : value;
    return true;
}

bool parseArgs(const vector<string> &tokens, size_t count, vector<long long> &out) {
    if (tokens.size() - 1 != count) {
        return false;
    }
    out.clear();
    for (size_t i = 1; i <= count; i++) {
        long long value = 0;
        if (!parseInteger(tokens[i], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

vector<string> err(const string &code) {
    return vector<string>(1, "ERR " + code);
}
