#include "app.hpp"

static bool is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

std::vector<std::string> tokenize(const std::string &line)
{
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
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
    return tokens;
}

bool parse_integer(const std::string &token, long long &value)
{
    if (token.empty()) {
        return false;
    }
    long long sign = 1;
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 10) {
        return false;
    }
    long long total = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        total = total * 10 + (token[i] - '0');
    }
    value = sign * total;
    if (value > MAX_INT_ARG || value < -MAX_INT_ARG) {
        return false;
    }
    return true;
}

bool parse_non_negative(const std::string &token, long long &value)
{
    long long parsed = 0;
    if (!parse_integer(token, parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    value = parsed;
    return true;
}

static bool ascii_alnum(char ch)
{
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return false;
}

bool valid_id(const std::string &token)
{
    if (token.empty() || token.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool known_type(const std::string &token, std::string &code)
{
    if (token == "INF" || token == "ARC" || token == "CAV") {
        code = token;
        return true;
    }
    return false;
}

std::string err_line(const std::string &code)
{
    return "ERR " + code;
}
