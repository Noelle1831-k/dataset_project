#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string token;
    for (std::size_t i = 0; i <= line.size(); ++i) {
        bool edge = i == line.size();
        char ch = edge ? ' ' : line[i];
        if (edge || ch == ' ' || ch == '\t' || ch == '\r') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    return tokens;
}

bool isWord(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

int equipIndex(const std::string &name) {
    for (std::size_t i = 0; i < EQUIPS.size(); ++i) {
        if (EQUIPS[i] == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool parseEquipList(const std::string &text, int &mask) {
    if (text == "-") {
        mask = 0;
        return true;
    }
    int built = 0;
    std::string token;
    bool any = false;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        bool edge = i == text.size() || text[i] == ',';
        if (!edge) {
            token.push_back(text[i]);
            continue;
        }
        if (token.empty()) {
            return false;
        }
        int slot = equipIndex(token);
        if (slot < 0) {
            return false;
        }
        built |= 1 << slot;
        any = true;
        token.clear();
    }
    if (!any) {
        return false;
    }
    mask = built;
    return true;
}

int muscleRank(const std::string &name) {
    for (std::size_t i = 0; i < MUSCLES.size(); ++i) {
        if (MUSCLES[i] == name) {
            return static_cast<int>(i);
        }
    }
    return static_cast<int>(MUSCLES.size());
}
