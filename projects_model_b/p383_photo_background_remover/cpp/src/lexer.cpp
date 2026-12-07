// Strict token decoding for the line-oriented photo editor.

#include "common.hpp"

namespace engine {

bool tokenizeLine(const std::string& line, std::vector<std::string>& tokens) {
    tokens.clear();
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
        if (static_cast<int>(tokens.size()) > MAX_TOKENS) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string& text, i64& value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 9) {
        return false;
    }
    i64 magnitude = 0;
    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (text[i] - '0');
    }
    value = negative ? -magnitude : magnitude;
    return true;
}

bool parseId(const std::string& text, std::string& pid) {
    if (text.empty() || static_cast<int>(text.size()) > ID_MAX) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    pid = text;
    return true;
}

bool parseRange(const std::string& text, i64 low, i64 high, i64& value) {
    i64 parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

}  // namespace engine
