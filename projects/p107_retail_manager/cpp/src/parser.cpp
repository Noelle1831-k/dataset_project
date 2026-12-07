#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    } else if (tok[0] == '+') {
        return false;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = sign * value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (i == 0 && !alnum) {
            return false;
        }
        if (!alnum && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string upper_copy(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 32);
        }
    }
    return result;
}
