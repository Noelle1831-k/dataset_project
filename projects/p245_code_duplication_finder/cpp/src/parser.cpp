#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace std;

vector<string> splitFields(const string &line) {
    vector<string> fields;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        fields.push_back(line.substr(start, index - start));
    }
    return fields;
}

bool parseInteger(const string &text, long long low, long long high, long long &out) {
    if (text.empty() || text.size() > 11) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return false;
        }
        pos += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validName(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    const string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./-";
    for (char ch : text) {
        if (allowed.find(ch) == string::npos) {
            return false;
        }
    }
    return true;
}

bool validPrefix(const string &text) {
    if (text == "*") {
        return true;
    }
    return validName(text, FILE_LEN);
}

static bool validToken(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > TOKEN_LEN) {
        return false;
    }
    const string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
    for (char ch : text) {
        if (allowed.find(ch) == string::npos) {
            return false;
        }
    }
    return true;
}

bool parseTokens(const string &raw, vector<string> &tokens) {
    tokens.clear();
    if (raw.empty() || raw.size() > 240) {
        return false;
    }
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        string part = raw.substr(start, comma == string::npos ? string::npos : comma - start);
        if (!validToken(part)) {
            return false;
        }
        tokens.push_back(part);
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    return static_cast<int>(tokens.size()) >= MIN_TOKENS &&
           static_cast<int>(tokens.size()) <= MAX_TOKENS;
}
