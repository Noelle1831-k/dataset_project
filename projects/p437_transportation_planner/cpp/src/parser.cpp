#include "app.hpp"

bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

std::vector<std::string> split_line(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (is_space_char(ch)) {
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

bool is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return false;
}

bool is_code(const std::string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); ++index) {
        if (!is_ascii_alnum(token[index])) {
            return false;
        }
    }
    return true;
}

bool is_ident(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); ++index) {
        char ch = token[index];
        if (!is_ascii_alnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string upper_copy(const std::string &token) {
    std::string result;
    result.reserve(token.size());
    for (std::size_t index = 0; index < token.size(); ++index) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            result.push_back(static_cast<char>(ch - 'a' + 'A'));
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

bool parse_int(const std::string &token, long long &value) {
    value = 0;
    if (token.empty() || token.size() > 12) {
        return false;
    }
    int sign = 1;
    std::size_t start = 0;
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long total = 0;
    for (std::size_t index = start; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    value = sign * total;
    return true;
}

int parse_bounded(const std::string &token, long long low, long long high,
                  long long &value) {
    long long parsed = 0;
    if (!parse_int(token, parsed)) {
        value = 0;
        return 1;
    }
    if (parsed < low || parsed > high) {
        value = 0;
        return 2;
    }
    value = parsed;
    return 0;
}

std::string parse_mode(const std::string &token) {
    std::string upper = upper_copy(token);
    if (upper == "BUS" || upper == "TRAIN" || upper == "CAR" || upper == "WALK") {
        return upper;
    }
    return "";
}
