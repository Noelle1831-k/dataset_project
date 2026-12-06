#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

AppError::AppError(const std::string &value) : code(value) {}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && !std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    return parts;
}

void need_args(const std::vector<std::string> &argv, std::size_t count) {
    if (argv.size() != count) {
        throw AppError("ERR ARGS");
    }
}

int parse_int(const std::string &raw, int low, int high) {
    std::string text = raw;
    if (!text.empty() && std::isspace(static_cast<unsigned char>(text[0]))) {
        std::size_t first = 0;
        while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) {
            first += 1;
        }
        text = text.substr(first);
    }
    if (text.empty() || text.size() > 12) {
        throw AppError("ERR ARGS");
    }
    int sign = 1;
    std::size_t index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        throw AppError("ERR ARGS");
    }
    long long value = 0;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw AppError("ERR ARGS");
        }
        value = value * 10 + (ch - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        throw AppError("ERR RANGE");
    }
    return static_cast<int>(value);
}

std::string parse_id(const std::string &raw) {
    if (raw.empty() || raw.size() > 16) {
        throw AppError("ERR ID");
    }
    for (std::size_t i = 0; i < raw.size(); i += 1) {
        char ch = raw[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            throw AppError("ERR ID");
        }
    }
    return raw;
}

std::string parse_name(const std::string &raw) {
    if (raw.empty() || raw.size() > 32) {
        throw AppError("ERR NAME");
    }
    for (std::size_t i = 0; i < raw.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(raw[i]);
        if (code < 33 || code > 126) {
            throw AppError("ERR NAME");
        }
    }
    return raw;
}

bool parse_status(const std::string &raw) {
    if (raw == "OK") {
        return true;
    }
    if (raw == "SKIP") {
        return false;
    }
    throw AppError("ERR ARGS");
}
