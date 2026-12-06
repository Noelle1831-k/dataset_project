#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (digits >= 9) {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
    }
    if (negative) {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_bounded(const std::string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_integer(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool valid_name(const std::string &text, int limit) {
    if (text.empty()) {
        return false;
    }
    if (static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (letter || digit) {
            continue;
        }
        if (ch == '-' || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_id(const std::string &text) {
    return valid_name(text, MAX_ID_LEN);
}

bool valid_category(const std::string &text) {
    return valid_name(text, MAX_ID_LEN);
}
