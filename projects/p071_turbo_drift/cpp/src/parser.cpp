#include "app.hpp"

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

bool parseIntStrict(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2147483647LL) {
            return false;
        }
        index += 1;
    }
    value = static_cast<int>(sign * parsed);
    return true;
}

bool validId(const std::string &token) {
    if (token.size() < 1 || token.size() > 8) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit) {
            return false;
        }
    }
    return true;
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}
