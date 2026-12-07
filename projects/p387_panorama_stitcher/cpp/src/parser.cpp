#include "app.hpp"

#include <cctype>
#include <sstream>

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool count_args(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}

bool parse_integer(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    if (token.size() > 12) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t index = start; index < token.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    long long parsed = 0;
    std::size_t index = start;
    while (index < token.size()) {
        parsed = parsed * 10 + (token[index] - '0');
        ++index;
    }
    if (token[0] == '-') {
        parsed = -parsed;
    }
    if (parsed < -COORD_LIMIT || parsed > COORD_LIMIT) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_bounded(const std::string &token, int low, int high, int &value) {
    int parsed = 0;
    if (!parse_integer(token, parsed)) {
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
    std::size_t index = 0;
    while (index < token.size()) {
        char character = token[index];
        bool lower = character >= 'a' && character <= 'z';
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!lower && !upper && !digit && character != '_' && character != '-') {
            return false;
        }
        ++index;
    }
    return true;
}
