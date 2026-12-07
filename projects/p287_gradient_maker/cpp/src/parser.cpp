#include "app.hpp"

using namespace std;

static bool is_blank_char(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

vector<string> split_tokens(const string &line) {
    vector<string> out;
    int i = 0;
    int n = (int)line.size();
    while (i < n) {
        while (i < n && is_blank_char(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        int start = i;
        while (i < n && !is_blank_char(line[i])) {
            i += 1;
        }
        out.push_back(line.substr((size_t)start, (size_t)(i - start)));
    }
    return out;
}

bool parse_int(const string &tok, int &value) {
    if (tok.empty() || tok.size() > 9) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        i = 1;
    }
    if (i == tok.size()) {
        return false;
    }
    int acc = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        i += 1;
    }
    value = neg ? -acc : acc;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const string &tok) {
    if (tok.size() < 1 || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool norm_hex(const string &tok, string &out) {
    if (tok.size() != 6) {
        return false;
    }
    string acc;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char up = tok[i];
        if (up >= 'a' && up <= 'z') {
            up = (char)(up - 32);
        }
        bool hex = (up >= '0' && up <= '9') || (up >= 'A' && up <= 'F');
        if (!hex) {
            return false;
        }
        acc.push_back(up);
    }
    out = acc;
    return true;
}

bool pick_option(const string &tok, initializer_list<const char *> opts, string &out) {
    for (const char *opt : opts) {
        if (tok == opt) {
            out = opt;
            return true;
        }
    }
    return false;
}
