#include "app.hpp"

#include <cctype>

namespace sg {
namespace parser {

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (std::isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(line[i]);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_id(const std::string& value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < value.size(); i += 1) {
        char ch = value[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (i == 0) {
            if (!alpha && !digit) {
                return false;
            }
        } else if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_ranged(const std::string& text, int low, int high, int& value,
                  bool allow_negative) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        if (!allow_negative) {
            return false;
        }
        negative = true;
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long number = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 2147483647LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

}
}
