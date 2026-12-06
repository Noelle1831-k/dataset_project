#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    const std::size_t n = line.size();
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

bool is_blank(const std::string &line) {
    for (std::size_t i = 0; i < line.size(); i += 1) {
        if (std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &token, long long lo, long long hi, long long &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    if (token.size() - start > 18) {
        return false;
    }
    long long parsed = std::strtoll(token.c_str(), NULL, 10);
    if (parsed < lo || parsed > hi) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_ident(const std::string &token, std::string &value) {
    if (token.empty() || token.size() > 64) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (static_cast<unsigned char>(ch) < 33) {
            return false;
        }
        if (ch == '|') {
            return false;
        }
    }
    value = token;
    return true;
}

bool bounded_pair(const std::string &lo_token, const std::string &hi_token,
                  long long lo, long long hi, long long &first, long long &second) {
    long long low_value = 0;
    long long high_value = 0;
    if (!parse_int(lo_token, lo, hi, low_value)) {
        return false;
    }
    if (!parse_int(hi_token, lo, hi, high_value)) {
        return false;
    }
    if (low_value > high_value) {
        return false;
    }
    first = low_value;
    second = high_value;
    return true;
}
