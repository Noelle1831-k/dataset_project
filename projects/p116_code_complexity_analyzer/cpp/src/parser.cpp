#include "app.hpp"

namespace {

bool id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_' || ch == '-';
}

bool name_char(char ch) {
    return id_char(ch) || ch == '.';
}

bool all_digits(const std::string &text) {
    for (std::size_t index = 0; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return !text.empty();
}

} /* namespace */

bool tokenize_line(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return !tokens.empty();
}

bool valid_id(const std::string &token) {
    if (token.size() < 1 || token.size() > 32) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        if (!id_char(token[index])) {
            return false;
        }
    }
    return true;
}

bool valid_name(const std::string &token) {
    if (token.size() < 1 || token.size() > 40) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        if (!name_char(token[index])) {
            return false;
        }
    }
    return true;
}

ParseResult parse_int_arg(const std::string &token, int low, int high) {
    ParseResult result;
    result.status = PARSE_BAD_ARGS;
    result.value = 0;
    if (token.empty()) {
        return result;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    std::string digits = token.substr(index);
    if (!all_digits(digits)) {
        return result;
    }
    if (digits.size() > 9) {
        result.status = PARSE_RANGE;
        return result;
    }
    long value = std::atol(digits.c_str()) * static_cast<long>(sign);
    if (value < low || value > high) {
        result.status = PARSE_RANGE;
        return result;
    }
    result.status = PARSE_OK;
    result.value = static_cast<int>(value);
    return result;
}

std::string parse_status_name(ParseStatus status) {
    if (status == PARSE_BAD_ARGS) {
        return "BAD_ARGS";
    }
    if (status == PARSE_RANGE) {
        return "RANGE";
    }
    return "OK";
}

bool need_args(const std::vector<std::string> &tokens, std::size_t count) {
    return tokens.size() == count;
}
