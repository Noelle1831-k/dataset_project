// Tokenizing and integer parsing helpers for the layout engine.

#include "app.hpp"

#include <cctype>

using namespace std;

namespace app {

vector<string> tokenize(const string &line) {
    vector<string> out;
    string piece = "";
    size_t idx = 0;
    while (idx < line.size()) {
        char ch = line[idx];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!piece.empty()) {
                out.push_back(piece);
                piece.clear();
            }
        } else {
            piece.push_back(ch);
        }
        idx += 1;
    }
    if (!piece.empty()) {
        out.push_back(piece);
    }
    return out;
}

bool parse_int(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > MAXINT) {
            return false;
        }
        pos += 1;
    }
    out = sign * value;
    return true;
}

bool parse_args(const vector<string> &tokens, int lo, int hi, vector<long long> &out) {
    out.clear();
    int idx = lo;
    while (idx < hi) {
        long long value = 0;
        if (!parse_int(tokens[static_cast<size_t>(idx)], value)) {
            return false;
        }
        out.push_back(value);
        idx += 1;
    }
    return true;
}

bool in_range(long long value, long long lo, long long hi) {
    return value >= lo && value <= hi;
}

bool parse_id(const string &tok) {
    if (tok.size() < 1 || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

string validate_box(long long x, long long y, long long w, long long h, int cw, int ch) {
    if (w < 1 || h < 1) {
        return "RANGE";
    }
    if (x < 0 || y < 0) {
        return "BOUNDS";
    }
    if (x + w > static_cast<long long>(cw) || y + h > static_cast<long long>(ch)) {
        return "BOUNDS";
    }
    return "OK";
}

}
