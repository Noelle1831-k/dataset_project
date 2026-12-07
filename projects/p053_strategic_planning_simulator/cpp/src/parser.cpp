#include "app.hpp"

std::vector<std::string> splitWs(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        bool space = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (space) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool isAlphaNum(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    for (size_t i = pos; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = pos; i < text.size(); i += 1) {
        value = value * 10 + static_cast<long long>(text[i] - '0');
    }
    out = sign * value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool kindOk(const std::string &kind) {
    return kind == "INF" || kind == "ARM" || kind == "AIR" || kind == "SEA";
}
