#include "app.hpp"
#include <cctype>

int split_line(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return (int)tokens.size();
}

bool parse_integer(const std::string &token, int low, int high, int &value) {
    if (token.empty()) {
        return false;
    }
    int start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == (int)token.size()) {
        return false;
    }
    long long number = 0;
    for (int i = start; i < (int)token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        number = number * 10 + (token[i] - '0');
        if (number > 1000000000LL) {
            return false;
        }
    }
    if (token[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    value = (int)number;
    return true;
}

bool parse_role(const std::string &token, std::string &role) {
    if (token == "TANK") {
        role = "TANK";
        return true;
    }
    if (token == "DPS") {
        role = "DPS";
        return true;
    }
    if (token == "SUPPORT") {
        role = "SUPPORT";
        return true;
    }
    return false;
}

std::string parse_command(const std::string &token) {
    std::string result = token;
    for (int i = 0; i < (int)result.size(); i += 1) {
        result[i] = (char)std::toupper((unsigned char)result[i]);
    }
    return result;
}

bool is_all(const std::string &token) {
    return token == "ALL";
}
