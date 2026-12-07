#include "app.hpp"

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (cur.size() > 0) {
                out.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (cur.size() > 0) {
        out.push_back(cur);
    }
    return out;
}

bool isSpaceLine(const string &line) {
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t idx = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        idx = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    for (size_t k = idx; k < tok.size(); k += 1) {
        char ch = tok[k];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    long long value = 0;
    for (size_t k = idx; k < tok.size(); k += 1) {
        value = value * 10 + (long long)(tok[k] - '0');
    }
    if (tok[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool parseBounded(const string &tok, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parseIntStrict(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool validId(const string &tok) {
    if (tok.size() < 1 || tok.size() > 16) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    for (size_t k = 1; k < tok.size(); k += 1) {
        char ch = tok[k];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || digit) {
            continue;
        }
        return false;
    }
    return true;
}

bool parseVerdict(const string &tok, string &out) {
    string upper;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        upper.push_back(ch);
    }
    if (upper == "EXERGIC" || upper == "ENDERGIC" || upper == "NEUTRAL") {
        out = upper;
        return true;
    }
    return false;
}

bool parseKey(const string &tok, string &out) {
    string upper;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        upper.push_back(ch);
    }
    if (upper == "RATE" || upper == "YIELD" || upper == "ACTIVATION" || upper == "DELTA") {
        out = upper;
        return true;
    }
    return false;
}
