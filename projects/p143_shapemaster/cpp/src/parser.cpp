#include "app.hpp"

namespace {

bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

}  // namespace

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    size_t idx = 0;
    while (idx < line.size()) {
        char ch = line[idx];
        if (isSpaceChar(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
        idx += 1;
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseIntStrict(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t idx = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        sign = (tok[0] == '-') ? -1 : 1;
        idx = 1;
    }
    if (idx >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        idx += 1;
    }
    out = sign * value;
    return true;
}

bool validId(long long value) {
    return value >= 1 && value <= 1000000LL;
}

bool validGroup(long long value) {
    return value >= 1 && value <= 1000000LL;
}

bool validCoord(long long value) {
    return value >= -100000LL && value <= 100000LL;
}

bool validSize(long long value) {
    return value >= 1 && value <= 10000LL;
}

bool validColor(long long value) {
    return value >= 0 && value <= 15LL;
}

bool validType(const std::string &kind) {
    return kind == "rect" || kind == "circle" || kind == "tri" || kind == "poly";
}

std::string parseAxis(const std::string &tok) {
    if (tok == "x" || tok == "y") {
        return tok;
    }
    return "";
}

bool parseRange(const std::vector<std::string> &tokens, size_t start, size_t count,
                std::vector<long long> &out) {
    if (tokens.size() != start + count) {
        return false;
    }
    out.clear();
    size_t idx = start;
    while (idx < tokens.size()) {
        long long value = 0;
        if (!parseIntStrict(tokens[idx], value)) {
            return false;
        }
        out.push_back(value);
        idx += 1;
    }
    return true;
}

std::string checkShapeArgs(long long sid, long long x, long long y, long long w,
                           long long h, long long color) {
    if (!validId(sid)) {
        return "RANGE";
    }
    if (!validCoord(x) || !validCoord(y)) {
        return "RANGE";
    }
    if (!validSize(w) || !validSize(h)) {
        return "RANGE";
    }
    if (!validColor(color)) {
        return "RANGE";
    }
    return "";
}
