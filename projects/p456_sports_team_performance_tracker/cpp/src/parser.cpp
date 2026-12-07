#include "app.hpp"

#include <sstream>

bool parse_int(const std::string &text, long long &value) {
    value = 0;
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long total = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > PARSE_LIMIT) {
            return false;
        }
    }
    value = sign * total;
    return true;
}

static bool word_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch == '_' || ch == '-';
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (!word_char(text[i])) {
            return false;
        }
    }
    return true;
}

bool valid_name(const std::string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); i += 1) {
        if (!word_char(text[i])) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_command(const std::string &line, std::string &verb, std::vector<std::string> &args) {
    std::vector<std::string> tokens = tokenize(line);
    args.clear();
    if (tokens.empty()) {
        return false;
    }
    verb = tokens[0];
    for (std::size_t i = 0; i < verb.size(); i += 1) {
        if (verb[i] >= 'a' && verb[i] <= 'z') {
            verb[i] = static_cast<char>(verb[i] - 32);
        }
    }
    for (std::size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    return true;
}
