#include "app.hpp"

#include <cstddef>

namespace {
const char *SPECIES[] = {"deer", "fox", "owl", "otter", "bear", "heron"};
const char *ZONES[] = {"A", "B", "C", "D"};

bool is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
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

bool parse_int(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
        if (index >= token.size()) {
            return false;
        }
    }
    int result = 0;
    int digits = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (!is_digit(ch)) {
            return false;
        }
        result = result * 10 + (ch - '0');
        digits += 1;
        if (result > 1000000) {
            return false;
        }
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    value = sign * result;
    return true;
}

bool parse_range(const std::string &token, int low, int high, int &value) {
    int parsed = 0;
    if (!parse_int(token, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_id(const std::string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    if (!is_letter(token[0])) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (!is_letter(ch) && !is_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_species(const std::string &token, std::string &species) {
    for (std::size_t i = 0; i < 6; i += 1) {
        if (token == SPECIES[i]) {
            species = SPECIES[i];
            return true;
        }
    }
    return false;
}

bool parse_zone(const std::string &token, std::string &zone) {
    for (std::size_t i = 0; i < 4; i += 1) {
        if (token == ZONES[i]) {
            zone = ZONES[i];
            return true;
        }
    }
    return false;
}
