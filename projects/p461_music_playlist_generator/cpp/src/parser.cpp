#include "app.hpp"

#include <cctype>

bool tokenize_line(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        bool space = (ch == ' ' || ch == '\t' || ch == '\n' ||
                      ch == '\r' || ch == '\v' || ch == '\f');
        if (space) {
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
    return tokens.size() > 0;
}

bool parse_int(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000L) {
            return false;
        }
        index += 1;
    }
    out = (int)(sign * value);
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_word(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '!' || text[i] > '~') {
            return false;
        }
    }
    return true;
}

bool int_in(const std::string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}
