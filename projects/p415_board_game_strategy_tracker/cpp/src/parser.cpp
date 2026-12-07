#include "app.hpp"

#include <cctype>

using namespace std;

vector<string> splitFields(const string &line) {
    vector<string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
}

string upperToken(const string &token) {
    string out = token;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char)(out[i] - 32);
        }
    }
    return out;
}

bool parseStrictInt(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t idx = 0;
    long long sign = 1;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    if (idx >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_CAP) {
            return false;
        }
        idx += 1;
    }
    out = sign * value;
    return true;
}

bool validToken(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    if ((int)tok.size() < 1 || (int)tok.size() > MAX_TOKEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

string errCode(const string &code) {
    return "ERR " + code;
}
