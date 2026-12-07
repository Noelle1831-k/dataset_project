#include "app.hpp"

using namespace std;

namespace {
bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}
}

vector<string> splitFields(const string &line) {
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

bool isToken(const string &value) {
    if (value.empty() || value.size() > 64) {
        return false;
    }
    for (size_t i = 0; i < value.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(value[i]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool parseIntToken(const string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (size_t i = start; i < token.size(); i += 1) {
        if (!isDigitChar(token[i])) {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < token.size(); i += 1) {
        value = value * 10 + (token[i] - '0');
        if (value > 2000000) {
            return false;
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
