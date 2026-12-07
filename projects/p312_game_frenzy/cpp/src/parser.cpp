#include "app.hpp"

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

static bool isAlphaChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpaceChar(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !isSpaceChar(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
    }
    std::string body = token.substr(start);
    if (body.empty() || body.size() > 9) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = 0; index < body.size(); index += 1) {
        char ch = body[index];
        if (!isDigitChar(ch)) {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
    }
    out = negative ? -value : value;
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    if (!isAlphaChar(token[0])) {
        return false;
    }
    for (std::size_t index = 1; index < token.size(); index += 1) {
        char ch = token[index];
        if (!isAlphaChar(ch) && !isDigitChar(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
