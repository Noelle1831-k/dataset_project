#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool ident_ok(const string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    size_t i = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        bool is_digit = ch >= '0' && ch <= '9';
        bool is_upper = ch >= 'A' && ch <= 'Z';
        bool is_lower = ch >= 'a' && ch <= 'z';
        if (!(is_digit || is_upper || is_lower || ch == '_' || ch == '-')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int(const string &tok, long long lo, long long hi, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    if (tok.size() - i > 9) {
        return false;
    }
    long long val = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        i += 1;
    }
    if (neg) {
        val = -val;
    }
    if (val < lo || val > hi) {
        return false;
    }
    out = val;
    return true;
}

bool is_kind(const string &tok) {
    return tok == "MOD" || tok == "CLASS";
}

bool is_filter(const string &tok) {
    return tok == "MOD" || tok == "CLASS" || tok == "ALL";
}
