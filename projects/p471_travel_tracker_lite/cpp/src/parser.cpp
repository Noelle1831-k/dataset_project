#include "app.hpp"

// Tokenizer and strict scalar scanners for the travel line protocol.

static bool is_alnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t begin = pos;
        while (pos < line.size() && !std::isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        tokens.push_back(line.substr(begin, pos - begin));
    }
    return tokens;
}

bool valid_token(const std::string &text, int limit) {
    if (text.size() < 1 || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (!is_alnum(text[i])) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.size() == 0) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    out = sign * value;
    return true;
}

bool parse_bounded(const std::string &text, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

std::vector<std::string> parse_activities(const std::string &text, bool &ok) {
    std::vector<std::string> acts;
    ok = false;
    if (text == "-") {
        ok = true;
        return acts;
    }
    std::vector<std::string> parts;
    size_t begin = 0;
    while (true) {
        size_t comma = text.find(',', begin);
        if (comma == std::string::npos) {
            parts.push_back(text.substr(begin));
            break;
        }
        parts.push_back(text.substr(begin, comma - begin));
        begin = comma + 1;
    }
    if (static_cast<int>(parts.size()) > MAX_ACTS) {
        return acts;
    }
    for (size_t i = 0; i < parts.size(); i += 1) {
        if (!valid_token(parts[i], ACT_MAX)) {
            return acts;
        }
        for (size_t j = 0; j < acts.size(); j += 1) {
            if (acts[j] == parts[i]) {
                return acts;
            }
        }
        acts.push_back(parts[i]);
    }
    ok = true;
    return acts;
}
