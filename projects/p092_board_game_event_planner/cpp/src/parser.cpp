#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace {

bool is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch == '_' || ch == '-') {
        return true;
    }
    return false;
}

bool is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

}  // namespace

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string buffer;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (is_blank(ch)) {
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
        } else {
            buffer.push_back(ch);
        }
    }
    if (!buffer.empty()) {
        tokens.push_back(buffer);
    }
    return tokens;
}

int parse_int(const std::string &text, int low, int high, bool &valid) {
    valid = false;
    if (text.empty()) {
        return 0;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        return 0;
    }
    long long value = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 10000000000LL) {
            return 0;
        }
    }
    value *= sign;
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return 0;
    }
    valid = true;
    return static_cast<int>(value);
}

bool is_name(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (!is_word_char(text[i])) {
            return false;
        }
    }
    return true;
}

bool date_parts_ok(int value) {
    int month = (value / 100) % 100;
    int day = value % 100;
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > 31) {
        return false;
    }
    return true;
}

bool arity(const std::vector<std::string> &tokens, std::size_t want) {
    return tokens.size() == want;
}

Outcome make_ok(const std::vector<std::string> &lines) {
    Outcome out;
    out.ok = true;
    out.lines = lines;
    return out;
}

Outcome make_err(const std::string &code) {
    Outcome out;
    out.ok = false;
    out.lines.push_back("ERR " + code);
    return out;
}
