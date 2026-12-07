#include "app.hpp"

/* Tokenizer plus strict canonical integer parsing shared by all commands. */

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool all_digits(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_uint(const std::string &text, ll limit, ll &out) {
    if (text.empty()) {
        return false;
    }
    if (!all_digits(text)) {
        return false;
    }
    if (text.size() > 1 && text[0] == '0') {
        return false;
    }
    ll value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        int digit = static_cast<int>(text[i] - '0');
        value = value * 10 + digit;
        if (value > limit) {
            return false;
        }
    }
    out = value;
    return true;
}

bool valid_cat(const std::string &text) {
    if (text.empty() || text.size() > MAX_CAT) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < 'A' || text[i] > 'Z') {
            return false;
        }
    }
    return true;
}

const char *num_error(const std::string &text, ll limit, ll low, ll &out) {
    if (!all_digits(text)) {
        return "SYNTAX";
    }
    ll value = 0;
    if (!parse_uint(text, limit, value) || value < low) {
        return "ARG";
    }
    out = value;
    return nullptr;
}
