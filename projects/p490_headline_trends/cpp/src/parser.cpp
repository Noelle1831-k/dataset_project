#include "app.hpp"
using namespace std;

static const long long MAX_ABS_INT = 1000000000LL;

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

static bool is_digits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &text, long long &out) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    bool negative = false;
    string body = text;
    if (body[0] == '-') {
        negative = true;
        body = body.substr(1);
        if (body.empty()) {
            return false;
        }
    }
    if (!is_digits(body)) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < body.size(); i += 1) {
        value = value * 10 + (body[i] - '0');
        if (value > MAX_ABS_INT) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool is_valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
            || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_valid_category(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        if (!lower && ch != '-') {
            return false;
        }
    }
    return true;
}

long long div_trunc(long long value, long long denom) {
    if (value >= 0) {
        return value / denom;
    }
    return -((-value) / denom);
}

long long clamp_ll(long long value, long long low, long long high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
