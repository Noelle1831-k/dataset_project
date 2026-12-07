#include "app.hpp"

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool parse_int(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (i >= text.size()) {
        return false;
    }
    long long value = 0;
    for (; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    value *= sign;
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

int parse_pid(const string &text) {
    if (text.size() < 2 || text[0] != 'P') {
        return -1;
    }
    int num = 0;
    if (!parse_int(text.substr(1), num)) {
        return -1;
    }
    if (num < 1) {
        return -1;
    }
    return num;
}

int parse_range(const string &text, int lo, int hi) {
    int num = 0;
    if (!parse_int(text, num)) {
        return -1;
    }
    if (num < lo || num > hi) {
        return -1;
    }
    return num;
}

bool parse_coord_pair(const string &rtext, const string &ctext, int &r, int &c) {
    r = parse_range(rtext, 0, BOARD_SIZE - 1);
    c = parse_range(ctext, 0, BOARD_SIZE - 1);
    if (r < 0 || c < 0) {
        return false;
    }
    return true;
}

bool parse_cell(const string &text, int &r, int &c) {
    size_t comma = text.find(',');
    if (comma == string::npos) {
        return false;
    }
    if (text.find(',', comma + 1) != string::npos) {
        return false;
    }
    string left = text.substr(0, comma);
    string right = text.substr(comma + 1);
    return parse_coord_pair(left, right, r, c);
}

bool parse_tile(const string &text, char &tile, int &value) {
    if (text.size() != 1) {
        return false;
    }
    char ch = text[0];
    if (ch < 'A' || ch > 'E') {
        return false;
    }
    tile = ch;
    value = ch - 'A' + 1;
    return true;
}
