#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (std::isspace(code)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool isWordChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_' || ch == '-';
}

int parseIntRange(const std::string &token, int low, int high) {
    if (token.empty()) {
        throw CliError("ARG");
    }
    int start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == static_cast<int>(token.size())) {
        throw CliError("ARG");
    }
    long long value = 0;
    for (int i = start; i < static_cast<int>(token.size()); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            throw CliError("ARG");
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            throw CliError("ARG");
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        throw CliError("ARG");
    }
    return static_cast<int>(value);
}

std::string parseWord(const std::string &token, int maxLen) {
    if (token.size() < 1 || static_cast<int>(token.size()) > maxLen) {
        throw CliError("ARG");
    }
    for (char ch : token) {
        if (!isWordChar(ch)) {
            throw CliError("ARG");
        }
    }
    return token;
}

void requireCount(const std::vector<std::string> &tokens, std::size_t count) {
    if (tokens.size() != count) {
        throw CliError("ARG");
    }
}
