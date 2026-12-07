// Line tokenizing and strict integer/name validation for Sniper Squad.

#include "app.hpp"

StrVec splitTokens(const std::string &line) {
    StrVec parts;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
        if (parts.size() > 16) {
            return StrVec();
        }
    }
    return parts;
}

bool parseIntStrict(const std::string &text, int &value) {
    if (text.size() == 0 || text.size() > 9) {
        return false;
    }
    std::string body = text;
    int sign = 1;
    if (body[0] == '-') {
        sign = -1;
        body = body.substr(1);
    }
    if (body.size() == 0 || body.size() > 8) {
        return false;
    }
    for (std::size_t i = 0; i < body.size(); i += 1) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    if (body[0] == '0' && body.size() > 1) {
        return false;
    }
    int parsed = 0;
    for (std::size_t i = 0; i < body.size(); i += 1) {
        parsed = parsed * 10 + (body[i] - '0');
    }
    value = sign * parsed;
    return true;
}

bool inRange(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool parseName(const std::string &text) {
    if (text.size() == 0 || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}
