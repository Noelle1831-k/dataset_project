#include "app.hpp"

using namespace std;

// Line tokenizer plus strict integer and argument validation helpers.

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t'
                || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t'
                && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        parts.push_back(line.substr(start, i - start));
    }
    return parts;
}

bool to_int(const string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool in_range(long long value, long long lo, long long hi) {
    if (value < lo) {
        return false;
    }
    if (value > hi) {
        return false;
    }
    return true;
}

bool is_name(const string &tok) {
    if (tok.size() == 0 || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

long long tdiv(long long num, long long den) {
    if (den <= 0) {
        return 0;
    }
    return num / den;
}
