#include "app.hpp"

namespace parser {

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_space(line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !is_space(line[pos])) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool is_ident(const std::string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_bounded(const std::string &text, int low, int high, int &value) {
    if (text.size() == 0) {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long parsed = 0;
    for (size_t pos = start; pos < text.size(); pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000001) {
            return false;
        }
    }
    parsed = sign * parsed;
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool is_terrain(const std::string &text) {
    return text == "plains" || text == "hills" ||
           text == "forest" || text == "capital";
}

bool parse_positive(const std::string &text, int &value) {
    return parse_bounded(text, 1, 1000000, value);
}

bool parse_amount(const std::string &text, int &value) {
    return parse_bounded(text, 0, 1000000, value);
}

}
