#include "app.hpp"
#include <cctype>
#include <sstream>

std::vector<std::string> splitLine(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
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
    if (token[index] == '+' || token[index] == '-') {
        sign = token[index] == '-' ? -1 : 1;
        index += 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    for (; index < token.size(); index += 1) {
        char ch = token[index];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(parsed * sign);
    return true;
}

bool isId(const std::string &token) {
    if (token.empty() || token.size() > 20) {
        return false;
    }
    for (char ch : token) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool isSound(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        if (!(std::islower(static_cast<unsigned char>(ch)) ||
              std::isdigit(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool isField(const std::string &token) {
    return token == "sound" || token == "step" || token == "vel";
}

int bounded(const std::string &token, int low, int high, int &value) {
    if (!parseIntStrict(token, value)) {
        return 1;
    }
    if (value < low || value > high) {
        return 2;
    }
    return 0;
}
