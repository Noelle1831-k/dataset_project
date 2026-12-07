#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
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

bool parse_int(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (tok[pos] == '-') {
        sign = -1;
        pos += 1;
    } else if (tok[pos] == '+') {
        pos += 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        pos += 1;
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool parse_name(const std::string &tok, std::string &out) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= 'A' && ch <= 'Z') && ch != '_') {
            return false;
        }
    }
    out = tok;
    return true;
}
