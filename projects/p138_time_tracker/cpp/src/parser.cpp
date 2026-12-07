#include "app.hpp"

using namespace std;

Result okResult(const string &line) {
    Result result;
    result.ok = true;
    result.line = line;
    return result;
}

Result errResult(const string &code) {
    Result result;
    result.ok = false;
    result.line = code;
    return result;
}

void tokenizeLine(const string &line, vector<string> &tokens) {
    tokens.clear();
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
}

bool toInt(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 900000000000000LL) {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = sign * value;
    return true;
}

bool parseRange(const string &text, long long low, long long high,
                long long &out, string &err) {
    long long value = 0;
    if (!toInt(text, value)) {
        err = "ERR TYPE";
        return false;
    }
    if (value < low || value > high) {
        err = "ERR RANGE";
        return false;
    }
    out = value;
    err.clear();
    return true;
}

bool parseId(const string &text, int &out, string &err) {
    long long value = 0;
    if (!parseRange(text, 1, MAX_TS, value, err)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validName(const string &text) {
    if (text.empty() || text.size() > MAX_NAME_LEN) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
