#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i > start) {
            parts.push_back(line.substr(start, i - start));
        }
    }
    return parts;
}

bool parseIntToken(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    char *end = nullptr;
    errno = 0;
    long parsed = std::strtol(token.c_str(), &end, 10);
    if (errno == ERANGE || end == token.c_str() || *end != '\0') {
        return false;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseManyInts(const std::vector<std::string> &args, std::vector<int> &values) {
    values.clear();
    for (std::size_t i = 0; i < args.size(); i += 1) {
        int value = 0;
        if (!parseIntToken(args[i], value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

std::string upperText(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}
