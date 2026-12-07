#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> toks;
    size_t idx = 0;
    while (idx < line.size()) {
        char ch = line[idx];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            idx += 1;
            continue;
        }
        size_t start = idx;
        while (idx < line.size()) {
            char cur = line[idx];
            if (cur == ' ' || cur == '\t' || cur == '\r' || cur == '\n') {
                break;
            }
            idx += 1;
        }
        toks.push_back(line.substr(start, idx - start));
    }
    return toks;
}

bool parseInteger(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (size_t idx = start; idx < tok.size(); idx += 1) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_ABS) {
            return false;
        }
    }
    out = (int)(sign * value);
    return true;
}

bool parseDims(const vector<string> &toks, int &rows, int &cols) {
    if (toks.size() != 2) {
        return false;
    }
    if (!parseInteger(toks[0], rows)) {
        return false;
    }
    if (!parseInteger(toks[1], cols)) {
        return false;
    }
    return true;
}

bool parseCell(const vector<string> &toks, int &r, int &c) {
    if (toks.size() != 2) {
        return false;
    }
    if (!parseInteger(toks[0], r)) {
        return false;
    }
    if (!parseInteger(toks[1], c)) {
        return false;
    }
    return true;
}

bool parseValue(const vector<string> &toks, size_t index, int &out) {
    if (index >= toks.size()) {
        return false;
    }
    return parseInteger(toks[index], out);
}
