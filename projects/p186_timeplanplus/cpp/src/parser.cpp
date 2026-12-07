#include "app.hpp"

#include <cstddef>

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); ++index) {
        const char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

bool parseInteger(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long acc = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
        if (acc > 1000000000LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        value = static_cast<int>(-acc);
    } else {
        value = static_cast<int>(acc);
    }
    return true;
}

std::string parseBounded(const std::string &text, int low, int high, int &value) {
    int parsed = 0;
    if (!parseInteger(text, parsed)) {
        return "BAD_INT";
    }
    if (parsed < low || parsed > high) {
        return "BAD_RANGE";
    }
    value = parsed;
    return "";
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        const char ch = text[index];
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string parseId(const std::string &text, std::string &value) {
    if (!validId(text)) {
        return "BAD_ID";
    }
    value = text;
    return "";
}
