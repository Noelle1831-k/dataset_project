#include "app.hpp"

#include <cctype>

namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool parse_bounded(const std::string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    int parsed = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_id(const std::string &text, std::string &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    value = text;
    return true;
}

bool parse_kind(const std::string &text, char &value) {
    if (text != "E" && text != "O" && text != "P") {
        return false;
    }
    value = text[0];
    return true;
}

bool parse_coord(const std::string &text, int &value) {
    return parse_bounded(text, -MAX_COORD, MAX_COORD, value);
}

bool parse_step(const std::string &text, int &value) {
    return parse_bounded(text, -MAX_STEP, MAX_STEP, value);
}

}
