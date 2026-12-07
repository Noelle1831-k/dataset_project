#include "app.hpp"
#include <cctype>

namespace dsx {

bool isAlphaChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isIdent(const std::string &token) {
    if (token.empty() || token.size() > static_cast<std::size_t>(MAX_IDENT)) {
        return false;
    }
    char head = token[0];
    if (!(isAlphaChar(head) || head == '_')) {
        return false;
    }
    std::size_t index = 1;
    while (index < token.size()) {
        char ch = token[index];
        if (!(isAlphaChar(ch) || isDigitChar(ch) || ch == '_')) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parseInteger(const std::string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    int digits = 0;
    for (std::size_t index = start; index < token.size(); index += 1) {
        if (!isDigitChar(token[index])) {
            return false;
        }
        digits += 1;
    }
    if (digits == 0 || digits > 11) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = start; index < token.size(); index += 1) {
        value = value * 10 + static_cast<long long>(token[index] - '0');
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < MIN_VALUE || value > MAX_VALUE) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseUint(const std::string &token, int &out) {
    int value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = value;
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::string token;
        while (index < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[index]))) {
            token.push_back(line[index]);
            index += 1;
        }
        tokens.push_back(token);
    }
    return tokens;
}

std::string commandOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string command = tokens[0];
    for (std::size_t index = 0; index < command.size(); index += 1) {
        char ch = command[index];
        if (ch >= 'a' && ch <= 'z') {
            command[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return command;
}

}  // namespace dsx
