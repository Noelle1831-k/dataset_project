#include "app.hpp"

namespace {

const char *kClassNames[] = {"SCOUT", "CRUISER", "HAULER", "DREADNOUGHT"};

}  // namespace

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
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

string toUpper(const string &token) {
    string result;
    result.reserve(token.size());
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            result.push_back(static_cast<char>(ch - 32));
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

bool parseInt(const string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        pos = 1;
    } else if (token[0] == '+') {
        pos = 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long value = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000) {
            return false;
        }
        pos += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

int classIndex(const string &token) {
    string name = toUpper(token);
    for (int i = 0; i < 4; ++i) {
        if (name == kClassNames[i]) {
            return i;
        }
    }
    return -1;
}
