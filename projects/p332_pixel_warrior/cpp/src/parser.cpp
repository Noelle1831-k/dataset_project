#include "app.hpp"

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
            ch == '\v' || ch == '\f') {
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

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 12) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long parsed = 0;
    for (size_t i = start; i < text.size(); ++i) {
        parsed = parsed * 10 + (text[i] - '0');
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 31) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool oneOf(const std::string &text, const std::vector<std::string> &allowed) {
    for (size_t i = 0; i < allowed.size(); ++i) {
        if (text == allowed[i]) {
            return true;
        }
    }
    return false;
}

Outcome failure(const std::string &code) {
    Outcome result;
    result.ok = false;
    result.error = code;
    return result;
}

Outcome success(const std::vector<std::string> &lines) {
    Outcome result;
    result.ok = true;
    result.lines = lines;
    return result;
}
