#include "app.hpp"

using namespace std;

bool tokenize(const string &line, vector<string> &parts) {
    parts.clear();
    size_t pos = 0;
    while (pos < line.size()) {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            pos += 1;
            continue;
        }
        size_t start = pos;
        while (pos < line.size()) {
            char cur = line[pos];
            if (cur == ' ' || cur == '\t' || cur == '\r' || cur == '\n') {
                break;
            }
            pos += 1;
        }
        if (pos - start > 64) {
            return false;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    if (parts.size() > 6) {
        return false;
    }
    return true;
}

bool parseBounded(const string &token, ll low, ll high, ll &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        index = 1;
        if (token.size() == 1) {
            return false;
        }
    }
    if (token.size() - index > 12) {
        return false;
    }
    ll total = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        index += 1;
    }
    if (negative) {
        total = -total;
    }
    if (total < low || total > high) {
        return false;
    }
    out = total;
    return true;
}

bool parseIdent(const string &token, string &out) {
    if (token.empty() || token.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    out = token;
    return true;
}

bool arity(const vector<string> &args, size_t expected) {
    return args.size() == expected;
}
