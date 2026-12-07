#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        bool blank = ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
                     ch == '\v' || ch == '\f';
        if (blank) {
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

std::string tokenUpper(const std::string &tok) {
    std::string result;
    for (std::size_t i = 0; i < tok.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(tok[i]);
        if (ch >= 'a' && ch <= 'z') {
            result.push_back(static_cast<char>(ch - 32));
        } else {
            result.push_back(static_cast<char>(ch));
        }
    }
    return result;
}

bool parseInteger(const std::string &tok, long long &value) {
    if (tok.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        pos = 1;
        if (pos == tok.size()) {
            return false;
        }
    }
    long long acc = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    value = acc * sign;
    return true;
}

bool parseRange(const std::string &tok, int low, int high, int &value) {
    long long parsed = 0;
    if (!parseInteger(tok, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool validId(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > 8) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validType(const std::string &tok) {
    return findType(tokenUpper(tok)) != nullptr;
}

bool isCommand(const std::string &tok) {
    std::string upper = tokenUpper(tok);
    const char *names[12] = {
        "INIT", "SPAWN", "ENGAGE", "COVER", "STEP", "DESPAWN",
        "UNDO", "LIST", "QUERY", "RANK", "STATS", "QUIT",
    };
    for (int i = 0; i < 12; ++i) {
        if (upper == names[i]) {
            return true;
        }
    }
    return false;
}
