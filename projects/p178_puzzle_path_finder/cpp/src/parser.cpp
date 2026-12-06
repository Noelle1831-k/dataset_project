#include "app.hpp"

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &token, long long &value) {
    const long long limit = 2147483647LL;
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long magnitude = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (magnitude > (limit - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
        index += 1;
    }
    value = magnitude * sign;
    return true;
}

char parse_dir(const std::string &token) {
    if (token.size() != 1) {
        return '\0';
    }
    char direction = token[0];
    if (direction == 'U' || direction == 'D' ||
        direction == 'L' || direction == 'R') {
        return direction;
    }
    return '\0';
}

bool in_bounds(int width, int height, int x, int y) {
    return x >= 1 && x <= width && y >= 1 && y <= height;
}

char rotate_dir(char direction) {
    if (direction == 'U') {
        return 'R';
    }
    if (direction == 'R') {
        return 'D';
    }
    if (direction == 'D') {
        return 'L';
    }
    return 'U';
}
