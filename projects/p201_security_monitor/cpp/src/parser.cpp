#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

namespace mon {

static bool isNameChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch == '_' || ch == '.' || ch == '-') {
        return true;
    }
    return false;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    size_t index = 0;
    while (index < line.size()) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
        index += 1;
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool isName(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (!isNameChar(text[i])) {
            return false;
        }
    }
    return true;
}

bool parseStrictInt(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long parsed = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_ID) {
            return false;
        }
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parseBounded(const std::vector<std::string> &tokens, size_t index, long long low, long long high, long long &value) {
    if (index >= tokens.size()) {
        return false;
    }
    long long parsed = 0;
    if (!parseStrictInt(tokens[index], parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

std::string classifyError(const std::vector<std::string> &tokens, size_t index, long long low, long long high) {
    if (index >= tokens.size()) {
        return "ERR ARGS";
    }
    long long parsed = 0;
    if (!parseStrictInt(tokens[index], parsed)) {
        return "ERR NUM";
    }
    if (parsed < low || parsed > high) {
        return "ERR RANGE";
    }
    return "";
}

}  // namespace mon
