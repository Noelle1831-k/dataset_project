#include "app.hpp"

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r';
}

void splitWs(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    int i = 0;
    int n = (int)line.size();
    while (i < n) {
        while (i < n && isSpaceChar(line[i])) {
            i += 1;
        }
        int start = i;
        while (i < n && !isSpaceChar(line[i])) {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
}

bool parseIntToken(const std::string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t start = 1;
    if (tok[0] != '+' && tok[0] != '-') {
        start = 0;
    }
    if (start >= tok.size() || tok.size() - start > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (start == 1 && tok[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool validName(const std::string &name) {
    if (name.size() == 0 || name.size() > (size_t)MAX_NAME) {
        return false;
    }
    char first = name[0];
    bool firstOk = (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z');
    if (!firstOk) {
        return false;
    }
    for (size_t i = 1; i < name.size(); i += 1) {
        char ch = name[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool other = (ch >= '0' && ch <= '9') || ch == '_';
        if (!letter && !other) {
            return false;
        }
    }
    return true;
}

bool parseCap(const std::string &tok, long long &out) {
    long long value = 0;
    if (!parseIntToken(tok, value) || value < 1 || value > MAX_CAP) {
        return false;
    }
    out = value;
    return true;
}

bool parseValue(const std::string &tok, long long &out) {
    long long value = 0;
    if (!parseIntToken(tok, value) || value < MIN_VALUE || value > MAX_VALUE) {
        return false;
    }
    out = value;
    return true;
}

bool parsePositive(const std::string &tok, long long &out) {
    long long value = 0;
    if (!parseIntToken(tok, value) || value <= 0) {
        return false;
    }
    out = value;
    return true;
}
