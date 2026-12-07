#include "app.hpp"

#include <exception>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int_bounded(const std::string &text, long long low,
                       long long high, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.length()) {
        return false;
    }
    for (std::size_t pos = start; pos < text.length(); ++pos) {
        if (text[pos] < '0' || text[pos] > '9') {
            return false;
        }
    }
    long long parsed = 0;
    try {
        parsed = std::stoll(text);
    } catch (const std::exception &) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_id(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, kIdMin, kIdMax, parsed)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_value(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, kValueMin, kValueMax, parsed)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_k(const std::string &text, int &value) {
    long long parsed = 0;
    if (!parse_int_bounded(text, 1, 1000, parsed)) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}
