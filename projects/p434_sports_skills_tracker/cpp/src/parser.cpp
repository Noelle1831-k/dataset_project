#include "app.hpp"

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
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

bool parse_int(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t idx = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        idx = 1;
    }
    if (idx >= token.size()) {
        return false;
    }
    long long value = 0;
    while (idx < token.size()) {
        char ch = token[idx];
        if (!is_digit(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        idx += 1;
    }
    out = negative ? -value : value;
    return true;
}

bool is_ident(const std::string &token, int max_len) {
    if (token.empty() || (int)token.size() > max_len) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (is_digit(ch) || is_alpha(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}
