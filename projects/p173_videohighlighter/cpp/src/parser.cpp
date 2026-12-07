#include "app.hpp"

using namespace std;

bool is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && is_space(line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !is_space(line[i])) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

bool is_digit_run(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_integer(const string &tok, long long &out_value) {
    size_t idx = 0;
    long long sign = 1;
    if (!tok.empty() && tok[0] == '-') {
        sign = -1;
        idx = 1;
    }
    if (idx >= tok.size()) {
        return false;
    }
    if (tok.size() - idx > 12) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        idx += 1;
    }
    if (digits == 0) {
        return false;
    }
    out_value = sign * value;
    return true;
}

bool valid_id(const string &tok) {
    if (tok.empty() || tok.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

Parsed classify_int(const string &tok, long long lo, long long hi) {
    long long value = 0;
    if (!parse_integer(tok, value)) {
        return Parsed{"TYPE", 0};
    }
    if (value < lo || value > hi) {
        return Parsed{"RANGE", value};
    }
    return Parsed{"OK", value};
}
