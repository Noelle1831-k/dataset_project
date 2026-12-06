#include "app.hpp"

using namespace std;

vector<string> tokenizeLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string tok;
    while (stream >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

bool isDigitToken(const string &tok) {
    size_t start = 0;
    if (!tok.empty() && (tok[0] == '-' || tok[0] == '+')) {
        start = 1;
    }
    if (start >= tok.size() || tok.size() > 12) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parseRange(const string &tok, long long lo, long long hi, long long &out) {
    if (!isDigitToken(tok)) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = tok[0] == '-';
        start = 1;
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i++) {
        value = value * 10 + (tok[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool parseId(const string &tok, int &out) {
    long long value = 0;
    if (!parseRange(tok, 1, 9999, value)) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parseFrame(const string &tok, long long &out) {
    return parseRange(tok, 0, 100000, out);
}

bool parseCoord(const string &tok, long long &out) {
    return parseRange(tok, -1000000, 1000000, out);
}

bool validName(const string &tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < tok.size(); i++) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        bool extra = ch == '_' || ch == '-';
        if (!lower && !digit && !extra) {
            return false;
        }
    }
    return true;
}

int kindCode(const string &tok) {
    const char *kinds[4] = {"char", "prop", "scene", "fx"};
    for (int i = 0; i < 4; i++) {
        if (tok == kinds[i]) {
            return i;
        }
    }
    return -1;
}

int easeCode(const string &tok) {
    const char *eases[3] = {"linear", "easein", "easeout"};
    for (int i = 0; i < 3; i++) {
        if (tok == eases[i]) {
            return i;
        }
    }
    return -1;
}

long long truncDiv(long long num, long long den) {
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}
