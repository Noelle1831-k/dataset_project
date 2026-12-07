#include "app.hpp"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

std::vector<std::string> split_ws(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !is_space_char(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int_arg(const std::string &token, int *out) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > 2147483648LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < -2147483648LL || value > 2147483647LL) {
        return false;
    }
    *out = static_cast<int>(value);
    return true;
}

bool valid_token(const std::string &token, std::size_t limit) {
    if (token.empty() || token.size() > limit) {
        return false;
    }
    for (char ch : token) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

std::string canonical_role(const std::string &token) {
    std::string lowered;
    for (char ch : token) {
        if (ch >= 'A' && ch <= 'Z') {
            lowered.push_back(static_cast<char>(ch - 'A' + 'a'));
        } else {
            lowered.push_back(ch);
        }
    }
    if (lowered == "tank" || lowered == "healer" || lowered == "dps") {
        return lowered;
    }
    if (lowered == "support" || lowered == "control") {
        return lowered;
    }
    return "";
}

int role_bonus(const std::string &role) {
    if (role == "tank") {
        return 5;
    }
    if (role == "healer") {
        return 7;
    }
    if (role == "dps") {
        return 3;
    }
    if (role == "support") {
        return 4;
    }
    if (role == "control") {
        return 6;
    }
    return 0;
}
