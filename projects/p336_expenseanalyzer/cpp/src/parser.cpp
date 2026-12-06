#include "app.hpp"

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool parseIntToken(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        if (!isDigitChar(token[i])) {
            return false;
        }
        acc = acc * 10 + (token[i] - '0');
        if (acc > 1000000001LL) {
            acc = 1000000001LL;
        }
    }
    value = (int)(negative ? -acc : acc);
    return true;
}

bool parsePositiveToken(const string &token, int &value, string &code) {
    int parsed = 0;
    if (!parseIntToken(token, parsed)) {
        code = "SYNTAX";
        return false;
    }
    if (parsed <= 0 || parsed > 1000000000) {
        code = "ARG";
        return false;
    }
    value = parsed;
    return true;
}

bool parseWordToken(const string &token, string &value) {
    if (token.empty() || token.size() > 40) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = isDigitChar(ch);
        if (!lower && !digit) {
            return false;
        }
    }
    value = token;
    return true;
}

vector<string> splitLine(const string &raw) {
    vector<string> tokens;
    string current;
    size_t index = 0;
    while (index < raw.size()) {
        char ch = raw[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
        index += 1;
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}
