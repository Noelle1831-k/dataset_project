#include "app.hpp"

using namespace std;

bool isBlank(const string &line) {
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur = "";
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur = "";
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

static bool isIdent(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i++) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool isId(const string &text) {
    return isIdent(text, 16);
}

bool isTag(const string &text) {
    return isIdent(text, 12);
}

bool parseInteger(const string &text, int lo, int hi, int &out) {
    if (text.empty() || text.size() > 10) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text.size() - start == 0 || text.size() - start > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parseTagFilter(const string &text) {
    if (text == "*") {
        return true;
    }
    return isTag(text);
}
