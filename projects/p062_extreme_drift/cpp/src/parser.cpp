#include "app.hpp"

namespace drift {

std::vector<std::string> splitLine(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const std::string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = start; index < token.size(); ++index) {
        const char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return false;
        }
    }
    out = static_cast<int>(negative ? -value : value);
    return true;
}

bool parseBounded(const std::string &token, int low, int high, int &out) {
    int value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); ++index) {
        const char ch = token[index];
        const bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

}  // namespace drift
