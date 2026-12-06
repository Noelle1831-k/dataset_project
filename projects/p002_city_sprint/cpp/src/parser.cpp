#include "app.hpp"

namespace city {
namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t stop = index;
        while (stop < line.size() && !std::isspace(static_cast<unsigned char>(line[stop]))) {
            stop += 1;
        }
        tokens.push_back(line.substr(index, stop - index));
        index = stop;
    }
    return tokens;
}

bool parseInteger(const std::string &text, int &value) {
    std::size_t index = 0;
    int sign = 1;
    long long magnitude = 0;
    if (text.empty()) {
        return false;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483648LL) {
            return false;
        }
        index += 1;
    }
    if (sign > 0 && magnitude > INT_MAX) {
        return false;
    }
    value = static_cast<int>(sign * magnitude);
    return true;
}

bool parseBounded(const std::string &text, int low, int high, int &value) {
    int parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseRacerId(const std::string &text, int &value) {
    return parseBounded(text, 1, 1000000, value);
}

bool requireCount(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}

bool validName(const std::string &name) {
    if (name.empty() || name.size() > static_cast<std::size_t>(MAX_NAME)) {
        return false;
    }
    for (std::size_t index = 0; index < name.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(name[index]);
        if (!std::isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

}
}
