#include "app.hpp"

#include <cctype>

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string token;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
            continue;
        }
        token.push_back(ch);
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_uint(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        value = value * 10 + (text[i] - '0');
        if (value > 1000000) {
            return false;
        }
    }
    out = (int)value;
    return true;
}

bool parse_signed(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    string body = text;
    int sign = 1;
    if (body[0] == '-') {
        sign = -1;
        body = body.substr(1);
    } else if (body[0] == '+') {
        body = body.substr(1);
    }
    if (body.empty()) {
        return false;
    }
    int magnitude = 0;
    if (!parse_uint(body, magnitude)) {
        return false;
    }
    out = magnitude * sign;
    return true;
}

bool parse_id(const string &text, string &out) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    out = text;
    return true;
}

bool parse_sector(const string &text, int &out) {
    int value = 0;
    if (!parse_uint(text, value)) {
        return false;
    }
    if (value < 2 || value > 64) {
        return false;
    }
    out = value;
    return true;
}

bool bounded(const string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_signed(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool bounded_uint(const string &text, int low, int high, int &out) {
    int value = 0;
    if (!parse_uint(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

string fail(const string &code) {
    return "ERR " + code;
}

string upper_text(string text) {
    for (size_t i = 0; i < text.size(); i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
    return text;
}

int abs_int(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}
