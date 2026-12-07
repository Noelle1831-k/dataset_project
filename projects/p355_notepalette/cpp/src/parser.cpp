#include "app.hpp"

#include <cctype>

static const char *kHexDigits = "0123456789ABCDEF";

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> toks;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char c = line[i];
        unsigned char uc = static_cast<unsigned char>(c);
        if (std::isspace(uc)) {
            if (!current.empty()) {
                toks.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(c);
        }
    }
    if (!current.empty()) {
        toks.push_back(current);
    }
    return toks;
}

bool parse_uint(const std::string &tok, int lo, int hi, int &value) {
    if (tok.empty()) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long acc = 0;
    for (size_t i = 0; i < tok.size(); i += 1) {
        acc = acc * 10 + (tok[i] - '0');
        if (acc > 2000000000LL) {
            return false;
        }
    }
    if (acc < lo || acc > hi) {
        return false;
    }
    value = static_cast<int>(acc);
    return true;
}

bool parse_hex(const std::string &tok, int &r, int &g, int &b) {
    if (tok.size() != 7 || tok[0] != '#') {
        return false;
    }
    int value = 0;
    for (int i = 1; i <= 6; i += 1) {
        char c = tok[i];
        if (c >= 'a' && c <= 'f') {
            c = static_cast<char>(c - 'a' + 'A');
        }
        if (c == '\0') {
            return false;
        }
        const char *hit = std::strchr(kHexDigits, c);
        if (hit == nullptr) {
            return false;
        }
        value = value * 16 + static_cast<int>(hit - kHexDigits);
    }
    r = (value >> 16) & 255;
    g = (value >> 8) & 255;
    b = value & 255;
    return true;
}

bool valid_name(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > 20) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char c = tok[i];
        bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool digit = c >= '0' && c <= '9';
        if (letter || digit || c == '_' || c == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_note(const std::string &tok, std::string &out) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    if (tok == "-") {
        out.clear();
        return true;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        unsigned char uc = static_cast<unsigned char>(tok[i]);
        if (std::isspace(uc)) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_category(const std::string &tok, std::string &out) {
    if (tok == "warm" || tok == "cool" || tok == "pastel" || tok == "neutral") {
        out = tok;
        return true;
    }
    return false;
}

bool arity(int count, int low, int high) {
    int args = count - 1;
    return args >= low && args <= high;
}
