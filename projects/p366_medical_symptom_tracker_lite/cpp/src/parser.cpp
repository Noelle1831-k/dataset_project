#include "app.hpp"

#include <cctype>
#include <cstdlib>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> toks;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                toks.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        toks.push_back(current);
    }
    return toks;
}

bool parse_int(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = (tok[0] == '-');
        pos = 1;
    }
    size_t length = tok.size() - pos;
    if (length == 0 || length > 10) {
        return false;
    }
    long long value = 0;
    for (size_t i = pos; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parse_range(const string &tok, int lo, int hi, int &out) {
    int value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool is_symptom(const string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    char head = tok[0];
    if (head < 'a' || head > 'z') {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool is_selector(const string &tok) {
    if (tok == "*") {
        return true;
    }
    return is_symptom(tok);
}

bool starts_with(const string &text, const string &prefix) {
    if (prefix.size() > text.size()) {
        return false;
    }
    size_t index = 0;
    while (index < prefix.size()) {
        if (text[index] != prefix[index]) {
            return false;
        }
        index += 1;
    }
    return true;
}
