#include "app.hpp"

#include <sstream>

static bool isWordChar(char ch)
{
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_' || ch == '.' || ch == '-';
}

std::vector<std::string> tokenize(const std::string &line)
{
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string piece;
    while (stream >> piece) {
        tokens.push_back(piece);
    }
    return tokens;
}

bool isWord(const std::string &token)
{
    if (token.empty() || token.size() > 32) {
        return false;
    }
    std::size_t i = 0;
    while (i < token.size()) {
        if (!isWordChar(token[i])) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parseInteger(const std::string &token, long long &out)
{
    if (token.empty() || token.size() > 12) {
        return false;
    }
    std::size_t i = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        i = 1;
    } else if (token[0] == '+') {
        i = 1;
    }
    if (i >= token.size()) {
        return false;
    }
    long long total = 0;
    while (i < token.size()) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > MAX_INT_VALUE) {
            return false;
        }
        i += 1;
    }
    out = total * sign;
    return true;
}

bool parseNonNegative(const std::string &token, int &out)
{
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parsePositive(const std::string &token, int &out)
{
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value <= 0) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseFilter(const std::string &token, std::string &out)
{
    if (token == "*") {
        out.clear();
        return true;
    }
    if (isWord(token)) {
        out = token;
        return true;
    }
    return false;
}
