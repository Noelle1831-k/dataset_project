#include "app.hpp"

static bool is_space_char(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' || c == '\v';
}

std::vector<std::string> split_ws(const std::string &line) {
    std::vector<std::string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && is_space_char(line[i])) {
            i++;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !is_space_char(line[i])) {
            i++;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool neg = false;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    long long val = 0;
    int digits = 0;
    for (size_t i = start; i < tok.size(); i++) {
        char c = tok[i];
        if (c < '0' || c > '9') {
            return false;
        }
        val = val * 10 + (long long)(c - '0');
        digits += 1;
        if (digits > 12) {
            return false;
        }
    }
    if (digits == 0) {
        return false;
    }
    out = neg ? -val : val;
    return true;
}

bool parse_positive(const std::string &tok, long long &out) {
    long long v = 0;
    if (!parse_int(tok, v)) {
        return false;
    }
    if (v <= 0) {
        return false;
    }
    out = v;
    return true;
}

bool parse_nonneg(const std::string &tok, long long &out) {
    long long v = 0;
    if (!parse_int(tok, v)) {
        return false;
    }
    if (v < 0) {
        return false;
    }
    out = v;
    return true;
}

bool valid_field(const std::string &tok) {
    if (tok.empty() || tok.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char c = tok[i];
        bool digit = c >= '0' && c <= '9';
        bool upper = c >= 'A' && c <= 'Z';
        bool lower = c >= 'a' && c <= 'z';
        if (!digit && !upper && !lower && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

int parse_state(const std::string &tok) {
    if (tok == "OPEN") {
        return 0;
    }
    if (tok == "LOCKED") {
        return 1;
    }
    if (tok == "ARCHIVED") {
        return 2;
    }
    return -1;
}
