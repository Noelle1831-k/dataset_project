#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        bool blank = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
        if (blank) {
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

bool parseInteger(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX_VALUE) {
            return false;
        }
        pos += 1;
    }
    out = sign * value;
    return true;
}

bool parseRanged(const std::string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool isIdentifier(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::string upperOf(const std::string &text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}
