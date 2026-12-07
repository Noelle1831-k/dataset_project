#include "app.hpp"

const char *ERR_SYNTAX = "ERR SYNTAX";
const char *ERR_ARG = "ERR ARG";
const char *ERR_EXISTS = "ERR EXISTS";
const char *ERR_NO_DS = "ERR NO_DS";
const char *ERR_FULL = "ERR FULL";
const char *ERR_RANGE = "ERR RANGE";
const char *ERR_SMALL = "ERR SMALL";
const char *ERR_DEGENERATE = "ERR DEGENERATE";
const char *ERR_EMPTY = "ERR EMPTY";
const char *ERR_LIMIT = "ERR LIMIT";
const char *ERR_UNKNOWN = "ERR UNKNOWN";

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> toks;
    std::string cur;
    for (size_t i = 0; i <= line.size(); ++i) {
        if (i == line.size() || line[i] == ' ' || line[i] == '\t' ||
            line[i] == '\r') {
            if (!cur.empty()) {
                toks.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(line[i]);
        }
    }
    return toks;
}

bool parseNumber(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = pos; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    out = sign * value;
    return true;
}

bool parseCoord(const std::string &text, int &out) {
    long long value = 0;
    if (!parseNumber(text, value)) {
        return false;
    }
    if (value < -MAX_COORD || value > MAX_COORD) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parsePositive(const std::string &text, int lo, int hi, int &out) {
    long long value = 0;
    if (!parseNumber(text, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = (int)value;
    return true;
}

bool validName(const std::string &text) {
    if (text.empty() || (int)text.size() > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (!(low || up || dig || ch == '_')) {
            return false;
        }
    }
    return true;
}
