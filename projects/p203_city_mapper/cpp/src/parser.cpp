#include "app.hpp"

#include <cstdio>
#include <string>
#include <vector>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            pos += 1;
            continue;
        }
        size_t start = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' && line[pos] != '\r') {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool isDigits(const string &text) {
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

bool parseUint(const string &text, long long &out) {
    if (!isDigits(text)) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        value = value * 10 + (text[i] - '0');
        if (value > MAX_VALUE) {
            return false;
        }
    }
    out = value;
    return true;
}

int parseMode(const string &text) {
    for (int code = 0; code < MODE_COUNT; code += 1) {
        if (text == modeName(code)) {
            return code;
        }
    }
    return -1;
}

string modeName(int code) {
    static const char *names[MODE_COUNT] = {"WALK", "BIKE", "BUS", "RAIL"};
    if (code < 0 || code >= MODE_COUNT) {
        return "?";
    }
    return names[code];
}

bool parseStop(const string &text, string &out) {
    if (text.empty() || text.size() > static_cast<size_t>(MAX_STOP_LEN)) {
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
    out = text;
    return true;
}
