#include "app.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        bool space = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (space) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool isIdent(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > MAX_IDENT) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        bool ok = lower || upper || digit || ch == '_' || ch == '-' || ch == '.';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &tok, int lo, int hi, int &out) {
    if (tok.empty() || static_cast<int>(tok.size()) > 12) {
        return false;
    }
    int i = 0;
    bool negative = false;
    if (tok[0] == '-') {
        if (tok.size() == 1) {
            return false;
        }
        negative = true;
        i = 1;
    }
    long long value = 0;
    while (i < static_cast<int>(tok.size())) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < static_cast<long long>(lo) || value > static_cast<long long>(hi)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool isClass(const std::string &tok) {
    return tok == "cam" || tok == "sensor" || tok == "gateway" || tok == "hub" ||
           tok == "lock";
}

bool isVerdict(const std::string &tok) {
    return tok == "ALLOW" || tok == "DENY" || tok == "BLOCK";
}

int classBase(const std::string &tok) {
    int base = 0;
    if (tok == "cam") {
        base = 40;
    } else if (tok == "sensor") {
        base = 20;
    } else if (tok == "gateway") {
        base = 60;
    } else if (tok == "hub") {
        base = 30;
    } else if (tok == "lock") {
        base = 50;
    }
    return base;
}

bool argCount(const std::vector<std::string> &tokens, size_t expected) {
    return tokens.size() == expected;
}
