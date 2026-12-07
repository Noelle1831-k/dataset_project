#include "app.hpp"

static bool isSpaceChar(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return ch == '\v' || ch == '\f';
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (isSpaceChar(ch)) {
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

bool isAsciiAlnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= '0' && ch <= '9';
}

bool isValidId(const std::string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (!isAsciiAlnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool isValidTag(const std::string &tok) {
    if (tok.empty()) {
        return false;
    }
    return tok.size() <= 24;
}

bool parseInteger(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        index = 1;
        if (index >= tok.size()) {
            return false;
        }
    }
    long long value = 0;
    while (index < tok.size()) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool parseIntIn(const std::string &tok, int low, int high, int &out) {
    int value = 0;
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}
