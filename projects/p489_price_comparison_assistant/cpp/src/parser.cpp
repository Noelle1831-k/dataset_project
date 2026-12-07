#include "app.hpp"

using namespace std;

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return true;
    }
    if (ch == '\n' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t idx = 0;
    while (idx < line.size()) {
        while (idx < line.size() && is_space_char(line[idx])) {
            idx += 1;
        }
        if (idx >= line.size()) {
            break;
        }
        size_t start = idx;
        while (idx < line.size() && !is_space_char(line[idx])) {
            idx += 1;
        }
        tokens.push_back(line.substr(start, idx - start));
    }
    return tokens;
}

bool is_ident(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const string &text, long long *out) {
    if (text.empty()) {
        return false;
    }
    long long sign = 1;
    size_t idx = 0;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    } else if (text[0] == '+') {
        idx = 1;
    }
    if (idx >= text.size()) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (idx < text.size()) {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 99999999LL) {
            return false;
        }
        digits += 1;
        idx += 1;
    }
    if (digits == 0) {
        return false;
    }
    *out = sign * value;
    return true;
}

bool parse_range(const string &text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
