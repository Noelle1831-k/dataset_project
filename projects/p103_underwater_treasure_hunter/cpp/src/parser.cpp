#include "app.hpp"

#include <cctype>

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool parseInteger(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long magnitude = 0;
    const long long limit = 1000000000LL;
    while (index < token.size()) {
        unsigned char ch = static_cast<unsigned char>(token[index]);
        if (!std::isdigit(ch)) {
            return false;
        }
        magnitude = magnitude * 10 + static_cast<long long>(ch - '0');
        if (magnitude > limit) {
            return false;
        }
        index += 1;
    }
    value = (sign < 0) ? -magnitude : magnitude;
    return true;
}

bool parsePositive(const std::string &token, int limit, int &value) {
    long long parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed <= 0 || parsed > static_cast<long long>(limit)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseCount(const std::vector<std::string> &tokens, std::size_t index,
                int default_value, int limit, int &value) {
    if (index >= tokens.size()) {
        value = default_value;
        return true;
    }
    long long parsed = 0;
    if (!parseInteger(tokens[index], parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > static_cast<long long>(limit)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}
