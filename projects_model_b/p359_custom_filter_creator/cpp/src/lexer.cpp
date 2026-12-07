#include "common.hpp"

namespace engine {

static bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

std::string split_pairs(const std::vector<std::string> &tokens, Fields &fields) {
    for (size_t index = 0; index < tokens.size(); ++index) {
        const std::string &token = tokens[index];
        size_t pos = token.find('=');
        if (pos == std::string::npos || pos == 0 || pos + 1 == token.size()) {
            return "BAD_KEY";
        }
        std::string key = token.substr(0, pos);
        for (size_t k = 0; k < key.size(); ++k) {
            key[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(key[k])));
        }
        if (fields.find(key) != fields.end()) {
            return "DUP_KEY";
        }
        fields[key] = token.substr(pos + 1);
    }
    if (static_cast<i64>(fields.size()) > kMaxTokens) {
        return "TOO_MANY_TOKENS";
    }
    return "";
}

bool decode_int(const std::string &raw, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    size_t start = 0;
    i64 sign = 1;
    if (raw[0] == '+' || raw[0] == '-') {
        if (raw[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        if (!is_ascii_digit(raw[index])) {
            return false;
        }
        value = value * 10 + (raw[index] - '0');
        if (value > 999999) {
            return false;
        }
    }
    out = sign * value;
    return true;
}

std::string decode_bounded(const std::string &raw, i64 low, i64 high, i64 &out) {
    i64 value = 0;
    if (!decode_int(raw, value)) {
        return "BAD_INT";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    out = value;
    return "";
}

std::string decode_word(const std::string &raw, const std::vector<std::string> &allowed, std::string &out) {
    if (raw.empty()) {
        return "BAD_KEY";
    }
    std::string upper = raw;
    for (size_t index = 0; index < upper.size(); ++index) {
        upper[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(upper[index])));
    }
    if (std::find(allowed.begin(), allowed.end(), upper) == allowed.end()) {
        return "BAD_VALUE";
    }
    out = upper;
    return "";
}

}  // namespace engine
