#include "app.hpp"

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string chunk;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (isSpaceChar(ch)) {
            if (chunk.size() > 0) {
                parts.push_back(chunk);
                chunk.clear();
            }
        } else {
            chunk.push_back(ch);
        }
    }
    if (chunk.size() > 0) {
        parts.push_back(chunk);
    }
    return parts;
}

bool isLowerIdent(const string &text) {
    if (text.empty()) {
        return false;
    }
    char first = text[0];
    if (first < 'a' || first > 'z') {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool okLower = ch >= 'a' && ch <= 'z';
        bool okDigit = ch >= '0' && ch <= '9';
        bool okExtra = ch == '_';
        if (!okLower && !okDigit && !okExtra) {
            return false;
        }
    }
    return true;
}

bool isCommandWord(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool okUpper = ch >= 'A' && ch <= 'Z';
        bool okExtra = ch == '_';
        if (!okUpper && !okExtra) {
            return false;
        }
    }
    return true;
}

bool parseDigits(const string &text, int &out) {
    out = 0;
    if (text.empty() || text.size() > 12) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    if (value > 1000000000000LL) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parseRanged(const string &text, int low, int high, int &out) {
    int value = 0;
    if (!parseDigits(text, value)) {
        out = 0;
        return false;
    }
    if (value < low || value > high) {
        out = 0;
        return false;
    }
    out = value;
    return true;
}

bool wantedArity(const vector<string> &tokens, size_t count) {
    return tokens.size() == count;
}

string fail(const string &code) {
    return "ERR " + code;
}
