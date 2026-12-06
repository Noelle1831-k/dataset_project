#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream reader(line);
    std::string token;
    while (reader >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool is_valid_id(const std::string &tok) {
    if (tok.size() == 0 || tok.size() > 24) {
        return false;
    }
    if (!is_ascii_alnum(tok[0])) {
        return false;
    }
    for (size_t index = 0; index < tok.size(); index += 1) {
        char ch = tok[index];
        if (is_ascii_alnum(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const std::string &tok, int &value) {
    if (tok.size() == 0) {
        return false;
    }
    bool negative = tok[0] == '-';
    size_t start = negative ? 1 : 0;
    size_t digits = tok.size() - start;
    if (digits == 0 || digits > 9) {
        return false;
    }
    int parsed = 0;
    for (size_t index = start; index < tok.size(); index += 1) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parse_in_range(const std::string &tok, int low, int high, int &value, std::string &code) {
    int parsed = 0;
    if (!parse_int(tok, parsed)) {
        code = "SYNTAX";
        return false;
    }
    if (parsed < low || parsed > high) {
        code = "RANGE";
        return false;
    }
    value = parsed;
    code.clear();
    return true;
}

std::string to_upper(const std::string &tok) {
    std::string upper;
    upper.reserve(tok.size());
    for (size_t index = 0; index < tok.size(); index += 1) {
        char ch = tok[index];
        if (ch >= 'a' && ch <= 'z') {
            upper.push_back(static_cast<char>(ch - 32));
        } else {
            upper.push_back(ch);
        }
    }
    return upper;
}

std::string match_enum(const std::string &tok, const std::vector<std::string> &allowed) {
    std::string upper = to_upper(tok);
    for (size_t index = 0; index < allowed.size(); index += 1) {
        if (upper == allowed[index]) {
            return allowed[index];
        }
    }
    return std::string();
}

int trunc_div(int numerator, int denominator) {
    if (denominator == 0) {
        return 0;
    }
    if (numerator < 0) {
        return -((-numerator) / denominator);
    }
    return numerator / denominator;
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
