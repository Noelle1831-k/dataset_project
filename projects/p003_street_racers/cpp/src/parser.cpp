#include "../src/app.hpp"
#include <string>
#include <vector>

static bool is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return true;
    }
    return ch == '\n' || ch == '\f' || ch == '\v';
}

static bool is_alpha(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= 'a' && ch <= 'z';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && is_space(line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && !is_space(line[i])) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool parse_int(const std::string &text, int lo, int hi, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+') {
        start = 1;
    } else if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 9) {
        return false;
    }
    int value = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (!is_digit(ch)) {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool parse_name(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (!is_alpha(ch) && !is_digit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_flag(const std::string &text, int &out) {
    if (text == "0") {
        out = 0;
        return true;
    }
    if (text == "1") {
        out = 1;
        return true;
    }
    return false;
}

bool parse_status(const std::string &text, std::string &out) {
    std::string upper;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
        upper.push_back(ch);
    }
    if (upper == "RACING" || upper == "FINISHED" || upper == "BUSTED" ||
        upper == "ANY") {
        out = upper;
        return true;
    }
    return false;
}

Result ok(const std::vector<std::string> &lines) {
    Result result;
    result.lines = lines;
    return result;
}

Result fail(const std::string &code) {
    Result result;
    result.err = code;
    return result;
}
