#include "app.hpp"

void fail(const std::string &code) {
    throw AppError(code);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    std::size_t n = line.size();
    while (i < n) {
        while (i < n && std::isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        std::size_t start = i;
        while (i < n && std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

int parse_int(const std::string &token, int lo, int hi) {
    if (token.empty()) {
        fail("ARG");
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) {
        fail("ARG");
    }
    long long value = 0;
    for (std::size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            fail("ARG");
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 1000000000000LL) {
            fail("RANGE");
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < static_cast<long long>(lo) || value > static_cast<long long>(hi)) {
        fail("RANGE");
    }
    return static_cast<int>(value);
}

bool valid_word(const std::string &token, std::size_t max_len) {
    std::size_t n = token.size();
    if (n < WORD_MIN || n > max_len) {
        return false;
    }
    for (std::size_t i = 0; i < n; i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string parse_name(const std::string &token) {
    if (!valid_word(token, WORD_MAX)) {
        fail("ARG");
    }
    return token;
}

std::string parse_region(const std::string &token) {
    if (!valid_word(token, REGION_MAX)) {
        fail("ARG");
    }
    return token;
}

int parse_id(const std::string &token) {
    return parse_int(token, ID_MIN, ID_MAX);
}

int parse_amount(const std::string &token) {
    return parse_int(token, AMOUNT_MIN, AMOUNT_MAX);
}

int parse_units(const std::string &token) {
    return parse_int(token, UNITS_MIN, UNITS_MAX);
}

int parse_limit(const std::string &token) {
    return parse_int(token, LIMIT_MIN, LIMIT_MAX);
}

void expect_argc(const std::vector<std::string> &tokens, std::size_t expected) {
    if (tokens.size() != expected) {
        fail("SYNTAX");
    }
}

std::size_t expect_range(const std::vector<std::string> &tokens, std::size_t low, std::size_t high) {
    std::size_t n = tokens.size();
    if (n < low || n > high) {
        fail("SYNTAX");
    }
    return n;
}
