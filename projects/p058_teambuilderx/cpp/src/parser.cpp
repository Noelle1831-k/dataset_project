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

bool parse_integer(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    unsigned long long limit = negative
        ? 9223372036854775808ULL
        : 9223372036854775807ULL;
    unsigned long long acc = 0;
    for (std::size_t index = start; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        unsigned long long digit = static_cast<unsigned long long>(ch - '0');
        if (acc > (limit - digit) / 10ULL) {
            return false;
        }
        acc = acc * 10ULL + digit;
    }
    if (negative && acc > 0) {
        value = -static_cast<long long>(acc - 1ULL) - 1;
    } else {
        value = static_cast<long long>(acc);
    }
    return true;
}

bool valid_token(const std::string &value, std::size_t limit) {
    return value.size() >= 1 && value.size() <= limit;
}

bool valid_id(const std::string &value) {
    return valid_token(value, MAX_ID_LEN);
}

bool valid_name(const std::string &value) {
    return valid_token(value, MAX_NAME_LEN);
}

bool valid_sport(const std::string &value) {
    return valid_token(value, MAX_SPORT_LEN);
}

bool valid_position(const std::string &value) {
    return value == "GK" || value == "DEF" ||
           value == "MID" || value == "FWD";
}

int position_bonus(const std::string &value) {
    if (value == "GK") {
        return 3;
    }
    if (value == "DEF") {
        return 5;
    }
    if (value == "MID") {
        return 4;
    }
    if (value == "FWD") {
        return 6;
    }
    return 0;
}
