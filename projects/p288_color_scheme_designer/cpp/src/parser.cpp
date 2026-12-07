#include "app.hpp"

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool isAllowedChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (isDigitChar(ch)) {
        return true;
    }
    return ch == '_' || ch == '-';
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseIntStrict(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        if (token.size() == 1) {
            return false;
        }
        negative = token[0] == '-';
        start = 1;
    }
    long long value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (!isDigitChar(ch)) {
            return false;
        }
        int digit = ch - '0';
        if (value > (922337203685477580LL - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    out = negative ? -value : value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

static bool tokenOk(const std::string &token, size_t maxLen, std::string &out) {
    if (token.empty() || token.size() > maxLen) {
        return false;
    }
    size_t i = 0;
    while (i < token.size()) {
        if (!isAllowedChar(token[i])) {
            return false;
        }
        i += 1;
    }
    out = token;
    return true;
}

bool parseId(const std::string &token, std::string &out) {
    return tokenOk(token, 16, out);
}

bool parseName(const std::string &token, std::string &out) {
    return tokenOk(token, 12, out);
}

bool parseField(const std::string &token, std::string &out) {
    if (token == "hue" || token == "sat" || token == "bri" || token == "name") {
        out = token;
        return true;
    }
    return false;
}
