#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseSignedInt(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        start = 1;
        negative = true;
    }
    if (start >= text.size() || text.size() - start > 15) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

ParseResult parseId(const std::string &text) {
    long long value = 0;
    if (!parseSignedInt(text, value)) {
        return ParseResult{false, 0, "ERR ARG", ""};
    }
    if (value < 1 || value > MAX_ID) {
        return ParseResult{false, 0, "ERR RANGE", ""};
    }
    return ParseResult{true, static_cast<int>(value), "", ""};
}

ParseResult parseSev(const std::string &text) {
    long long value = 0;
    if (!parseSignedInt(text, value)) {
        return ParseResult{false, 0, "ERR ARG", ""};
    }
    if (value < 1 || value > 5) {
        return ParseResult{false, 0, "ERR RANGE", ""};
    }
    return ParseResult{true, static_cast<int>(value), "", ""};
}

ParseResult parseRisk(const std::string &text) {
    long long value = 0;
    if (!parseSignedInt(text, value)) {
        return ParseResult{false, 0, "ERR ARG", ""};
    }
    if (value < 0 || value > MAX_RISK) {
        return ParseResult{false, 0, "ERR RANGE", ""};
    }
    return ParseResult{true, static_cast<int>(value), "", ""};
}

ParseResult parseState(const std::string &text) {
    if (text == "OPEN" || text == "TRIAGED" || text == "CLOSED") {
        return ParseResult{true, 0, "", text};
    }
    return ParseResult{false, 0, "ERR ARG", ""};
}

ParseResult parseAsset(const std::string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return ParseResult{false, 0, "ERR ARG", ""};
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!digit && !lower && !upper && ch != '_' && ch != '-') {
            return ParseResult{false, 0, "ERR ARG", ""};
        }
    }
    return ParseResult{true, 0, "", text};
}

ParseResult parseFilterState(const std::string &text) {
    if (text == "*" || text == "ANY") {
        return ParseResult{true, 0, "", "*"};
    }
    return parseState(text);
}
