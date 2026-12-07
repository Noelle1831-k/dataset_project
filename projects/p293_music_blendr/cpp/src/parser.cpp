#include "app.hpp"

#include <cctype>
#include <climits>

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t start = 0;
    std::size_t index = 0;
    while (index < line.size()) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (index > start) {
                tokens.push_back(line.substr(start, index - start));
            }
            start = index + 1;
        }
        index += 1;
    }
    if (start < line.size()) {
        tokens.push_back(line.substr(start));
    }
    return tokens;
}

bool parse_int(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    int sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        if (text[0] == '-') {
            sign = -1;
        }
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
        if (value > 2147483648LL) {
            return false;
        }
        pos += 1;
    }
    if (sign < 0) {
        value = -value;
    }
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_field(const std::string &field) {
    return field == "bpm" || field == "pitch" || field == "gain" || field == "dur";
}

bool field_bounds(const std::string &field, int &low, int &high) {
    if (field == "bpm") {
        low = 40;
        high = 300;
        return true;
    }
    if (field == "pitch") {
        low = -24;
        high = 24;
        return true;
    }
    if (field == "gain") {
        low = 0;
        high = 10000;
        return true;
    }
    if (field == "dur") {
        low = 100;
        high = 3600000;
        return true;
    }
    return false;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
