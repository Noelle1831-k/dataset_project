#include "app.hpp"

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> toks;
    std::istringstream stream(line);
    std::string piece;
    while (stream >> piece) {
        bool keep = true;
        for (size_t i = 0; i < piece.size(); ++i) {
            unsigned char raw = static_cast<unsigned char>(piece[i]);
            if (raw < 32 || raw == 127) {
                keep = false;
                break;
            }
        }
        if (keep) {
            toks.push_back(piece);
        }
    }
    return toks;
}

bool parseUint(const std::string &token, ll &out) {
    if (token.empty()) {
        return false;
    }
    if (token.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    if (token.size() > 1 && token[0] == '0') {
        return false;
    }
    ll value = 0;
    for (size_t i = 0; i < token.size(); ++i) {
        value = value * 10 + static_cast<ll>(token[i] - '0');
    }
    if (value > INT_LIMIT) {
        return false;
    }
    out = value;
    return true;
}

bool parseRange(const std::string &token, ll low, ll high, ll &out) {
    ll value = 0;
    if (!parseUint(token, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

std::string commandName(const std::string &token) {
    std::string upper = token;
    for (size_t i = 0; i < upper.size(); ++i) {
        if (upper[i] >= 'a' && upper[i] <= 'z') {
            upper[i] = static_cast<char>(upper[i] - 'a' + 'A');
        }
    }
    return upper;
}
