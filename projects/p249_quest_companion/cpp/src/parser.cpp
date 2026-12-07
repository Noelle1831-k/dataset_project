#include "app.hpp"
#include <cctype>
#include <sstream>

namespace qc {

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseIntToken(const std::string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (token[pos] == '+' || token[pos] == '-') {
        if (token[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long value = 0;
    for (; pos < token.size(); pos += 1) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validText(const std::string &token, int limit) {
    if (token.empty() || static_cast<int>(token.size()) > limit) {
        return false;
    }
    for (char ch : token) {
        int code = static_cast<int>(static_cast<unsigned char>(ch));
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

std::string commandOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    return tokens[0];
}

bool countIs(const std::vector<std::string> &tokens, std::size_t expected) {
    return tokens.size() == expected;
}

std::string errorLine(const std::string &code) {
    return "ERR " + code;
}

}
