#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool is_valid_id(const std::string &text) {
    int n = static_cast<int>(text.size());
    if (n == 0 || n > ID_MAX_LEN) {
        return false;
    }
    for (int i = 0; i < n; i += 1) {
        char ch = text[i];
        if ((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z')
            || (ch >= 'a' && ch <= 'z')) {
            continue;
        }
        if (ch == '_' || ch == '-' || ch == ':') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_valid_kind(const std::string &text) {
    if (text == "MOTION" || text == "TAMPER" || text == "BREACH") {
        return true;
    }
    if (text == "AUTH" || text == "OFFLINE") {
        return true;
    }
    return false;
}

ParsedInt parse_int(const std::string &text) {
    ParsedInt result;
    result.ok = false;
    result.value = 0;
    if (text.empty()) {
        return result;
    }
    int start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (start >= static_cast<int>(text.size())) {
        return result;
    }
    int value = 0;
    while (start < static_cast<int>(text.size())) {
        char ch = text[start];
        if (ch < '0' || ch > '9') {
            return result;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_ABS_LIMIT) {
            return result;
        }
        start += 1;
    }
    result.ok = true;
    result.value = sign * value;
    return result;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

Bounded parse_bounded(const std::string &text, int low, int high) {
    Bounded bound;
    bound.ok = false;
    bound.value = 0;
    ParsedInt parsed = parse_int(text);
    if (!parsed.ok) {
        bound.code = "ERR BAD_INT";
        return bound;
    }
    if (!in_range(parsed.value, low, high)) {
        bound.code = "ERR RANGE";
        return bound;
    }
    bound.ok = true;
    bound.value = parsed.value;
    return bound;
}
