#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool parse_int(const std::string &token, int &out) {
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
    if (index == token.size()) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < -1000000 || value > 1000000) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_init(const std::vector<std::string> &parts, int &rows, int &cols, int &target) {
    if (parts.size() != 4) {
        return false;
    }
    if (!parse_int(parts[1], rows) || !parse_int(parts[2], cols)) {
        return false;
    }
    return parse_int(parts[3], target);
}

bool parse_set(const std::vector<std::string> &parts, int &r, int &c, int &value) {
    if (parts.size() != 4) {
        return false;
    }
    if (!parse_int(parts[1], r) || !parse_int(parts[2], c)) {
        return false;
    }
    return parse_int(parts[3], value);
}

bool parse_step(const std::vector<std::string> &parts, int &r, int &c) {
    if (parts.size() != 3) {
        return false;
    }
    if (!parse_int(parts[1], r)) {
        return false;
    }
    return parse_int(parts[2], c);
}

bool parse_query(const std::vector<std::string> &parts, int &r1, int &c1, int &r2, int &c2) {
    if (parts.size() != 5) {
        return false;
    }
    if (!parse_int(parts[1], r1) || !parse_int(parts[2], c1)) {
        return false;
    }
    if (!parse_int(parts[3], r2)) {
        return false;
    }
    return parse_int(parts[4], c2);
}

bool parse_top(const std::vector<std::string> &parts, int &limit) {
    if (parts.size() != 2) {
        return false;
    }
    return parse_int(parts[1], limit);
}
