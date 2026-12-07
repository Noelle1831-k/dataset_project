#include "app.hpp"

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

bool is_alpha_num(char ch) {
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

}  // namespace

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !is_space(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool is_ident(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        if (!is_alpha_num(text[index])) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '-' || text[0] == '+') {
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 10) {
        return false;
    }
    for (std::size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        value = value * 10 + (text[index] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return false;
    }
    out = value;
    return true;
}
