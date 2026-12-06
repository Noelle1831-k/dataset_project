#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        if (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
            i += 1;
            continue;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    } else if (text[0] == '+') {
        i = 1;
    }
    if (i >= text.size()) {
        return false;
    }
    if (text.size() - i > 12) {
        return false;
    }
    long long acc = 0;
    while (i < text.size()) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
        i += 1;
    }
    value = negative ? -acc : acc;
    return true;
}

bool parseBounded(const std::string &text, int low, int high, int &value) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool validId(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool checkArity(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}
