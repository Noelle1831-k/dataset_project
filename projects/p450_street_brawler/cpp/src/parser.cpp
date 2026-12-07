#include "app.hpp"

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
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

bool parseIntStrict(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
    }
    if (negative) {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

bool isIdentifier(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool isName(const std::string &text) {
    if (!isIdentifier(text)) {
        return false;
    }
    if (text[0] >= '0' && text[0] <= '9') {
        return false;
    }
    return true;
}

bool expectTokens(const std::vector<std::string> &tokens, int minimum, int maximum) {
    int count = static_cast<int>(tokens.size());
    return count >= minimum && count <= maximum;
}
