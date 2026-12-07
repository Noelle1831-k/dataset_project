#include "app.hpp"

#include <sstream>

std::vector<std::string> split_ws(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int parse_int(const std::string &token, int low, int high) {
    if (token.empty() || token.size() > 9) {
        return -1;
    }
    long long value = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return -1;
        }
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) {
        return -1;
    }
    return static_cast<int>(value);
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (char ch : token) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

char parse_dir(const std::string &token) {
    if (token.size() != 1) {
        return '\0';
    }
    char ch = token[0];
    if (ch == 'U' || ch == 'D' || ch == 'L' || ch == 'R') {
        return ch;
    }
    return '\0';
}
