#include "app.hpp"

#include <cctype>

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    int index = 0;
    int length = static_cast<int>(line.size());
    while (index < length) {
        while (index < length && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        string token;
        while (index < length && !isspace(static_cast<unsigned char>(line[index]))) {
            token.push_back(line[index]);
            index += 1;
        }
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    int index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= static_cast<int>(text.size())) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (index < static_cast<int>(text.size())) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    out = sign * value;
    return true;
}

bool parse_range(const string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (int index = 1; index < static_cast<int>(text.size()); index += 1) {
        char ch = text[index];
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_name(const string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (int index = 0; index < static_cast<int>(text.size()); index += 1) {
        char ch = text[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_type(const string &text) {
    return text == "planet" || text == "moon" || text == "dwarf" ||
           text == "asteroid" || text == "comet";
}

bool valid_field(const string &text) {
    return text == "name" || text == "type" || text == "dist" ||
           text == "radius" || text == "moons";
}
