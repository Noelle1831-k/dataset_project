#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) {
            i++;
        }
        if (i >= line.size()) {
            break;
        }
        string token;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            token.push_back(line[i]);
            i++;
        }
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (tok.size() == start) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    size_t i = start;
    while (i < tok.size()) {
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
        i++;
    }
    out = tok[0] == '-' ? -value : value;
    return true;
}

bool parseBounded(const string &tok, long long lo, long long hi, long long &out) {
    long long value = 0;
    if (!parseInteger(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool isIdent(const string &tok) {
    if (tok.size() == 0 || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parseKind(const string &tok, string &out) {
    string upper;
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            upper.push_back(static_cast<char>(ch - 'a' + 'A'));
        } else {
            upper.push_back(ch);
        }
    }
    if (upper == "SHAPE" || upper == "IMAGE" || upper == "ICON" || upper == "NOTE") {
        out = upper;
        return true;
    }
    return false;
}

int areaOf(const Element &elem) {
    return elem.w * elem.h;
}

long long squaredDistance(int ax, int ay, int aw, int ah,
                          int bx, int by, int bw, int bh) {
    long long dx = static_cast<long long>(bx) * 2 + bw - (static_cast<long long>(ax) * 2 + aw);
    long long dy = static_cast<long long>(by) * 2 + bh - (static_cast<long long>(ay) * 2 + ah);
    return (dx * dx + dy * dy) / 4;
}

bool insideBox(const Element &elem, int bx, int by, int bw, int bh) {
    if (elem.x < bx || elem.y < by) {
        return false;
    }
    if (elem.x + elem.w > bx + bw) {
        return false;
    }
    if (elem.y + elem.h > by + bh) {
        return false;
    }
    return true;
}

bool containsRect(int x, int y, int w, int h, int px, int py, int pw, int ph) {
    if (px < x || py < y) {
        return false;
    }
    if (px + pw > x + w) {
        return false;
    }
    if (py + ph > y + h) {
        return false;
    }
    return true;
}
