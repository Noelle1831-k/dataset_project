#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur = "";
    size_t i = 0;
    while (i < line.size()) {
        char ch = line[i];
        bool space = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n');
        if (space) {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
        i += 1;
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool is_comment(const vector<string> &tokens) {
    if (tokens.empty()) {
        return true;
    }
    return tokens[0][0] == '#';
}

bool is_name(const string &tok) {
    if (tok.empty() || (int)tok.size() > NAME_LIMIT) {
        return false;
    }
    char first = tok[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    for (size_t i = 1; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t idx = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        idx = 1;
    }
    string digits = tok.substr(idx);
    if (digits.empty() || digits.size() > 10) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < digits.size(); i += 1) {
        char ch = digits[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    value = value * sign;
    if (value > LIMIT || value < -LIMIT) {
        return false;
    }
    out = value;
    return true;
}

long long trunc_div(long long a, long long b) {
    if (b == 0) {
        return 0;
    }
    bool negative = (a < 0) != (b < 0);
    long long q = llabs(a) / llabs(b);
    if (negative && q != 0) {
        return -q;
    }
    return q;
}

string op_code(const string &tok) {
    string key = tok;
    for (size_t i = 0; i < key.size(); i += 1) {
        key[i] = (char)toupper((unsigned char)key[i]);
    }
    if (key == "ADD" || key == "SUB" || key == "MUL" || key == "DIV" ||
        key == "MOD" || key == "POW" || key == "PCT") {
        return key;
    }
    return "";
}

bool parse_bound(const string &tok, long long low, long long high, long long &out) {
    long long value = 0;
    if (!parse_integer(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}
