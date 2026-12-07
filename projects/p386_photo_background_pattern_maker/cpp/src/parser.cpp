#include "app.hpp"

vector<string> tokenize(const string &line) {
    vector<string> toks;
    istringstream stream(line);
    string tok;
    while (stream >> tok) {
        toks.push_back(tok);
    }
    return toks;
}

bool parse_int(const string &tok, long long &out) {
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
    for (size_t i = start; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return false;
        }
    }
    out = value * sign;
    return true;
}

int parse_style(const string &tok) {
    if (tok == "grid") {
        return 1;
    }
    if (tok == "dots") {
        return 2;
    }
    if (tok == "stripes") {
        return 3;
    }
    if (tok == "checker") {
        return 4;
    }
    if (tok == "weave") {
        return 5;
    }
    return -1;
}

long long hash_token(const string &tok) {
    long long h = 0;
    for (size_t i = 0; i < tok.size(); i++) {
        h = (h * 131 + (long long)tok[i]) % HASH_MOD;
    }
    return h;
}

bool parse_color(const string &tok, long long &out) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '#') {
            return false;
        }
    }
    out = hash_token(tok);
    return true;
}

bool in_range(long long value, int low, int high) {
    return value >= low && value <= high;
}
