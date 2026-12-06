#include "app.hpp"

#include <cctype>

std::vector<std::string> split_words(const std::string &line) {
    std::vector<std::string> words;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        words.push_back(line.substr(start, index - start));
    }
    return words;
}

bool parse_int(const std::string &token, int low, int high, int *out) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = static_cast<int>(value);
    return true;
}

bool parse_name(const std::string &token, std::string *out) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    for (char ch : token) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    *out = token;
    return true;
}
