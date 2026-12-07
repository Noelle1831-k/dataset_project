#include "app.hpp"

namespace layout {

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

char to_upper(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>(ch - 'a' + 'A');
    }
    return ch;
}

}  // namespace

void tokenize(const std::string &line, std::vector<std::string> &tokens) {
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (is_space(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
}

std::string command_name(const std::vector<std::string> &tokens) {
    std::string name;
    if (tokens.empty()) {
        return name;
    }
    for (std::size_t i = 0; i < tokens[0].size(); i += 1) {
        name.push_back(to_upper(tokens[0][i]));
    }
    return name;
}

int parse_int(const std::string &tok, int lo, int hi, int &value) {
    if (tok.empty()) {
        return SYNTAX_STATUS;
    }
    std::size_t start = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    }
    std::size_t digits = tok.size() - start;
    if (digits == 0 || static_cast<int>(digits) > MAX_TOKEN_LEN) {
        return SYNTAX_STATUS;
    }
    int magnitude = 0;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        if (!is_digit(tok[i])) {
            return SYNTAX_STATUS;
        }
        magnitude = magnitude * 10 + static_cast<int>(tok[i] - '0');
    }
    value = negative ? -magnitude : magnitude;
    if (value < lo || value > hi) {
        return RANGE_STATUS;
    }
    return OK_STATUS;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > ID_MAX_LEN) {
        return false;
    }
    if (!is_alpha(tok[0]) && !is_digit(tok[0])) {
        return false;
    }
    for (std::size_t i = 1; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (is_alpha(ch) || is_digit(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-' || ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

std::string int_error(int status) {
    if (status == RANGE_STATUS) {
        return "ERR RANGE";
    }
    return "ERR ARG";
}

}  // namespace layout
