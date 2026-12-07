#include "app.hpp"

#include <cctype>

static const char *NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./:-";
static const long long MAX_INT = 1000000000LL;

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

bool isIntToken(const std::string &token) {
    if (token.empty() || token.size() > 10) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    return true;
}

long long toInt(const std::string &token) {
    long long value = 0;
    for (size_t i = 0; i < token.size(); ++i) {
        value = value * 10 + (token[i] - '0');
        if (value > MAX_INT) {
            return -1;
        }
    }
    return value;
}

bool validName(const std::string &token) {
    if (token.empty() || token.size() > 64) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (std::strchr(NAME_CHARS, token[i]) == NULL) {
            return false;
        }
    }
    return true;
}

bool expectArgs(const std::vector<std::string> &args, size_t low, size_t high) {
    return args.size() >= low && args.size() <= high;
}

Parsed parseCommand(const std::string &line) {
    Parsed parsed;
    std::vector<std::string> tokens = splitTokens(line);
    if (tokens.empty()) {
        return parsed;
    }
    parsed.command = tokens[0];
    for (size_t i = 0; i < parsed.command.size(); ++i) {
        parsed.command[i] = (char)std::toupper(parsed.command[i]);
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        parsed.args.push_back(tokens[i]);
    }
    return parsed;
}
