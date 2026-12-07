#include "app.hpp"

static const std::string SPACE_CHARS = " \t\r\f\v";

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && SPACE_CHARS.find(line[pos]) != std::string::npos) {
            pos += 1;
        }
        std::size_t start = pos;
        while (pos < line.size() && SPACE_CHARS.find(line[pos]) == std::string::npos) {
            pos += 1;
        }
        if (pos > start) {
            tokens.push_back(line.substr(start, pos - start));
        }
    }
    return tokens;
}

bool parseInt(const std::string &token, ll &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = token[0] == '-' ? 1u : 0u;
    std::size_t digits = token.size() - start;
    if (digits == 0 || digits > 12) {
        return false;
    }
    for (std::size_t index = start; index < token.size(); index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    out = std::stoll(token);
    return true;
}

bool parseRange(const std::string &token, ll low, ll high, ll &out) {
    ll value = 0;
    if (!parseInt(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool isName(const std::string &token) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

ll floorDiv(ll numerator, ll denominator) {
    ll rest = numerator % denominator;
    return (numerator - rest) / denominator;
}
