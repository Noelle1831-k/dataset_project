#include "app.hpp"

#include <cctype>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i])) != 0) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i])) == 0) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    const long long cap = 1000000000000000LL;
    bool overflow = false;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        long long digit = static_cast<long long>(ch - '0');
        if (overflow) {
            continue;
        }
        if (value > (cap - digit) / 10) {
            overflow = true;
            value = cap;
        } else {
            value = value * 10 + digit;
        }
    }
    out = sign * value;
    return true;
}

bool parse_args(const std::vector<std::string> &tokens, int count,
                std::vector<long long> &out) {
    if (static_cast<int>(tokens.size()) != count) {
        return false;
    }
    out.clear();
    for (std::size_t i = 0; i < tokens.size(); i += 1) {
        long long value = 0;
        if (!parse_int(tokens[i], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool dim_ok(long long value) {
    return in_range(value, 1, MAX_DIM);
}

bool color_ok(long long value) {
    return in_range(value, 1, MAX_COLOR);
}

bool cell_ok(int rows, int cols, long long r, long long c) {
    if (!in_range(r, 1, rows)) {
        return false;
    }
    if (!in_range(c, 1, cols)) {
        return false;
    }
    return true;
}

bool parse_path(const std::vector<std::string> &tokens, int need,
                std::vector<Coord> &out) {
    if (static_cast<int>(tokens.size()) != need) {
        return false;
    }
    std::vector<long long> flat;
    for (std::size_t i = 0; i < tokens.size(); i += 1) {
        long long value = 0;
        if (!parse_int(tokens[i], value)) {
            return false;
        }
        flat.push_back(value);
    }
    out.clear();
    for (std::size_t i = 0; i + 1 < flat.size(); i += 2) {
        int r = static_cast<int>(flat[i]);
        int c = static_cast<int>(flat[i + 1]);
        Coord cell;
        cell.r = r;
        cell.c = c;
        out.push_back(cell);
    }
    return true;
}
