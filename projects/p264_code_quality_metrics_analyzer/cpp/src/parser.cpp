#include "app.hpp"

#include <cctype>

std::vector<std::string> split_fields(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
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

bool is_blank(const std::string &line) {
    for (std::size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != '\f' && ch != '\v') {
            return false;
        }
    }
    return true;
}

std::string upper_copy(const std::string &token) {
    std::string result = token;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}

bool parse_int_token(const std::string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size() || token.size() - start > 9) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = start; index < token.size(); index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        value = value * 10 + (token[index] - '0');
    }
    if (token[0] == '-') {
        value = -value;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_bounded(const std::string &token, int low, int high, int &out) {
    int value = 0;
    if (!parse_int_token(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool valid_token(const std::string &token, std::size_t max_len) {
    if (token.empty() || token.size() > max_len) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool is_digit = ch >= '0' && ch <= '9';
        bool is_lower = ch >= 'a' && ch <= 'z';
        bool is_upper = ch >= 'A' && ch <= 'Z';
        bool is_mark = ch == '_' || ch == '-';
        if (!is_digit && !is_lower && !is_upper && !is_mark) {
            return false;
        }
    }
    return true;
}

bool valid_ident(const std::string &token) {
    return valid_token(token, MAX_ID_LEN);
}

std::string normalize_field(const std::string &token) {
    if (token == "loc" || token == "lines") {
        return "loc";
    }
    if (token == "cx" || token == "complexity") {
        return "cx";
    }
    if (token == "dup" || token == "duplication") {
        return "dup";
    }
    if (token == "cov" || token == "coverage") {
        return "cov";
    }
    if (token == "style" || token == "violations") {
        return "style";
    }
    return "";
}

bool field_value(const std::string &field, const std::string &token, int &out) {
    if (field == "loc") {
        return parse_bounded(token, 1, 100000, out);
    }
    if (field == "cx") {
        return parse_bounded(token, 1, 1000, out);
    }
    if (field == "dup") {
        return parse_bounded(token, 0, 10000, out);
    }
    if (field == "cov") {
        return parse_bounded(token, 0, 10000, out);
    }
    if (field == "style") {
        return parse_bounded(token, 0, 1000, out);
    }
    return false;
}

bool numeric_field(const std::string &field) {
    if (field == "loc" || field == "cx" || field == "dup") {
        return true;
    }
    if (field == "cov" || field == "style" || field == "score") {
        return true;
    }
    return false;
}
