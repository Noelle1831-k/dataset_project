#include "app.hpp"

namespace parser {
static const char *TERRAINS[] = {"plain", "forest", "hill"};
static const int FACTORS[] = {1, 2, 3};

int parse_int(const std::string &token) {
    if (token.empty()) {
        return INT_MIN;
    }
    int start = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
        if (token[0] == '-') {
            sign = -1;
        }
    }
    if (start >= static_cast<int>(token.size())) {
        return INT_MIN;
    }
    long long value = 0;
    for (int i = start; i < static_cast<int>(token.size()); i += 1) {
        if (!std::isdigit(static_cast<unsigned char>(token[i]))) {
            return INT_MIN;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 1000000000LL) {
            return INT_MIN;
        }
    }
    return static_cast<int>(value * sign);
}

int parse_terrain(const std::string &token) {
    for (int i = 0; i < 3; i += 1) {
        if (token == TERRAINS[i]) {
            return i;
        }
    }
    return -1;
}

std::string terrain_name(int index) {
    if (index >= 0 && index < 3) {
        return TERRAINS[index];
    }
    return "plain";
}

int terrain_factor(int index) {
    if (index >= 0 && index < 3) {
        return FACTORS[index];
    }
    return 1;
}

int parse_owner(const std::string &token) {
    int value = parse_int(token);
    if (value == INT_MIN || value < 0 || value > 2) {
        return -1;
    }
    return value;
}

bool valid_name(const std::string &name) {
    if (name.empty() || name.size() > 20) {
        return false;
    }
    for (char ch : name) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!std::isalnum(code) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
}
