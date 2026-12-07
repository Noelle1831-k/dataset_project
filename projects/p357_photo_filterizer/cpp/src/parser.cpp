#include "app.hpp"

using namespace std;

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t cursor = 0;
    while (cursor < line.size()) {
        while (cursor < line.size() && isSpace(line[cursor])) {
            cursor += 1;
        }
        size_t start = cursor;
        while (cursor < line.size() && !isSpace(line[cursor])) {
            cursor += 1;
        }
        if (start < cursor) {
            parts.push_back(line.substr(start, cursor - start));
        }
    }
    return parts;
}

bool isIntToken(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    size_t cursor = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        cursor = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    while (cursor < tok.size()) {
        char ch = tok[cursor];
        if (ch < '0' || ch > '9') {
            return false;
        }
        cursor += 1;
    }
    return true;
}

bool parseInteger(const string &tok, long long &value) {
    if (!isIntToken(tok)) {
        return false;
    }
    size_t cursor = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
    long long sign = (tok[0] == '-') ? -1 : 1;
    long long acc = 0;
    while (cursor < tok.size()) {
        acc = acc * 10 + (tok[cursor] - '0');
        if (acc > 1000000000000LL) {
            acc = 1000000000000LL;
        }
        cursor += 1;
    }
    value = sign * acc;
    return true;
}

bool parseRange(const string &tok, long long low, long long high, long long &value) {
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    return true;
}

bool validId(const string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t idx = 0; idx < tok.size(); idx += 1) {
        char ch = tok[idx];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

string parseFilter(const string &tok) {
    if (tok == "bw" || tok == "sepia" || tok == "vintage" || tok == "invert" || tok == "artistic") {
        return tok;
    }
    return "";
}

bool arity(const vector<string> &tokens, size_t count) {
    return tokens.size() == count;
}
