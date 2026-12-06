#include "app.hpp"

using namespace std;

static bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

vector<string> tokenize(const string &line) {
    vector<string> out;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isSpaceChar(line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isSpaceChar(line[i])) {
            i += 1;
        }
        out.push_back(line.substr(start, i - start));
    }
    return out;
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
    if (i >= tok.size()) {
        return false;
    }
    long long total = 0;
    while (i < tok.size()) {
        char c = tok[i];
        if (c < '0' || c > '9') {
            return false;
        }
        total = total * 10 + (c - '0');
        if (total > INT_LIMIT) {
            return false;
        }
        i += 1;
    }
    out = (int)(sign * total);
    return true;
}

bool isWord(const string &tok, size_t maxlen) {
    if (tok.empty() || tok.size() > maxlen) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char c = tok[i];
        bool alnum = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        if (!alnum && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

bool isMedium(const string &tok) {
    return tok == "LIT" || tok == "MUS" || tok == "ART" || tok == "FILM";
}

bool isStar(const string &tok) {
    return tok == "*";
}

bool validYear(int v) {
    return v >= 1000 && v <= 2100;
}

bool validScore(int v) {
    return v >= 0 && v <= 100;
}
