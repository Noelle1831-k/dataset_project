#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (start < i) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool isIntToken(const std::string &token) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); i += 1) {
        if (!std::isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    return true;
}

int parseRanged(const std::string &token, int lo, int hi) {
    if (!isIntToken(token)) {
        throw DashError("ERR SYNTAX");
    }
    long long value = std::atoll(token.c_str());
    if (value < static_cast<long long>(lo) || value > static_cast<long long>(hi)) {
        throw DashError("ERR RANGE");
    }
    return static_cast<int>(value);
}

void needArgs(const std::vector<std::string> &args, std::size_t count) {
    if (args.size() < count || args.size() > count) {
        throw DashError("ERR ARG");
    }
}
