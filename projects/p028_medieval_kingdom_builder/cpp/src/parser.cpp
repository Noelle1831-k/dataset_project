#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

bool isDigits(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parsePositive(const std::string &token, long long &value) {
    if (!isDigits(token)) {
        return false;
    }
    long long total = 0;
    for (std::size_t i = 0; i < token.size(); i += 1) {
        total = total * 10 + (token[i] - '0');
        if (total > VALUE_MAX) {
            return false;
        }
    }
    value = total;
    return true;
}

bool isName(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool isType(const std::string &token) {
    return typeIndex(token) >= 0;
}

int typeIndex(const std::string &token) {
    for (int i = 0; i < 5; i += 1) {
        if (token == TYPE_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

long long clampNonneg(long long value) {
    if (value > 0) {
        return value;
    }
    return 0;
}
