#include "app.hpp"

std::string upperText(const std::string &text) {
    std::string folded = text;
    size_t index = 0;
    while (index < folded.size()) {
        char ch = folded[index];
        if (ch >= 'a' && ch <= 'z') {
            folded[index] = static_cast<char>(ch - 'a' + 'A');
        }
        index += 1;
    }
    return folded;
}

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parseInteger(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    int digits = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        digits += 1;
    }
    if (digits > MAX_INT_DIGITS) {
        return false;
    }
    long long magnitude = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        magnitude = magnitude * 10 + static_cast<long long>(text[index] - '0');
    }
    if (text[0] == '-') {
        out = -magnitude;
    } else {
        out = magnitude;
    }
    return true;
}

bool parseBounded(const std::string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validName(const std::string &text) {
    if (text.size() < 1 || text.size() > static_cast<size_t>(MAX_NAME_LEN)) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool sameName(const std::string &left, const std::string &right) {
    return upperText(left) == upperText(right);
}
