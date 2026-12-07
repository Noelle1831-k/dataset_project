#include "app.hpp"

#include <cerrno>
#include <climits>
#include <cctype>
#include <cstdlib>

std::vector<std::string> split_words(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        parts.push_back(line.substr(start, index - start));
    }
    return parts;
}

bool parse_int_strict(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    char first = text[0];
    if (!(std::isdigit(static_cast<unsigned char>(first)) || first == '+' || first == '-')) {
        return false;
    }
    errno = 0;
    char *end = nullptr;
    long long parsed = std::strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end != text.c_str() + text.size()) {
        return false;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_ints(const std::vector<std::string> &args, int expected,
                std::vector<int> &values) {
    values.clear();
    if (static_cast<int>(args.size()) != expected) {
        return false;
    }
    for (const std::string &token : args) {
        int value = 0;
        if (!parse_int_strict(token, value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool parse_best(const std::vector<std::string> &args, int &limit) {
    if (args.empty()) {
        limit = 3;
        return true;
    }
    if (args.size() != 1) {
        return false;
    }
    int value = 0;
    if (!parse_int_strict(args[0], value)) {
        return false;
    }
    if (!in_range(value, 1, 10)) {
        return false;
    }
    limit = value;
    return true;
}
