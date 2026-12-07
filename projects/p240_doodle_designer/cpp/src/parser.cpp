#include "app.hpp"

bool parseInteger(const string &token, int minimum, int maximum, int &out) {
    if (token.empty()) {
        return false;
    }
    int sign = 1;
    int index = 0;
    if (token[0] == '+') {
        index = 1;
    } else if (token[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (index >= static_cast<int>(token.size())) {
        return false;
    }
    int value = 0;
    while (index < static_cast<int>(token.size())) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - 48);
        if (value > 100000000) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < minimum || value > maximum) {
        return false;
    }
    out = value;
    return true;
}

bool parseColor(const string &token, int &out) {
    if (token.size() != 7 || token[0] != '#') {
        return false;
    }
    int value = 0;
    int index = 1;
    while (index < 7) {
        char ch = token[index];
        int digit;
        if (ch >= '0' && ch <= '9') {
            digit = ch - 48;
        } else if (ch >= 'A' && ch <= 'F') {
            digit = ch - 55;
        } else if (ch >= 'a' && ch <= 'f') {
            digit = ch - 87;
        } else {
            return false;
        }
        value = value * 16 + digit;
        index += 1;
    }
    out = value;
    return true;
}

string colorText(int value) {
    const char *digits = "0123456789ABCDEF";
    string result = "#";
    int shift = 20;
    while (shift >= 0) {
        result += digits[(value >> shift) & 15];
        shift -= 4;
    }
    return result;
}

vector<string> splitTokens(const string &line) {
    vector<string> tokens;
    istringstream reader(line);
    string token;
    while (reader >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
