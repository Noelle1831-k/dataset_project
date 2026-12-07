#include "app.hpp"

#include <sstream>
#include <cstdlib>

std::vector<std::string> splitTokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInt10(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    out = value * sign;
    return true;
}

bool parseRanged(const std::string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parseInt10(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

std::string parseTeam(const std::string &text, bool &ok) {
    std::string tag;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            tag.push_back(static_cast<char>(ch - 32));
        } else {
            tag.push_back(ch);
        }
    }
    if (tag != "A" && tag != "B") {
        ok = false;
        return "";
    }
    ok = true;
    return tag;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}
