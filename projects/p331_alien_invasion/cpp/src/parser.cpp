#include "app.hpp"

#include <cerrno>
#include <climits>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t index = start; index < token.size(); ++index) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = nullptr;
    long long value = std::strtoll(token.c_str(), &end, 10);
    if (errno == ERANGE || end != token.c_str() + token.size()) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parsePower(const std::string &token, int &out) {
    return parseInteger(token, 1, 1000, out);
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); ++index) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string commandName(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string command = tokens[0];
    for (std::size_t index = 0; index < command.size(); ++index) {
        if (command[index] >= 'a' && command[index] <= 'z') {
            command[index] = static_cast<char>(command[index] - 32);
        }
    }
    return command;
}
