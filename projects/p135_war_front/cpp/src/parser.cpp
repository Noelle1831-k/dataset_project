#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool parse_int(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = pos; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool parse_args(const std::vector<std::string> &tokens, int count, std::vector<int> &out) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return false;
    }
    out.clear();
    for (int i = 1; i <= count; ++i) {
        int value = 0;
        if (!parse_int(tokens[i], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return low <= value && value <= high;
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
