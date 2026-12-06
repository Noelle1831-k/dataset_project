#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t begin = index;
        while (index < line.size() && !is_space_char(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(begin, index - begin));
    }
    return tokens;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long limit = negative ? 2147483648LL : 2147483647LL;
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > limit) {
            return false;
        }
        index += 1;
    }
    out = negative ? -value : value;
    return true;
}

bool parse_positive(const std::string &text, int &out) {
    long long value = 0;
    if (!parse_int(text, value) || value <= 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_non_negative(const std::string &text, long long &out) {
    long long value = 0;
    if (!parse_int(text, value) || value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool parse_ident(const std::string &text, std::string &out) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool low = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!low && !digit && ch != '_') {
            return false;
        }
    }
    out = text;
    return true;
}

bool parse_priority(const std::string &text, int &out) {
    long long value = 0;
    if (!parse_int(text, value) || value < 1 || value > 5) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
