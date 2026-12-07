#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> fields;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t') {
            if (!current.empty()) {
                fields.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        fields.push_back(current);
    }
    return fields;
}

bool is_ascii_digits(const string &text) {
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

bool parse_uint(const string &text, int limit, int &out) {
    if (!is_ascii_digits(text)) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        value = value * 10 + (text[i] - '0');
        if (value > limit) {
            return false;
        }
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_token(const string &text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(text[i]);
        if (code <= 32 || code > 126) {
            return false;
        }
    }
    return true;
}

bool valid_ident(const string &text, int limit) {
    if (!valid_token(text, limit)) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
