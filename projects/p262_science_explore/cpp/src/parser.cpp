#include "app.hpp"

#include <sstream>

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int field_index(const std::string &text) {
    const char *names[] = {"PHYS", "CHEM", "BIO"};
    for (int i = 0; i < 3; ++i) {
        if (text == names[i]) {
            return i;
        }
    }
    return -1;
}

std::string field_name(int code) {
    const char *names[] = {"PHYS", "CHEM", "BIO"};
    if (code >= 0 && code < 3) {
        return names[code];
    }
    return "ALL";
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_bounded(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (pos == text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            value = 1000000;
        }
        ++pos;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
