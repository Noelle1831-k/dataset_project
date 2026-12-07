#include "app.hpp"
#include <sstream>
#include <cctype>

namespace parser {

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int parse_range(const std::string &text, int low, int high) {
    if (text.empty()) {
        return -1;
    }
    int start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start == static_cast<int>(text.size())) {
        return -1;
    }
    long long value = 0;
    for (int i = start; i < static_cast<int>(text.size()); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return -1;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return -1;
        }
    }
    value = value * sign;
    if (value < low || value > high) {
        return -1;
    }
    return static_cast<int>(value);
}

bool valid_name(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (isspace(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    return true;
}

}
