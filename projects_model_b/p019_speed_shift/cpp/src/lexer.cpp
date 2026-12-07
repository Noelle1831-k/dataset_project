#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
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

bool engine::isValidId(const string &text) {
    if (text.size() < 1 || text.size() > static_cast<size_t>(kIdMax)) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::decodeInt(const string &text, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        i64 digit = ch - '0';
        if (value > (9223372036854775807LL - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    out = negative ? -value : value;
    return true;
}

bool engine::decodeBounded(const string &text, i64 lo, i64 hi, i64 &out) {
    i64 value = 0;
    if (!decodeInt(text, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool engine::splitCsv(const string &text, vector<string> &out) {
    out.clear();
    if (text.empty()) {
        return false;
    }
    string current;
    for (char ch : text) {
        if (ch == ',') {
            if (current.empty()) {
                return false;
            }
            out.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    if (current.empty()) {
        return false;
    }
    out.push_back(current);
    return true;
}
