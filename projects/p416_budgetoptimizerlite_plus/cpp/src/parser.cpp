#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> toks;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i > start) {
            toks.push_back(line.substr(start, i - start));
        }
    }
    return toks;
}

bool parseInt(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    bool neg = false;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        pos = 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (size_t k = pos; k < tok.size(); k += 1) {
        char ch = tok[k];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 900000000000000000LL) {
            value = 1000000000000000000LL;
        } else {
            value = value * 10 + (ch - '0');
        }
    }
    out = neg ? -value : value;
    return true;
}

bool validId(const string &text) {
    if (text.empty() || text.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool validCategory(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (!(isalnum((unsigned char)ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parseKind(const string &tok, string &out) {
    if (tok == "inc" || tok == "exp") {
        out = tok;
        return true;
    }
    return false;
}

bool parseAmount(const string &tok, long long &out) {
    long long value = 0;
    if (!parseInt(tok, value)) {
        return false;
    }
    if (value < 1 || value > 100000000000LL) {
        return false;
    }
    out = value;
    return true;
}

bool parseDay(const string &tok, int &out) {
    long long value = 0;
    if (!parseInt(tok, value)) {
        return false;
    }
    if (value < 1 || value > 366) {
        return false;
    }
    out = (int)value;
    return true;
}

bool parseLimit(const string &tok, long long &out) {
    long long value = 0;
    if (!parseInt(tok, value)) {
        return false;
    }
    if (value < 0 || value > 100000000000LL) {
        return false;
    }
    out = value;
    return true;
}

bool parseBound(const string &tok, long long &out) {
    long long value = 0;
    if (!parseInt(tok, value)) {
        return false;
    }
    if (value < 0 || value > 1000000000000LL) {
        return false;
    }
    out = value;
    return true;
}
