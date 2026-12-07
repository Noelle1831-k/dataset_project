#include "app.hpp"

#include <sstream>

Tokens tokenize(const std::string &line) {
    Tokens out;
    std::istringstream stream(line);
    std::string word;
    bool first = true;
    while (stream >> word) {
        if (first) {
            for (std::size_t i = 0; i < word.size(); ++i) {
                if (word[i] >= 'a' && word[i] <= 'z') {
                    word[i] = static_cast<char>(word[i] - 'a' + 'A');
                }
            }
            out.cmd = word;
            first = false;
        } else {
            out.args.push_back(word);
        }
    }
    return out;
}

bool valid_id(const std::string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_kind(const std::string &token) {
    return token == "process" || token == "file" || token == "log";
}

bool valid_name(const std::string &token) {
    return token.size() >= 1 && token.size() <= 32;
}

bool parse_int(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = 0;
    long long value = std::strtoll(token.c_str(), &end, 10);
    if (errno != 0 || end == 0 || *end != '\0') {
        return false;
    }
    out = value;
    return true;
}

bool parse_bounded(const std::string &token, int low, int high, int &out) {
    long long value = 0;
    if (!parse_int(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
