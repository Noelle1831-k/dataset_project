#include "app.hpp"

bool ParseResult::ok() const {
    return code.empty();
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        std::size_t start = pos;
        while (pos < line.size() && !std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (start < pos) {
            tokens.push_back(line.substr(start, pos - start));
        }
    }
    return tokens;
}

bool valid_token(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    if (text[pos] == '+' || text[pos] == '-') {
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    for (std::size_t i = pos; i < text.size(); i += 1) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    try {
        std::size_t used = 0;
        long long parsed = std::stoll(text, &used);
        if (used != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

ParseResult parse_bounded(const std::string &text, long long low, long long high) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return {0, "ARG"};
    }
    if (value < low || value > high) {
        return {0, "RANGE"};
    }
    return {value, ""};
}

std::string format_error(const std::string &code) {
    return "ERR " + code;
}
