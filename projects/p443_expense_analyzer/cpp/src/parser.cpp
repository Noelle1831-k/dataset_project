#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string buf;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            if (!buf.empty()) {
                parts.push_back(buf);
                buf.clear();
            }
        } else {
            buf.push_back(ch);
        }
    }
    if (!buf.empty()) {
        parts.push_back(buf);
    }
    return parts;
}

bool parseSigned(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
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
        i++;
    }
    out = sign * val;
    return true;
}

bool inRange(long long val, long long lo, long long hi) {
    if (val < lo) {
        return false;
    }
    if (val > hi) {
        return false;
    }
    return true;
}

bool validCategory(const string &name) {
    if (name.empty() || name.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < name.size(); i++) {
        char ch = name[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (alnum) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseId(const string &tok, int &out) {
    long long val = 0;
    if (!parseSigned(tok, val)) {
        return false;
    }
    if (!inRange(val, 1, 100000)) {
        return false;
    }
    out = (int)val;
    return true;
}

bool parseAmount(const string &tok, long long &out) {
    long long val = 0;
    if (!parseSigned(tok, val)) {
        return false;
    }
    if (!inRange(val, 1, 100000000LL)) {
        return false;
    }
    out = val;
    return true;
}

bool parseDay(const string &tok, int &out) {
    long long val = 0;
    if (!parseSigned(tok, val)) {
        return false;
    }
    if (!inRange(val, 1, 31)) {
        return false;
    }
    out = (int)val;
    return true;
}

bool parseBudget(const string &tok, long long &out) {
    long long val = 0;
    if (!parseSigned(tok, val)) {
        return false;
    }
    if (!inRange(val, 0, 100000000LL)) {
        return false;
    }
    out = val;
    return true;
}

bool parseRankK(const string &tok, int &out) {
    long long val = 0;
    if (!parseSigned(tok, val)) {
        return false;
    }
    if (!inRange(val, 1, 50)) {
        return false;
    }
    out = (int)val;
    return true;
}
