#include "app.hpp"

static const char *WORD_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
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

bool is_canonical_uint(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    if (text.size() > 1 && text[0] == '0') {
        return false;
    }
    return true;
}

bool parse_unsigned(const std::string &text, long long limit, long long &out) {
    if (!is_canonical_uint(text)) {
        return false;
    }
    long long value = 0;
    for (size_t index = 0; index < text.size(); index += 1) {
        int digit = text[index] - '0';
        if (value > (limit - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    if (value > limit) {
        return false;
    }
    out = value;
    return true;
}

bool parse_id(const std::string &text, long long &out) {
    long long value = 0;
    if (!parse_unsigned(text, MAX_ID, value)) {
        return false;
    }
    if (value < 1) {
        return false;
    }
    out = value;
    return true;
}

bool valid_word(const std::string &text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    int index = 0;
    while (index < static_cast<int>(text.size())) {
        if (std::strchr(WORD_CHARS, text[index]) == NULL) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_owner(const std::string &text) {
    return valid_word(text, MAX_OWNER);
}

bool parse_bounds(const std::string &low_text, const std::string &high_text, long long &low, long long &high) {
    long long parsed_low = 0;
    long long parsed_high = 0;
    if (!parse_unsigned(low_text, MAX_BYTES, parsed_low)) {
        return false;
    }
    if (!parse_unsigned(high_text, MAX_BYTES, parsed_high)) {
        return false;
    }
    if (parsed_low > parsed_high) {
        return false;
    }
    low = parsed_low;
    high = parsed_high;
    return true;
}
