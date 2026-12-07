#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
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

bool parseInt(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    long long sign = 1;
    std::size_t index = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (index < tok.size()) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            value = INT_LIMIT;
        }
        index += 1;
    }
    out = sign * value;
    return true;
}

bool parseArgs(const std::vector<std::string> &tokens, std::vector<long long> &out) {
    out.clear();
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        long long value = 0;
        if (!parseInt(tokens[i], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}
