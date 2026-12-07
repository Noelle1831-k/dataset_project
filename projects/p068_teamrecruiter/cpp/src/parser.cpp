#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool parseInteger(const string &token, long long &value) {
    size_t pos = 0;
    bool negative = false;
    if (pos < token.size() && token[pos] == '-') {
        negative = true;
        pos += 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long acc = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (acc > (MAX_INT - digit) / 10) {
            return false;
        }
        acc = acc * 10 + digit;
        pos += 1;
    }
    value = negative ? -acc : acc;
    return true;
}

bool parseNonNeg(const string &token, long long &value) {
    long long parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool parsePositive(const string &token, long long &value) {
    long long parsed = 0;
    if (!parseNonNeg(token, parsed)) {
        return false;
    }
    if (parsed <= 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool tokenOk(const string &token) {
    return token.size() > 0 && token.size() <= 63;
}

bool hasArity(const vector<string> &parts, size_t expected) {
    return parts.size() == expected;
}

vector<string> failure(const string &code) {
    return {string("ERR ") + code};
}

string upperCommand(const string &token) {
    string result = token;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}
