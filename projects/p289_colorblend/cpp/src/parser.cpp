#include "app.hpp"

#include <cctype>
#include <sstream>
#include <stdexcept>

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    char first = token[0];
    if (!std::isalpha(static_cast<unsigned char>(first))) {
        return false;
    }
    for (std::size_t index = 1; index < token.size(); ++index) {
        char ch = token[index];
        bool letter = std::isalnum(static_cast<unsigned char>(ch)) != 0;
        if (!letter && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

long long parse_int(const std::string &token, long long low, long long high) {
    if (token.empty()) {
        throw std::runtime_error("RANGE");
    }
    std::size_t index = 0;
    long long sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        ++index;
    }
    if (index == token.size()) {
        throw std::runtime_error("RANGE");
    }
    long long value = 0;
    for (; index < token.size(); ++index) {
        char ch = token[index];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            throw std::runtime_error("RANGE");
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            throw std::runtime_error("RANGE");
        }
    }
    value *= sign;
    if (value < low || value > high) {
        throw std::runtime_error("RANGE");
    }
    return value;
}

std::string require_id(const std::string &token) {
    if (!valid_id(token)) {
        throw std::runtime_error("ID");
    }
    return token;
}
