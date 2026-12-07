#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

bool parseInt(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    if (text.size() - index > 9) {
        return false;
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    out = static_cast<int>(negative ? -value : value);
    return true;
}

bool parseArgs(const std::vector<std::string> &tokens, size_t expected,
               std::vector<int> &out) {
    out.clear();
    if (tokens.size() != expected) {
        return false;
    }
    for (size_t i = 0; i < tokens.size(); i += 1) {
        int value = 0;
        if (!parseInt(tokens[i], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

std::string verbOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    std::string verb = tokens[0];
    for (size_t i = 0; i < verb.size(); i += 1) {
        verb[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(verb[i])));
    }
    return verb;
}

bool inBoard(int rows, int cols, int r, int c) {
    if (rows <= 0 || cols <= 0) {
        return false;
    }
    if (r < 0 || c < 0) {
        return false;
    }
    if (r >= rows || c >= cols) {
        return false;
    }
    return true;
}

int clampInt(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool validDimension(int value, int maximum) {
    return value >= MIN_DIM && value <= maximum;
}

bool validValue(int value) {
    return value >= MIN_VALUE && value <= MAX_VALUE;
}
