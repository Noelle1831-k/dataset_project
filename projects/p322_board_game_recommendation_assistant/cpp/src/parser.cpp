#include "app.hpp"

#include <cstdlib>
#include <sstream>

using namespace std;

bool tokenize(const string &line, vector<string> &tokens) {
    tokens.clear();
    istringstream scanner(line);
    string piece;
    while (scanner >> piece) {
        tokens.push_back(piece);
    }
    return !tokens.empty();
}

bool is_ident(const string &text) {
    if (text.size() < 1 || text.size() > static_cast<size_t>(MAX_ID_LEN)) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool is_word(const string &text, size_t limit) {
    if (text.size() < 1 || text.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        int code = static_cast<int>(text[i]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parse_int_strict(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    char first = text[0];
    if (first == '-') {
        sign = -1;
        start = 1;
    } else if (first == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > MAX_INT_MAGNITUDE) {
            return false;
        }
    }
    out = static_cast<int>(sign * value);
    return true;
}

int field_id(const string &token) {
    if (token == "name") {
        return F_NAME;
    }
    if (token == "minp") {
        return F_MINP;
    }
    if (token == "maxp") {
        return F_MAXP;
    }
    if (token == "dur") {
        return F_DUR;
    }
    if (token == "cx") {
        return F_CX;
    }
    if (token == "rating") {
        return F_RATING;
    }
    if (token == "theme") {
        return F_THEME;
    }
    return 0;
}

int abs_int(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}
