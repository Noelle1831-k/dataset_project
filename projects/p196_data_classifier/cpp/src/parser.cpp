#include "app.hpp"

#include <sstream>

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos == text.size()) {
        return false;
    }
    long long number = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + static_cast<long long>(ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    value = number * sign;
    return true;
}

bool parseFeature(const std::string &text, int &value) {
    long long number = 0;
    if (!parseInteger(text, number)) {
        return false;
    }
    if (number < -10000LL || number > 10000LL) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

std::vector<std::string> splitWords(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
