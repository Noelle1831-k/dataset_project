#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            ++i;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            ++i;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parseInteger(const std::string &text, long long &out, long long low,
                  long long high) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[pos] == '-') {
        sign = -1;
        ++pos;
    } else if (text[pos] == '+') {
        ++pos;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
        ++pos;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool isIdentifier(const std::string &text) {
    if (text.empty() || text.size() > kMaxIdLength) {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(text[0]))) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        if (std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool isMetric(const std::string &text) {
    if (text.empty() || text.size() > kMaxMetricLength) {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(text[0]))) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string normalizeMetric(const std::string &text) {
    std::string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

std::string commandName(const std::string &text) {
    std::string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool arityOk(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}
