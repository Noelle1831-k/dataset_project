#include "app.hpp"

#include <cctype>

namespace {
const char *kLETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool valid_token(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < tok.size(); index += 1) {
        if (std::strchr(kLETTERS, tok[index]) == nullptr) {
            return false;
        }
    }
    return true;
}

bool read_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (tok[0] == '-') {
        if (tok.size() == 1) {
            return false;
        }
        negative = true;
        index = 1;
    }
    long long value = 0;
    for (; index < tok.size(); index += 1) {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            value = 2000000000LL;
        }
    }
    out = negative ? -value : value;
    return true;
}

NumCheck check_int(const std::string &tok, int low, int high) {
    NumCheck result;
    result.ok = false;
    result.value = 0;
    result.err = "";
    long long parsed = 0;
    if (!read_int(tok, parsed)) {
        result.err = "BAD_NUM";
        return result;
    }
    if (parsed < static_cast<long long>(low) || parsed > static_cast<long long>(high)) {
        result.err = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = static_cast<int>(parsed);
    return result;
}

bool check_mode(const std::string &tok, std::string &out) {
    if (tok == "PICKUP") {
        out = "PICKUP";
        return true;
    }
    if (tok == "DELIVERY") {
        out = "DELIVERY";
        return true;
    }
    return false;
}

bool arity(const std::vector<std::string> &tokens, std::size_t low, std::size_t high) {
    if (tokens.size() < low) {
        return false;
    }
    if (high > 0 && tokens.size() > high) {
        return false;
    }
    return true;
}
