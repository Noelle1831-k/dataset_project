#include "app.hpp"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\f' || ch == '\v') {
        return true;
    }
    return false;
}

Lines tokenize(const std::string &line) {
    Lines tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (is_space_char(ch)) {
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

bool is_identifier(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); ++index) {
        char ch = token[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    long long sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        index += 1;
    }
    out = sign * value;
    return true;
}

bool parse_positive(const std::string &token, int low, int high, int &out) {
    long long value = 0;
    if (!parse_integer(token, value)) {
        return false;
    }
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

std::string command_of(const Lines &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string name = tokens[0];
    for (std::size_t index = 0; index < name.size(); ++index) {
        char ch = name[index];
        if (ch >= 'a' && ch <= 'z') {
            name[index] = static_cast<char>(ch - 32);
        }
    }
    return name;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
