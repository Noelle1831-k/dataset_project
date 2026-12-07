#include "app.hpp"

#include <sstream>

static bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool isIdChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (isDigit(ch)) {
        return true;
    }
    return ch == '_' || ch == '-';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

int parseInteger(const std::string &text) {
    if (text.empty()) {
        throw std::invalid_argument("empty integer");
    }
    std::size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        throw std::invalid_argument("missing digits");
    }
    long long value = 0;
    int digits = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (!isDigit(ch)) {
            throw std::invalid_argument("bad digit");
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        if (value > 2147483648LL) {
            throw std::invalid_argument("overflow");
        }
        index += 1;
    }
    if (digits == 0) {
        throw std::invalid_argument("missing digits");
    }
    value *= sign;
    if (value < -2147483648LL || value > 2147483647LL) {
        throw std::invalid_argument("overflow");
    }
    return static_cast<int>(value);
}

bool validId(const std::string &value) {
    if (value.empty() || value.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < value.size(); index += 1) {
        if (!isIdChar(value[index])) {
            return false;
        }
    }
    return true;
}

bool validTitle(const std::string &value) {
    if (value.empty() || value.size() > 40) {
        return false;
    }
    for (std::size_t index = 0; index < value.size(); index += 1) {
        if (value[index] == ' ' || value[index] == '\t') {
            return false;
        }
    }
    return true;
}
