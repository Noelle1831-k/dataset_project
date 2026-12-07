#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        std::size_t begin = index;
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        if (begin < index) {
            tokens.push_back(line.substr(begin, index - begin));
        }
    }
    return tokens;
}

bool is_valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = (ch >= '0' && ch <= '9');
        if (letter || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_valid_title(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(text[i]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, long long low, long long high, long long &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
        if (index >= text.size()) {
            return false;
        }
    }
    long long acc = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
        index += 1;
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < low || acc > high) {
        return false;
    }
    value = acc;
    return true;
}

bool arity(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected + 1;
}
