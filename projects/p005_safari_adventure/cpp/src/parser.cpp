#include "app.hpp"

bool parse_int(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long total = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000) {
            total = 1000000001;
        }
        index += 1;
    }
    value = static_cast<int>(total * sign);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_terrain(const std::string &token) {
    if (token == "savanna" || token == "delta" || token == "highland") {
        return true;
    }
    return false;
}

bool valid_word(const std::string &token, int max_len, bool dash) {
    if (token.empty() || static_cast<int>(token.size()) > max_len) {
        return false;
    }
    for (char ch : token) {
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!(alnum || ch == '_' || (dash && ch == '-'))) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}
