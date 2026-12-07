#include "app.hpp"

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool isAlphaChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size() && isSpaceChar(line[i])) {
        i += 1;
    }
    while (i < line.size()) {
        std::size_t start = i;
        while (i < line.size() && !isSpaceChar(line[i])) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
        while (i < line.size() && isSpaceChar(line[i])) {
            i += 1;
        }
    }
    return tokens;
}

int parseIntStrict(const std::string &tok) {
    if (tok.empty()) {
        throw CmdError{"ARG"};
    }
    bool negative = tok[0] == '-';
    std::size_t start = negative ? 1 : 0;
    std::size_t len = tok.size() - start;
    if (len == 0 || len > 9) {
        throw CmdError{"ARG"};
    }
    int value = 0;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        if (!isDigitChar(tok[i])) {
            throw CmdError{"ARG"};
        }
        value = value * 10 + (tok[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < -1000000000 || value > 1000000000) {
        throw CmdError{"ARG"};
    }
    return value;
}

int parseBounded(const std::string &tok, int low, int high) {
    int value = parseIntStrict(tok);
    if (value < low || value > high) {
        throw CmdError{"ARG"};
    }
    return value;
}

int parseUint(const std::string &tok) {
    int value = parseIntStrict(tok);
    if (value < 0) {
        throw CmdError{"ARG"};
    }
    return value;
}

std::string parseId(const std::string &tok) {
    if (tok.empty() || tok.size() > 8) {
        throw CmdError{"ARG"};
    }
    if (!isAlphaChar(tok[0])) {
        throw CmdError{"ARG"};
    }
    for (std::size_t i = 1; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (!isAlphaChar(ch) && !isDigitChar(ch) && ch != '_') {
            throw CmdError{"ARG"};
        }
    }
    return tok;
}

void requireArity(const std::vector<std::string> &tokens, std::size_t expected) {
    if (tokens.size() != expected) {
        throw CmdError{"SYNTAX"};
    }
}
