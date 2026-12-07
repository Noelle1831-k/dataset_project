#include "app.hpp"

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> out;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return out;
}

bool isIntToken(const std::string &tok) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (std::size_t i = start; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parseIntToken(const std::string &tok, long long &out) {
    if (!isIntToken(tok)) {
        return false;
    }
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
    }
    long long value = 0;
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            continue;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000000LL;
        }
    }
    out = sign * value;
    return true;
}

bool parseRange(const std::string &tok, int lo, int hi, int &out) {
    long long value = 0;
    if (!parseIntToken(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool isValidId(const std::string &tok) {
    if (tok.empty() || tok.size() > 15) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alphaNum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                        (ch >= '0' && ch <= '9');
        if (alphaNum) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}
