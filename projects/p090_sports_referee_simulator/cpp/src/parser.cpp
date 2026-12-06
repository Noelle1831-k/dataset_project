#include "app.hpp"

using namespace std;

vector<string> splitTokens(const string &line) {
    vector<string> tokens;
    string buf;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!buf.empty()) {
                tokens.push_back(buf);
                buf.clear();
            }
        } else {
            buf += ch;
        }
    }
    if (!buf.empty()) {
        tokens.push_back(buf);
    }
    return tokens;
}

string upperWord(const string &text) {
    string out;
    for (char ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            out += static_cast<char>(ch - 32);
        } else {
            out += ch;
        }
    }
    return out;
}

bool isDigits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const string &text, int lo, int hi, int &out) {
    if (!isDigits(text)) {
        return false;
    }
    long long value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > hi) {
            return false;
        }
    }
    if (value < lo) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validName(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_NAME) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}
