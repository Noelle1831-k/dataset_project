#include "app.hpp"

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (start < i) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool parse_int(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        i = 1;
    }
    if (i >= token.size()) {
        return false;
    }
    long long value = 0;
    while (i < token.size()) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool arity(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}

std::string command_of(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    return tokens[0];
}
