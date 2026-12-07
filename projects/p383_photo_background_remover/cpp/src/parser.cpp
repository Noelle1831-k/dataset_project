#include "app.hpp"

#include <cctype>

Err::Err(const std::string &code_text) {
    code = code_text;
    detail = "";
}

Err::Err(const std::string &code_text, const std::string &detail_text) {
    code = code_text;
    detail = detail_text;
}

std::string Err::render() const {
    if (!detail.empty()) {
        return "ERR " + code + " " + detail;
    }
    return "ERR " + code;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

int parse_int(const std::string &tok) {
    size_t i = 0;
    if (i < tok.size() && tok[i] == '-') {
        i += 1;
    }
    if (i >= tok.size()) {
        throw Err("ARGS");
    }
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
    }
    int value = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            throw Err("ARGS");
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    return sign * value;
}

int in_range(int value, int low, int high) {
    if (value < low || value > high) {
        throw Err("RANGE");
    }
    return value;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string need_id(const std::string &text) {
    if (!valid_id(text)) {
        throw Err("SYNTAX");
    }
    return text;
}

void need_argc(const std::vector<std::string> &args, int count) {
    if (args.size() != static_cast<size_t>(count)) {
        throw Err("ARGS");
    }
}
