#include "app.hpp"

#include <sstream>

namespace parser {

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool isAsciiId(const std::string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

std::string requireId(const std::string &token, const std::string &code) {
    if (!isAsciiId(token)) {
        throw CliError{code};
    }
    return token;
}

bool parseRawInt(const std::string &token, ll &out) {
    if (token.empty()) {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        i = 1;
    }
    if (i >= token.size()) {
        return false;
    }
    ll value = 0;
    while (i < token.size()) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000LL) {
            return false;
        }
        value = value * 10 + static_cast<ll>(ch - '0');
        i += 1;
    }
    if (negative) {
        out = -value;
    } else {
        out = value;
    }
    return true;
}

ll parseIntStrict(const std::string &token, ll low, ll high, const std::string &code) {
    ll value = 0;
    if (!parseRawInt(token, value)) {
        throw CliError{code};
    }
    if (value < low || value > high) {
        throw CliError{code};
    }
    return value;
}

std::vector<ll> parseGears(const std::vector<std::string> &tokens) {
    if (tokens.size() < 1 || tokens.size() > 16) {
        throw CliError{"BAD_GEAR"};
    }
    std::vector<ll> gears;
    for (size_t i = 0; i < tokens.size(); i += 1) {
        gears.push_back(parseIntStrict(tokens[i], 1, 6, "BAD_GEAR"));
    }
    return gears;
}

}  // namespace parser
