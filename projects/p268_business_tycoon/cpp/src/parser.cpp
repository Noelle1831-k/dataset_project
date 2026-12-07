#include "app.hpp"

using namespace std;

vector<string> tokens(const string &line) {
    vector<string> out;
    string current;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return out;
}

bool toInt(const string &tok, ll &out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    ll sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    ll total = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > INT_LIMIT) {
            return false;
        }
        i += 1;
    }
    out = sign * total;
    return true;
}

ll argInt(const vector<string> &toks, size_t index) {
    if (index >= toks.size()) {
        throw Err("SYNTAX");
    }
    ll value = 0;
    if (!toInt(toks[index], value)) {
        throw Err("ARG");
    }
    return value;
}

void need(const vector<string> &toks, size_t count) {
    if (toks.size() != count) {
        throw Err("SYNTAX");
    }
}

ll inRange(ll value, ll lo, ll hi) {
    if (value < lo || value > hi) {
        throw Err("DOMAIN");
    }
    return value;
}

bool isWord(const string &tok, bool upper) {
    if (tok.empty() || tok.size() > 12) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool capital = ch >= 'A' && ch <= 'Z';
        if (ch == '_') {
            continue;
        }
        if (upper) {
            if (!digit && !capital) {
                return false;
            }
        } else if (!digit && !lower && !capital) {
            return false;
        }
    }
    return true;
}

string nameArg(const string &tok) {
    if (tok.size() > 24 || !isWord(tok, false)) {
        throw Err("ARG");
    }
    return tok;
}

string skuArg(const string &tok) {
    if (!isWord(tok, true)) {
        throw Err("ARG");
    }
    return tok;
}
