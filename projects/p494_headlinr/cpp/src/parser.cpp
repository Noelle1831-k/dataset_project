#include "app.hpp"

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return true;
    }
    return false;
}

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    string cur;
    int i = 0;
    while (i < static_cast<int>(line.size())) {
        char ch = line[static_cast<size_t>(i)];
        if (isSpaceChar(ch)) {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
            i += 1;
            continue;
        }
        cur.push_back(ch);
        i += 1;
    }
    if (!cur.empty()) {
        tokens.push_back(cur);
    }
    return tokens;
}

bool isIdent(const string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || upper || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseUint(const string &tok, int lo, int hi, int &out) {
    if (tok.empty() || tok.size() > 9) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    int value = 0;
    for (size_t i = 0; i < tok.size(); i += 1) {
        value = value * 10 + (tok[i] - '0');
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

int parseFlag(const string &tok) {
    if (tok == "0") {
        return 0;
    }
    if (tok == "1") {
        return 1;
    }
    return -1;
}

string parseUpper(const string &tok) {
    string out;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back(static_cast<char>(ch - 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}
