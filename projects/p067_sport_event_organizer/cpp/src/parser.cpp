#include "app.hpp"

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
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

bool parse_integer(const std::string &text, long long &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[index] == '-') {
        negative = true;
        index += 1;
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
        index += 1;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool valid_word(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
