#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

bool parse_int(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+') {
        start = 1;
    } else if (text[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483647LL) {
            return false;
        }
    }
    value = static_cast<int>(sign * acc);
    return true;
}

bool parse_args(const std::vector<std::string> &tokens, int count, std::vector<int> &values) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return false;
    }
    values.clear();
    for (int index = 1; index <= count; index += 1) {
        int value = 0;
        if (!parse_int(tokens[index], value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return low <= value && value <= high;
}

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    }
    return value;
}
