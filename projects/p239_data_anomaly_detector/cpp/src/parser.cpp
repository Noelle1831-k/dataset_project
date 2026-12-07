#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool isAlphaNumChar(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool isValidId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (isAlphaNumChar(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

Parse parseInteger(const std::string &token) {
    Parse result;
    result.ok = false;
    result.value = 0;
    if (token.empty()) {
        return result;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index >= token.size()) {
        return result;
    }
    long long accum = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return result;
        }
        accum = accum * 10 + (ch - '0');
        if (accum > 1000000000LL) {
            return result;
        }
        index += 1;
    }
    if (negative) {
        accum = -accum;
    }
    if (accum < -1000000000LL || accum > 1000000000LL) {
        return result;
    }
    result.ok = true;
    result.value = static_cast<int>(accum);
    return result;
}

Parse parseValue(const std::string &token) {
    Parse result = parseInteger(token);
    if (!result.ok) {
        return result;
    }
    if (result.value < kValueMin || result.value > kValueMax) {
        result.ok = false;
    }
    return result;
}

Parse parseBounded(const std::string &token, int low, int high) {
    Parse result = parseInteger(token);
    if (!result.ok) {
        return result;
    }
    if (result.value < low || result.value > high) {
        result.ok = false;
    }
    return result;
}

bool parseId(const std::string &token, std::string &out) {
    if (!isValidId(token)) {
        return false;
    }
    out = token;
    return true;
}
