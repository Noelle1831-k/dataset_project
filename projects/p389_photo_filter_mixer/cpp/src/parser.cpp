#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool parse_int(const std::string &tok, int lo, int hi, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t pos = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long val = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > 4000000000LL) {
            return false;
        }
        pos += 1;
    }
    if (neg) {
        val = -val;
    }
    if (val < lo || val > hi) {
        return false;
    }
    out = (int)val;
    return true;
}

bool parse_ident(const std::string &tok, std::string &out) {
    if (tok.empty() || tok.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    out = tok;
    return true;
}

bool parse_ints(const std::vector<std::string> &toks, int lo, int hi, std::vector<int> &out) {
    out.clear();
    for (size_t i = 0; i < toks.size(); i += 1) {
        int v = 0;
        if (!parse_int(toks[i], lo, hi, v)) {
            return false;
        }
        out.push_back(v);
    }
    return true;
}
