#include "app.hpp"

#include <cctype>
#include <sstream>

namespace Parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 63) {
        return false;
    }
    for (char raw : text) {
        unsigned char character = static_cast<unsigned char>(raw);
        if (std::isspace(character) || character < 32) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, int &value, int minimum, int maximum) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char character = text[index];
        if (!std::isdigit(static_cast<unsigned char>(character))) {
            return false;
        }
        magnitude = magnitude * 10 + (character - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < minimum || magnitude > maximum) {
        return false;
    }
    value = static_cast<int>(magnitude);
    return true;
}

int parse_status(const std::string &text) {
    if (text == "OPEN") {
        return 0;
    }
    if (text == "TRIAGED") {
        return 1;
    }
    if (text == "MITIGATED") {
        return 2;
    }
    if (text == "CLOSED") {
        return 3;
    }
    return -1;
}

std::string status_name(int code) {
    if (code == 0) {
        return "OPEN";
    }
    if (code == 1) {
        return "TRIAGED";
    }
    if (code == 2) {
        return "MITIGATED";
    }
    if (code == 3) {
        return "CLOSED";
    }
    return "OPEN";
}

bool exact_args(const std::vector<std::string> &tokens, std::size_t count) {
    return tokens.size() == count;
}

int parse_sign(const std::string &text) {
    if (text.empty()) {
        return 0;
    }
    if (text[0] == '-') {
        return -1;
    }
    if (text[0] == '+') {
        return 1;
    }
    return 0;
}

}
