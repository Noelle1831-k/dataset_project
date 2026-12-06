#include "app.hpp"

bool isAsciiAlnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool validIdent(const std::string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (isAsciiAlnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool validMetric(const std::string &token) {
    if (token == "*") {
        return true;
    }
    return validIdent(token, MAX_METRIC_LEN);
}

bool parseInteger(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (magnitude <= 100000000000LL) {
            magnitude = magnitude * 10 + (ch - '0');
        }
    }
    out = negative ? -magnitude : magnitude;
    return true;
}

bool inValueRange(long long value) {
    return value >= -VALUE_LIMIT && value <= VALUE_LIMIT;
}

long long truncDiv(long long num, long long den) {
    if (den <= 0) {
        return 0;
    }
    return num / den;
}

bool parseCount(const std::string &token, long long &out) {
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 1 || value > 1000) {
        return false;
    }
    out = value;
    return true;
}

bool parseBp(const std::string &token, long long &out) {
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 0 || value > MAX_BP) {
        return false;
    }
    out = value;
    return true;
}
