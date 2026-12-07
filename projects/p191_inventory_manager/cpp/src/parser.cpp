#include "app.hpp"

namespace app {

const char *const ERR_ARGS = "ERR ARGS";
const char *const ERR_RANGE = "ERR RANGE";
const char *const ERR_SKU = "ERR SKU";
const char *const ERR_STATE = "ERR STATE";
const char *const ERR_CASH = "ERR CASH";
const char *const ERR_CAPACITY = "ERR CAPACITY";
const char *const ERR_NOENT = "ERR NOENT";
const char *const ERR_UNDO = "ERR UNDO";
const char *const ERR_CMD = "ERR CMD";

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (is_space(ch)) {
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

bool parse_int(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long acc = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > MAX_ABS + 1) {
            return false;
        }
        index += 1;
    }
    value = negative ? -acc : acc;
    return true;
}

bool int_arg(const std::vector<std::string> &tokens, std::size_t index, long long &value) {
    if (index >= tokens.size()) {
        return false;
    }
    long long parsed = 0;
    if (!parse_int(tokens[index], parsed)) {
        return false;
    }
    if (parsed < -MAX_ABS || parsed > MAX_ABS) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_sku(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

}  // namespace app
