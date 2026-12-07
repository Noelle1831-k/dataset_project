#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool tokenize(const string &line, vector<string> &out) {
    out.clear();
    string cur;
    for (size_t i = 0; i < line.size(); ++i) {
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
    return !out.empty();
}

bool parse_int(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    char head = tok[0];
    if (head == '+' || head == '-') {
        neg = head == '-';
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long val = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > 2000000000LL) {
            return false;
        }
        i += 1;
    }
    out = static_cast<int>(neg ? -val : val);
    return true;
}

bool parse_id(const string &tok, string &out) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!good && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = tok;
    return true;
}

bool arity_ok(const vector<string> &args, size_t want) {
    return args.size() == want;
}

void emit_line(const string &text) {
    cout << text << "\n";
}

int read_bounded(const string &tok, int lo, int hi, int &out, string &err) {
    int val = 0;
    if (!parse_int(tok, val)) {
        err = "ERR ARGS";
        return 1;
    }
    if (val < lo || val > hi) {
        err = "ERR RANGE";
        return 2;
    }
    out = val;
    return 0;
}
