#include "app.hpp"

#include <cstdlib>

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        bool space = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (space) {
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

bool parse_int(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_id(const std::string &text, int &out) {
    return parse_int(text, 1, 1000000, out);
}

bool parse_name(const std::string &text, std::string &out) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    out = text;
    return true;
}

int trunc_div(int num, int den) {
    if (den <= 0) {
        return 0;
    }
    long long value = static_cast<long long>(num);
    int sign = value < 0 ? -1 : 1;
    long long magnitude = value < 0 ? -value : value;
    return sign * static_cast<int>(magnitude / static_cast<long long>(den));
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    }
    return value;
}

int game_base(const std::string &gtype) {
    if (gtype == "ARENA") {
        return 500;
    } else if (gtype == "RACE") {
        return 450;
    } else if (gtype == "PUZZLE") {
        return 400;
    } else if (gtype == "COOP") {
        return 350;
    }
    return 0;
}

int strategy_bonus(const std::string &strategy) {
    if (strategy == "AGGR") {
        return 40;
    } else if (strategy == "BALA") {
        return 20;
    } else if (strategy == "DEFE") {
        return 10;
    } else if (strategy == "ADPT") {
        return 30;
    }
    return 0;
}

bool is_game_type(const std::string &value) {
    return value == "ARENA" || value == "RACE" || value == "PUZZLE" || value == "COOP";
}

bool is_strategy(const std::string &value) {
    return value == "AGGR" || value == "BALA" || value == "DEFE" || value == "ADPT";
}
