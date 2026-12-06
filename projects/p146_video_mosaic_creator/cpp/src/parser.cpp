#include "app.hpp"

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
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        unsigned char letter = static_cast<unsigned char>(ch);
        if (!std::isalnum(letter) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int parse_integer(const std::string &text, int low, int high) {
    if (text.empty()) {
        throw CommandError("ARGS");
    }
    std::size_t offset = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        offset = 1;
    }
    if (offset >= text.size()) {
        throw CommandError("ARGS");
    }
    long long value = 0;
    while (offset < text.size()) {
        char ch = text[offset];
        if (ch < '0' || ch > '9') {
            throw CommandError("ARGS");
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 1000000000000000LL) {
            throw CommandError("ARGS");
        }
        offset += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw CommandError("RANGE");
    }
    return static_cast<int>(value);
}

void expect_argc(const std::vector<std::string> &tokens, int count) {
    if (static_cast<int>(tokens.size()) - 1 != count) {
        throw CommandError("SYNTAX");
    }
}

std::string expect_id(const std::string &text) {
    if (!valid_id(text)) {
        throw CommandError("ARGS");
    }
    return text;
}
