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

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2000000000LL) {
            parsed = 2000000000LL;
        }
        index += 1;
    }
    value = parsed * sign;
    return true;
}

bool parseUint(const std::string &text, long long low, long long high,
               long long &value) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validTitle(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        int code = static_cast<int>(text[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool validAddArgs(const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return false;
    }
    if (!validId(tokens[1]) || !validTitle(tokens[2])) {
        return false;
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!parseUint(tokens[3], 1, 5, priority)) {
        return false;
    }
    if (!parseUint(tokens[4], 1, 1440, duration)) {
        return false;
    }
    if (!parseUint(tokens[5], 0, 100000, deadline)) {
        return false;
    }
    return true;
}

bool parseWindow(const std::vector<std::string> &tokens, int &start, int &end) {
    if (tokens.size() != 3) {
        return false;
    }
    long long first = 0;
    long long last = 0;
    if (!parseUint(tokens[1], 0, 1440, first)) {
        return false;
    }
    if (!parseUint(tokens[2], 0, 1440, last)) {
        return false;
    }
    if (first >= last) {
        return false;
    }
    start = static_cast<int>(first);
    end = static_cast<int>(last);
    return true;
}
