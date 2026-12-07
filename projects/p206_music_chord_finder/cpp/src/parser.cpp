#include "app.hpp"

#include <sstream>

const std::vector<std::string> QUALITIES = {
    "maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7"
};

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::size_t first = line.find_first_not_of(" \t\r\n\v\f");
    if (first == std::string::npos || line[first] == '#') {
        return parts;
    }
    std::istringstream stream(line.substr(first));
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool is_identifier(const std::string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(token[i]);
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_int_strict(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t begin = 0;
    if (token[0] == '+' || token[0] == '-') {
        begin = 1;
    }
    if (begin >= token.size() || token.size() - begin > 10) {
        return false;
    }
    for (std::size_t i = begin; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    long long amount = 0;
    for (std::size_t i = begin; i < token.size(); ++i) {
        amount = amount * 10 + (token[i] - '0');
    }
    if (token[0] == '-') {
        amount = -amount;
    }
    if (amount < -2147483647LL || amount > 2147483647LL) {
        return false;
    }
    value = static_cast<int>(amount);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int quality_index(const std::string &name) {
    for (std::size_t i = 0; i < QUALITIES.size(); ++i) {
        if (QUALITIES[i] == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool parse_pitch_classes(const std::string &token, std::vector<int> &pitches) {
    pitches.clear();
    std::size_t start = 0;
    while (start <= token.size()) {
        std::size_t comma = token.find(',', start);
        std::string field = comma == std::string::npos
            ? token.substr(start) : token.substr(start, comma - start);
        if (field.empty() || pitches.size() >= 6) {
            return false;
        }
        int value = 0;
        if (!parse_int_strict(field, value) || !in_range(value, 0, 11)) {
            return false;
        }
        for (std::size_t i = 0; i < pitches.size(); ++i) {
            if (pitches[i] == value) {
                return false;
            }
        }
        pitches.push_back(value);
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    return !pitches.empty();
}

std::string to_upper(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}
