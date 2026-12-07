#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool parse_int(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        index = 1;
    }
    if (index >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (; index < tok.size(); index += 1) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return false;
        }
    }
    out = static_cast<int>(negative ? -value : value);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_name(const std::string &tok) {
    if (tok.empty() || tok.size() > 48) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::string upper_command(const std::string &tok) {
    std::string result = tok;
    for (size_t i = 0; i < result.size(); i += 1) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 32);
        }
    }
    return result;
}
