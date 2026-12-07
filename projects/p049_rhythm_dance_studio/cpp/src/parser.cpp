#include "app.hpp"
#include <cctype>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
        if (index == token.size()) {
            return false;
        }
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 15) {
        return false;
    }
    for (char ch : token) {
        bool letter = std::isalpha(static_cast<unsigned char>(ch)) != 0;
        bool digit = std::isdigit(static_cast<unsigned char>(ch)) != 0;
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validText(const std::string &token, size_t limit) {
    if (token.empty() || token.size() > limit) {
        return false;
    }
    for (char ch : token) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

int clampInt(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
