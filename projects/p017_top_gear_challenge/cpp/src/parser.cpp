#include "app.hpp"
#include <cctype>
#include <sstream>

std::vector<std::string> parse_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long number = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
    }
    number *= sign;
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool parse_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
