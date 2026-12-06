#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_uint(const std::string& token, long long limit, long long& value) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    long long parsed = 0;
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > limit) {
            return false;
        }
    }
    value = parsed;
    return true;
}

bool valid_name(const std::string& token) {
    if (token.empty() || token.size() > 20) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_role(const std::string& token) {
    return token == "GK" || token == "DEF" || token == "MID" || token == "FWD";
}
