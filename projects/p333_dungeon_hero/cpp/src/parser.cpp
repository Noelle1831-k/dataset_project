#include "app.hpp"

#include <cctype>

namespace dungeon {

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> words;
    std::string current;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        words.push_back(current);
    }
    return words;
}

std::string upper_text(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i++) {
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));
    }
    return out;
}

bool parse_int(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos++;
    }
    out = static_cast<int>(value * sign);
    return true;
}

bool in_range(const std::string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

}
