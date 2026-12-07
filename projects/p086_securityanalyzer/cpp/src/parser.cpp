#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string cur = "";
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur = "";
            }
        } else {
            cur += ch;
        }
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool parseInteger(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = (tok[0] == '-');
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool parseBounded(const string &tok, int lo, int hi, int &out) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool isId(const string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(tok[i]);
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}
