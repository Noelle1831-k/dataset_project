#include "app.hpp"

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    if (text[0] == '-') {
        index = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long acc = 0;
    for (std::size_t pos = index; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483648LL) {
            return false;
        }
    }
    if (index == 1) {
        acc = -acc;
    }
    if (acc < -2147483648LL || acc > 2147483647LL) {
        return false;
    }
    value = acc;
    return true;
}

long long parseBounded(const std::string &text, long long low, long long high, std::string &error) {
    long long value = 0;
    if (!parseInteger(text, value)) {
        error = "ERR PARSE";
        return 0;
    }
    if (value < low || value > high) {
        error = "ERR RANGE";
        return 0;
    }
    error.clear();
    return value;
}

bool parseStars(const std::string &text, int &value, std::string &error) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        error = "ERR PARSE";
        return false;
    }
    if (parsed < 1 || parsed > MAX_STARS) {
        error = "ERR RANGE";
        return false;
    }
    error.clear();
    value = static_cast<int>(parsed);
    return true;
}

bool requireArity(const std::vector<std::string> &tokens, std::size_t count) {
    if (tokens.size() != count) {
        return false;
    }
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].empty()) {
            return false;
        }
    }
    return true;
}
