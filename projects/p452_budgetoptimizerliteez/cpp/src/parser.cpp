#include "app.hpp"

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    size_t cursor = 0;
    while (cursor < line.size()) {
        while (cursor < line.size() && std::isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        if (cursor >= line.size()) {
            break;
        }
        size_t start = cursor;
        while (cursor < line.size() && !std::isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        tokens.push_back(line.substr(start, cursor - start));
    }
    return tokens;
}

long long parseInteger(const std::string &text) {
    if (text.empty() || text.size() > 18) {
        return -1;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        value = value * 10 + static_cast<long long>(text[i] - '0');
    }
    if (value > MAX_PARSE) {
        return -1;
    }
    return value;
}

char parseKind(const std::string &text) {
    if (text == "I") {
        return 'I';
    }
    if (text == "E") {
        return 'E';
    }
    return '\0';
}

bool validCat(const std::string &text) {
    if (text.size() < 1 || text.size() > 15) {
        return false;
    }
    if (text == "ALL") {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validId(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}

bool validAmount(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}

bool validDay(long long value) {
    return value >= 1 && value <= 366;
}

bool validLimit(long long value) {
    return value >= 1 && value <= MAX_MONEY;
}
