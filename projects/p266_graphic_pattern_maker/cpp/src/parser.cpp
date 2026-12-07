#include "app.hpp"

namespace {

bool digitOnly(const std::string &body) {
    if (body.empty()) {
        return false;
    }
    for (size_t i = 0; i < body.size(); i += 1) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parseInteger(const std::string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    std::string body = token;
    long long sign = 1;
    if (body[0] == '-') {
        sign = -1;
        body = body.substr(1);
    }
    if (!digitOnly(body)) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < body.size(); i += 1) {
        value = value * 10 + (body[i] - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    out = value * sign;
    return true;
}

bool parseUnsigned(const std::string &token, long long &out) {
    long long value = 0;
    if (!parseInteger(token, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool validColor(long long value) {
    return inRange(value, 0, 9);
}

bool validRotation(long long value) {
    return value == 0 || value == 90 || value == 180 || value == 270;
}

bool validDims(long long width, long long height) {
    if (!inRange(width, 1, MAX_SIDE)) {
        return false;
    }
    if (!inRange(height, 1, MAX_SIDE)) {
        return false;
    }
    return width * height <= MAX_CELLS;
}

bool validPatternDims(long long width, long long height) {
    if (!inRange(width, 1, MAX_PATTERN_SIDE)) {
        return false;
    }
    return inRange(height, 1, MAX_PATTERN_SIDE);
}

bool parseCells(const std::string &text, int count, std::vector<int> &out) {
    if (count < 0) {
        return false;
    }
    if (static_cast<int>(text.size()) != count) {
        return false;
    }
    out.clear();
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        out.push_back(ch - '0');
    }
    return true;
}
