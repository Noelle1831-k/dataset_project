#include "app.hpp"

#include <cctype>

using namespace std;

static bool isSpaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

vector<string> splitTokens(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isSpaceChar(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isSpaceChar(line[index])) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const string &text, ll &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    ll sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    ll value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_INT) {
            return false;
        }
        index += 1;
    }
    out = sign * value;
    return true;
}

bool parseNonneg(const string &text, ll &out) {
    ll value = 0;
    if (!parseInteger(text, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = value;
    return true;
}

string upperOf(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}
