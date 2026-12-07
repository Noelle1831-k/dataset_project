#include "app.hpp"

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && !std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return !tokens.empty();
}

bool parse_int(const std::string &text, int &value) {
    std::size_t pos = 0;
    int sign = 1;
    if (pos < text.size() && text[pos] == '+') {
        pos += 1;
    } else if (pos < text.size() && text[pos] == '-') {
        sign = -1;
        pos += 1;
    }
    if (pos >= text.size() || text.size() - pos > 9) {
        return false;
    }
    long long total = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        pos += 1;
    }
    value = static_cast<int>(sign * total);
    return true;
}

bool valid_empire_name(const std::string &text) {
    if (text.empty() || text.size() > 15) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string terrain_name(int code) {
    static const char *names[5] = {"PLAIN", "FOREST", "HILL", "MOUNTAIN", "WATER"};
    if (code < 0 || code >= 5) {
        return names[0];
    }
    return names[code];
}

int defense_bonus(int code) {
    static const int values[5] = {0, 1, 2, 4, 0};
    if (code < 0 || code >= 5) {
        return 0;
    }
    return values[code];
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
