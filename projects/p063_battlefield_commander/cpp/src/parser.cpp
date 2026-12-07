#include "app.hpp"

#include <cctype>
#include <sstream>

std::string fail(const std::string &code) {
    return "ERR " + code;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const std::string &token, long long low, long long high, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (std::isdigit(static_cast<unsigned char>(token[i])) == 0) {
            return false;
        }
    }
    try {
        long long value = std::stoll(token);
        if (value < low || value > high) {
            return false;
        }
        out = value;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (std::size_t i = 1; i < token.size(); ++i) {
        char ch = token[i];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return false;
        }
    }
    return true;
}

bool parseKind(const std::string &token) {
    return token == "INF" || token == "CAV" || token == "ARC";
}

bool parseSector(const std::string &token, int &out) {
    long long value = 0;
    if (!parseInteger(token, 0, SECTOR_COUNT - 1, value)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
