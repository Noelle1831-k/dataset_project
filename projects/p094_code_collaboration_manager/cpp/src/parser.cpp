#include "app.hpp"

static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
static const char *PATH_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-/.";

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (std::size_t idx = 0; idx < line.size(); idx++) {
        char ch = line[idx];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool isIntToken(const std::string &tok) {
    std::size_t idx = (tok.size() > 0 && tok[0] == '-') ? 1 : 0;
    if (idx >= tok.size()) {
        return false;
    }
    while (idx < tok.size()) {
        if (tok[idx] < '0' || tok[idx] > '9') {
            return false;
        }
        idx++;
    }
    return true;
}

bool parseInteger(const std::string &tok, long long &out) {
    if (!isIntToken(tok)) {
        return false;
    }
    std::size_t idx = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        idx = 1;
    }
    long long value = 0;
    while (idx < tok.size()) {
        value = value * 10 + static_cast<long long>(tok[idx] - '0');
        if (value > 2000000000LL) {
            value = 2000000000LL;
        }
        idx++;
    }
    out = negative ? -value : value;
    return true;
}

bool inRange(const std::string &tok, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validText(const std::string &tok, std::size_t limit, const char *allowed) {
    if (tok.empty() || tok.size() > limit) {
        return false;
    }
    for (std::size_t idx = 0; idx < tok.size(); idx++) {
        if (std::strchr(allowed, tok[idx]) == NULL) {
            return false;
        }
    }
    return true;
}

bool validId(const std::string &tok) {
    return validText(tok, 16, ID_CHARS);
}

bool validPath(const std::string &tok) {
    return validText(tok, 48, PATH_CHARS);
}

bool expectCount(const std::vector<std::string> &tokens, std::size_t count) {
    return tokens.size() == count;
}
