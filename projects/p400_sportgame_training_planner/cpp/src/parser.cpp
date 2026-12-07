#include "app.hpp"

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (token[0] == '+') {
        pos = 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long value = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    out = (int)(sign * value);
    return true;
}

bool parse_bounded(const string &token, int low, int high, int &out) {
    int value = 0;
    if (!parse_int(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parse_id(const string &token, int &out) {
    return parse_bounded(token, 1, 1000000, out);
}

bool parse_name(const string &token, int limit, string &out) {
    if (token.empty() || (int)token.size() > limit) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = token;
    return true;
}

bool arity(const vector<string> &tokens, size_t expected) {
    return tokens.size() == expected;
}
