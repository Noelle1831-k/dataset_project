#include "app.hpp"

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return ch == '\v' || ch == '\f';
}

static bool isLowerChar(char ch) {
    return ch >= 'a' && ch <= 'z';
}

static bool isUpperChar(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    std::size_t length = line.size();
    while (index < length) {
        while (index < length && isSpaceChar(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        std::size_t start = index;
        while (index < length && !isSpaceChar(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseStrictInt(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    long long value = 0;
    int digits = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (!isDigitChar(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
        digits += 1;
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    out = (int)(sign * (int)value);
    return true;
}

bool isValidId(const std::string &text) {
    if (text.size() < 1 || text.size() > 12) {
        return false;
    }
    if (!isLowerChar(text[0])) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (isLowerChar(ch) || isDigitChar(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool isValidName(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (isLowerChar(ch) || isUpperChar(ch) || isDigitChar(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}
