#include "app.hpp"
#include <algorithm>
#include <cctype>

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' ||
        ch == '\n' || ch == '\f' || ch == '\v';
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

bool valid_token(const std::string &value, std::size_t max_length) {
    if (value.empty() || value.size() > max_length) {
        return false;
    }
    std::size_t index = 0;
    while (index < value.size()) {
        char ch = value[index];
        bool alnum = (ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '.' && ch != '-' && ch != ':') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    long long sign = 1;
    std::size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > MAX_NUMBER) {
            return false;
        }
        index += 1;
    }
    out = sign * value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

std::string command_name(const std::string &token) {
    std::string result = token;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}
