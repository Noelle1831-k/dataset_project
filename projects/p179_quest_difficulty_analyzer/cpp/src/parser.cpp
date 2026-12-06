#include "app.hpp"

std::vector<std::string> splitLine(const std::string &line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    const std::string allowed =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (allowed.find(text[i]) == std::string::npos) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        if (token.size() == 1) {
            return false;
        }
        negative = token[0] == '-';
        start = 1;
    }
    if (token.size() - start > 10) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < -2147483647LL - 1 || magnitude > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(magnitude);
    return true;
}

bool parseParams(const std::vector<std::string> &tokens, std::size_t start,
                 int &enemy, int &skill, int &time) {
    if (start + 3 != tokens.size()) {
        return false;
    }
    return parseInteger(tokens[start], enemy) &&
           parseInteger(tokens[start + 1], skill) &&
           parseInteger(tokens[start + 2], time);
}

bool inParamRange(int enemy, int skill, int time) {
    return enemy >= 1 && enemy <= 100 && skill >= 1 && skill <= 100 &&
           time >= 1 && time <= 1000;
}

bool validGrade(const std::string &token) {
    return token == "S" || token == "A" || token == "B" ||
           token == "C" || token == "D" || token == "ALL";
}

bool positiveK(const std::string &token, int &value) {
    if (!parseInteger(token, value)) {
        return false;
    }
    return value > 0;
}
