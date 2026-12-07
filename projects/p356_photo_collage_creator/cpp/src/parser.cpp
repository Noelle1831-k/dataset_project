#include "app.hpp"

static const long long INT_LIMIT = 1000000000LL;

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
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

bool parseInteger(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
        if (token[0] == '-') {
            sign = -1;
        }
    }
    if (start == token.size()) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > INT_LIMIT) {
            return false;
        }
    }
    value = sign * magnitude;
    return true;
}

bool readValues(const std::vector<std::string> &tokens, int first,
                int count, std::vector<long long> &values) {
    if (tokens.size() != static_cast<std::size_t>(first + count)) {
        return false;
    }
    values.clear();
    for (int offset = 0; offset < count; offset += 1) {
        long long value = 0;
        if (!parseInteger(tokens[static_cast<std::size_t>(first + offset)],
                          value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}
