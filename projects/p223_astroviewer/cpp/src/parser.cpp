#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string buf = "";
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!buf.empty()) {
                tokens.push_back(buf);
                buf.clear();
            }
        } else {
            buf.push_back(ch);
        }
    }
    if (!buf.empty()) {
        tokens.push_back(buf);
    }
    return tokens;
}

bool parseInteger(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i == tok.size()) {
        return false;
    }
    long long value = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 4000000000LL) {
            return false;
        }
        i += 1;
    }
    out = (int)(sign * value);
    return true;
}

bool inRange(int value, int low, int high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

string lowerAscii(const string &text) {
    string out = "";
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            out.push_back((char)(ch + 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

bool isLowerWord(const string &tok, int maxLen) {
    if (tok.empty() || (int)tok.size() > maxLen) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseKind(const string &tok, string &out) {
    string low = lowerAscii(tok);
    if (low == "star" || low == "planet" || low == "galaxy" || low == "nebula") {
        out = low;
        return true;
    }
    return false;
}

bool startsWith(const string &text, const string &prefix) {
    if (prefix.size() > text.size()) {
        return false;
    }
    size_t i = 0;
    while (i < prefix.size()) {
        if (text[i] != prefix[i]) {
            return false;
        }
        i += 1;
    }
    return true;
}
