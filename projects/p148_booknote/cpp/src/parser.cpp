#include "app.hpp"

#include <cctype>

namespace bn {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    std::size_t i = 0;
    while (i < line.size()) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
        i += 1;
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::string upper(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        char ch = result[i];
        if (ch >= 'a' && ch <= 'z') {
            result[i] = static_cast<char>(ch - 32);
        }
    }
    return result;
}

bool validId(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > static_cast<std::size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool validToken(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > static_cast<std::size_t>(MAX_TOKEN_LEN)) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        int code = static_cast<unsigned char>(tok[i]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parseUint(const std::string &tok, int lo, int hi, int &out) {
    if (tok.size() < 1 || tok.size() > 9) {
        return false;
    }
    int value = 0;
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > hi) {
            return false;
        }
    }
    if (value < lo) {
        return false;
    }
    out = value;
    return true;
}

int kindWeight(const std::string &kind) {
    if (kind == "text") {
        return 1;
    }
    if (kind == "highlight") {
        return 3;
    }
    if (kind == "audio") {
        return 5;
    }
    if (kind == "image") {
        return 2;
    }
    return -1;
}

int noteScore(int chapter, const std::string &kind, int words) {
    int weight = kindWeight(kind);
    if (weight < 0) {
        return -1;
    }
    return words * weight + chapter * 10;
}

}  // namespace bn
