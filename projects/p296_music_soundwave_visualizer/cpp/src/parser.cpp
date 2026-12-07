#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size() || token.size() - start > static_cast<size_t>(MAX_DIGITS)) {
        return false;
    }
    for (size_t index = start; index < token.size(); index += 1) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    long long parsed = std::atoll(token.c_str());
    if (parsed < -2147483647LL || parsed > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const std::string &token) {
    if (token.size() < 1 || token.size() > 15) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool valid_title(const std::string &token) {
    return token.size() >= 1 && token.size() <= 31;
}

bool valid_style(const std::string &token) {
    return token == "neon" || token == "mono" || token == "magma" || token == "ice";
}

int trunc_div(int num, int den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

long long isqrt_ll(long long value) {
    if (value <= 0) {
        return 0;
    }
    long long low = 0;
    long long high = 1;
    while (high * high <= value) {
        high *= 2;
    }
    while (low + 1 < high) {
        long long mid = (low + high) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}
