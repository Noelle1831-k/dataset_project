#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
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

bool parse_int(const std::string &text, long long &out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    std::size_t pos = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    for (std::size_t i = pos; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (std::size_t i = pos; i < text.size(); i += 1) {
        value = value * 10 + (text[i] - '0');
        if (value > MAX_MAGNITUDE) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit) {
            return false;
        }
    }
    return true;
}
