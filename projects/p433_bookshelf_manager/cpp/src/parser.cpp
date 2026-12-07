#include "app.hpp"

#include <sstream>

std::vector<std::string> split_words(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int parse_uint(const std::string &text, int low, int high, bool &ok) {
    ok = false;
    if (text.empty()) {
        return 0;
    }
    int value = 0;
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return 0;
        }
    }
    if (value < low) {
        return 0;
    }
    ok = true;
    return value;
}

bool valid_name(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::string join_from(const std::vector<std::string> &tokens, int start) {
    std::string joined;
    for (std::size_t index = static_cast<std::size_t>(start); index < tokens.size();
         index += 1) {
        if (!joined.empty()) {
            joined += " ";
        }
        joined += tokens[index];
    }
    return joined;
}
