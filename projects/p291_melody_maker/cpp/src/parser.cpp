#include "app.hpp"

#include <cstddef>

static bool is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line)
{
    std::vector<std::string> tokens;
    std::string buf = "";
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (is_space(ch)) {
            if (!buf.empty()) {
                tokens.push_back(buf);
                buf.clear();
            }
            continue;
        }
        buf.push_back(ch);
    }
    if (!buf.empty()) {
        tokens.push_back(buf);
    }
    return tokens;
}

bool parse_int(const std::string &tok, int &out)
{
    if (tok.empty()) {
        return false;
    }
    int sign = 1;
    size_t idx = 0;
    if (tok[0] == '-') {
        sign = -1;
        idx = 1;
    } else if (tok[0] == '+') {
        idx = 1;
    }
    if (idx >= tok.size() || tok.size() - idx > 7) {
        return false;
    }
    long value = 0;
    for (size_t i = idx; i < tok.size(); ++i) {
        if (!is_digit(tok[i])) {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
    }
    if (value > 1000000) {
        return false;
    }
    out = static_cast<int>(sign * value);
    return true;
}

bool valid_id(const std::string &tok)
{
    if (tok.empty() || tok.size() > 15) {
        return false;
    }
    char head = tok[0];
    bool letter = (head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z');
    if (!letter && head != '_') {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || is_digit(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

std::string upper(const std::string &tok)
{
    std::string out = "";
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back(static_cast<char>(ch - 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}
