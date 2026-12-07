#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (std::isspace(static_cast<unsigned char>(ch)) != 0) {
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

int parseInteger(const std::string &token) {
    if (token.empty()) {
        throw AppError{"ARG"};
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        throw AppError{"ARG"};
    }
    long long value = 0;
    for (std::size_t i = start; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            throw AppError{"ARG"};
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 2147483647LL) {
            throw AppError{"ARG"};
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    return static_cast<int>(value);
}

int parseZone(const std::string &token) {
    int zone = parseInteger(token);
    if (zone < 0 || zone > 23) {
        throw AppError{"ZONE"};
    }
    return zone;
}

std::string upperToken(const std::string &token) {
    std::string upper;
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
        upper.push_back(ch);
    }
    return upper;
}

std::string parseAction(const std::string &token) {
    std::string action = upperToken(token);
    if (action == "ATTACK" || action == "EVADE" ||
        action == "SCAVENGE" || action == "REST") {
        return action;
    }
    throw AppError{"ACT"};
}

std::string parseId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        throw AppError{"ARG"};
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw AppError{"ARG"};
        }
    }
    return token;
}

void requireTokens(const std::vector<std::string> &tokens, std::size_t count) {
    if (tokens.size() != count) {
        throw AppError{"ARG"};
    }
}

std::string parseCommand(const std::vector<std::string> &tokens) {
    return upperToken(tokens[0]);
}
