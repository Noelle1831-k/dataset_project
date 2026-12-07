#include "app.hpp"

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size()) {
            char current = line[index];
            if (current == ' ' || current == '\t' || current == '\n' ||
                current == '\r' || current == '\v' || current == '\f') {
                index += 1;
            } else {
                break;
            }
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size()) {
            char current = line[index];
            if (current == ' ' || current == '\t' || current == '\n' ||
                current == '\r' || current == '\v' || current == '\f') {
                break;
            }
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
        if (index >= token.size()) {
            return false;
        }
    }
    long long number = 0;
    for (; index < token.size(); index += 1) {
        char current = token[index];
        if (current < '0' || current > '9') {
            return false;
        }
        number = number * 10 + (current - '0');
        if (number > 2147483647LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < -2147483647LL - 1LL || number > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool validId(const std::string &token) {
    if (token.size() < 1 || token.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        char current = token[index];
        bool alpha = (current >= 'A' && current <= 'Z') ||
                     (current >= 'a' && current <= 'z');
        bool digit = current >= '0' && current <= '9';
        if (!alpha && !digit && current != '_' && current != '-') {
            return false;
        }
    }
    return true;
}

bool validText(const std::string &token, int limit) {
    if (static_cast<int>(token.size()) < 1 || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        int code = static_cast<int>(token[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

std::string lowerAscii(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        if (result[index] >= 'A' && result[index] <= 'Z') {
            result[index] = static_cast<char>(result[index] - 'A' + 'a');
        }
    }
    return result;
}

bool containsText(const std::string &haystack, const std::string &needle) {
    return lowerAscii(haystack).find(needle) != std::string::npos;
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}
