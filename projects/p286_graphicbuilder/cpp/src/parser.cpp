#include "app.hpp"

bool parse_integer(const std::string &text, ll &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (std::size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    try {
        out = std::stoll(text);
    } catch (...) {
        return false;
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string uppercase(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        if (result[index] >= 'a' && result[index] <= 'z') {
            result[index] = static_cast<char>(result[index] - 32);
        }
    }
    return result;
}

bool integer_args(const std::vector<std::string> &args, std::vector<ll> &out) {
    out.clear();
    for (const std::string &token : args) {
        ll value = 0;
        if (!parse_integer(token, value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool require_count(const std::vector<std::string> &args, std::size_t expected) {
    return args.size() == expected;
}

bool within(ll value, ll low, ll high) {
    return value >= low && value <= high;
}
