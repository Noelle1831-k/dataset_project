#include "app.hpp"

using namespace std;

static bool name_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= '0' && c <= '9') {
        return true;
    }
    return c == '_' || c == '-';
}

static bool name_like(const string &text, size_t low, size_t high) {
    if (text.size() < low || text.size() > high) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (!name_char(text[i])) {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        bool blank = c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
        if (blank) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(c);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parse_int(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    size_t digits = text.size() - index;
    if (digits < 1 || digits > 9) {
        return false;
    }
    long long value = 0;
    while (index < text.size()) {
        char c = text[index];
        if (c < '0' || c > '9') {
            return false;
        }
        value = value * 10 + (c - '0');
        index += 1;
    }
    out = sign * value;
    return true;
}

bool valid_id(const string &text) {
    return name_like(text, 1, 16);
}

bool valid_title(const string &text) {
    return name_like(text, 1, 24);
}

bool valid_label(const string &text) {
    return name_like(text, 1, 16);
}

bool valid_color(const string &text) {
    return text == "red" || text == "blue" || text == "green"
        || text == "amber" || text == "violet";
}

bool clamp_int(const string &text, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}
