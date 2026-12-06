#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string cur;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool parse_int(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool neg = false;
    if (tok[0] == '-' || tok[0] == '+') {
        neg = tok[0] == '-';
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long val = 0;
    for (size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > 1000000000LL) {
            return false;
        }
    }
    out = neg ? static_cast<int>(-val) : static_cast<int>(val);
    return true;
}

bool parse_id(const string &tok, string &out) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        if (tok[i] == ' ' || tok[i] == '\t') {
            return false;
        }
    }
    out = tok;
    return true;
}

string to_upper(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 32);
        }
    }
    return out;
}
