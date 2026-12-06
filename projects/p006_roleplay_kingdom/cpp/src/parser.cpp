#include "app.hpp"

namespace {

const long long MAX_INT = 1000000000LL;
const std::size_t ID_MAX_LEN = 32;

bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

}  // namespace

bool isBlank(const std::string &line) {
    for (std::size_t index = 0; index < line.size(); ++index) {
        if (!isSpace(line[index])) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpace(line[index])) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !isSpace(line[index])) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const std::string &text, long long &value) {
    value = 0;
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long accumulated = 0;
    long long digits = 0;
    while (index < text.size()) {
        if (!isDigit(text[index])) {
            return false;
        }
        accumulated = accumulated * 10 + (text[index] - '0');
        if (accumulated > MAX_INT) {
            return false;
        }
        digits += 1;
        ++index;
    }
    if (digits == 0) {
        return false;
    }
    value = accumulated * sign;
    return true;
}

std::string parseIntCode(const std::string &text, long long lo, long long hi, long long &value) {
    value = 0;
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return "ERR TYPE";
    }
    if (parsed < lo || parsed > hi) {
        return "ERR RANGE";
    }
    value = parsed;
    return "";
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > ID_MAX_LEN) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validKind(const std::string &text) {
    return text == "FARM" || text == "MINE" || text == "LUMBER" || text == "QUARRY";
}
