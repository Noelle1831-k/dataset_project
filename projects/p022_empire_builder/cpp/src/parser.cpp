#include "app.hpp"

const long long MAX_RESOURCE = 1000000000LL;
const long long MAX_COUNT = 1000LL;
const long long MAX_GARRISON = 1000000LL;
const long long MAX_TICKS = 1000LL;

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> toks;
    std::string cur;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v'
            || ch == '\f') {
            if (!cur.empty()) {
                toks.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        toks.push_back(cur);
    }
    return toks;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000000LL) {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
    }
    out = sign * value;
    return true;
}

bool parse_bounded(const std::string &tok, long long low, long long high,
                   long long &out) {
    long long value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parse_name(const std::string &tok, std::string &out) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    out = tok;
    return true;
}
