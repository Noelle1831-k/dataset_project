#include "app.hpp"

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

Tokens splitLine(const std::string &line) {
    Tokens items;
    int n = static_cast<int>(line.size());
    int i = 0;
    while (i < n) {
        while (i < n && isSpaceChar(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        int start = i;
        while (i < n && !isSpaceChar(line[i])) {
            i += 1;
        }
        items.push_back(line.substr(start, i - start));
    }
    return items;
}

bool parseIntToken(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    int start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= static_cast<int>(token.size())) {
        return false;
    }
    long long acc = 0;
    for (int i = start; i < static_cast<int>(token.size()); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(negative ? -acc : acc);
    return true;
}

bool parsePair(const Tokens &tokens, int &a, int &b) {
    if (tokens.size() != 2) {
        return false;
    }
    if (!parseIntToken(tokens[0], a)) {
        return false;
    }
    if (!parseIntToken(tokens[1], b)) {
        return false;
    }
    return true;
}

bool parseDir(const std::string &token, int &dr, int &dc) {
    if (token == "U") {
        dr = -1;
        dc = 0;
        return true;
    }
    if (token == "D") {
        dr = 1;
        dc = 0;
        return true;
    }
    if (token == "L") {
        dr = 0;
        dc = -1;
        return true;
    }
    if (token == "R") {
        dr = 0;
        dc = 1;
        return true;
    }
    return false;
}

int parseCellType(const std::string &token) {
    if (token == "open") {
        return OPEN;
    }
    if (token == "wall") {
        return WALL;
    }
    if (token == "star") {
        return STAR;
    }
    if (token == "exit") {
        return EXIT;
    }
    return -1;
}
