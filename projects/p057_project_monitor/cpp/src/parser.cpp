#include "app.hpp"

namespace pm {

namespace {

bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return true;
    }
    if (ch == '\n' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

bool isLetterChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return false;
}

}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (isSpaceChar(ch)) {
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

bool parseInteger(const std::string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 10) {
        return false;
    }
    long long total = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + static_cast<long long>(ch - '0');
    }
    total = total * static_cast<long long>(sign);
    if (total < -static_cast<long long>(INT_LIMIT) || total > static_cast<long long>(INT_LIMIT)) {
        return false;
    }
    out = static_cast<int>(total);
    return true;
}

bool parseRange(const std::string &token, int low, int high, int &out) {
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
    if (token.empty() || token.size() > static_cast<size_t>(ID_MAX_LEN)) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (isLetterChar(ch)) {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool arity(const std::vector<std::string> &tokens, int expected) {
    return static_cast<int>(tokens.size()) == expected;
}

}
