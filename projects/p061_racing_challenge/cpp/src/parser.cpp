#include "app.hpp"

#include <cctype>

// Tokenizer plus strict identifier, integer and catalog validators.

namespace parser {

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
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool parseInt(const std::string &text, int low, int high, int &out) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    int value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        pos += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parseId(const std::string &text, std::size_t limit, std::string &out) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) {
            return false;
        }
    }
    out = text;
    return true;
}

bool parseTrack(const std::string &text, std::string &out) {
    const char *names[] = {"city", "desert", "alpine", "coast"};
    for (int i = 0; i < 4; i += 1) {
        if (text == names[i]) {
            out = text;
            return true;
        }
    }
    return false;
}

bool parseVehicle(const std::string &text, std::string &out) {
    const char *names[] = {"bolt", "comet", "titan", "viper"};
    for (int i = 0; i < 4; i += 1) {
        if (text == names[i]) {
            out = text;
            return true;
        }
    }
    return false;
}

}
