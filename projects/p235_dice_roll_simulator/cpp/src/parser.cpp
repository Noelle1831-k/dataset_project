#include "app.hpp"

static bool isBlank(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\f' || ch == '\v') {
        return true;
    }
    return false;
}

string trim(const string &text) {
    int start = 0;
    int end = static_cast<int>(text.size());
    while (start < end && isBlank(text[start])) {
        start += 1;
    }
    while (end > start && isBlank(text[end - 1])) {
        end -= 1;
    }
    return text.substr(start, end - start);
}

vector<string> tokenize(const string &line) {
    vector<string> toks;
    int i = 0;
    int n = static_cast<int>(line.size());
    while (i < n) {
        while (i < n && isBlank(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        int begin = i;
        while (i < n && !isBlank(line[i])) {
            i += 1;
        }
        toks.push_back(line.substr(begin, i - begin));
    }
    return toks;
}

bool parseInt(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    int pos = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (pos >= static_cast<int>(tok.size())) {
        return false;
    }
    long long value = 0;
    while (pos < static_cast<int>(tok.size())) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
        pos += 1;
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool parseRange(const string &tok, int lo, int hi, int &out) {
    int value = 0;
    if (!parseInt(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

string fail(const string &code) {
    return "ERR " + code;
}
