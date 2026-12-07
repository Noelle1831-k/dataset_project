#include "app.hpp"

using namespace std;

static const char *DIM_TABLE[5] = {"length", "mass", "volume", "temp", "time"};

vector<string> splitLine(const string &line) {
    vector<string> toks;
    string cur = "";
    size_t i = 0;
    while (i < line.size()) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                toks.push_back(cur);
                cur = "";
            }
        } else {
            cur.push_back(ch);
        }
        i += 1;
    }
    if (!cur.empty()) {
        toks.push_back(cur);
    }
    return toks;
}

bool parseSignedInt(const string &tok, long long *out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (tok[0] == '+') {
        pos = 1;
    } else if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    if (tok.size() - pos > 12) {
        return false;
    }
    long long mag = 0;
    for (; pos < tok.size(); pos += 1) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        mag = mag * 10 + (ch - '0');
    }
    *out = sign * mag;
    return true;
}

bool parseName(const string &tok, string *out) {
    if (tok.size() < 1 || tok.size() > (size_t)UNIT_NAME_MAX) {
        return false;
    }
    char first = tok[0];
    if (first < 'a' || first > 'z') {
        return false;
    }
    for (size_t i = 1; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || digit || ch == '_')) {
            return false;
        }
    }
    *out = tok;
    return true;
}

bool parseDim(const string &tok, string *out) {
    for (int i = 0; i < 5; i += 1) {
        if (tok == DIM_TABLE[i]) {
            *out = tok;
            return true;
        }
    }
    return false;
}
