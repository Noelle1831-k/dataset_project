#include "app.hpp"

#include <cctype>

namespace {

bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

char upper_char(char ch) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
}

}  // namespace

bool parse_uint(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    if (token[0] == '+') {
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        index += 1;
    }
    value = parsed;
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t begin = index;
        while (index < line.size() && !is_space(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(begin, index - begin));
    }
    return tokens;
}

std::string command_of(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string result = tokens[0];
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = upper_char(result[i]);
    }
    return result;
}

bool parse_uint_args(const std::vector<std::string> &tokens, size_t count,
                     std::vector<long long> &values, size_t offset) {
    if (tokens.size() != count + offset) {
        return false;
    }
    values.clear();
    for (size_t i = offset; i < offset + count; i += 1) {
        long long value = 0;
        if (!parse_uint(tokens[i], value)) {
            values.clear();
            return false;
        }
        values.push_back(value);
    }
    return true;
}
