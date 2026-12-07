#include "app.hpp"

namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t position = 0;
    while (position < line.size()) {
        while (position < line.size()) {
            char ch = line[position];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                break;
            }
            position += 1;
        }
        size_t start = position;
        while (position < line.size()) {
            char ch = line[position];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            position += 1;
        }
        if (start < position) {
            tokens.push_back(line.substr(start, position - start));
        }
    }
    return tokens;
}

bool parse_int(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 10) {
        return false;
    }
    long long value = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_name(const std::string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

}
