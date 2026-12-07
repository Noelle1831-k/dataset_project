#include "app.hpp"

using namespace std;

namespace urb {

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur = "";
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool parse_int(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long val = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        val = val * 10 + (tok[i] - '0');
        if (val > 2000000000LL) {
            return false;
        }
    }
    if (tok[0] == '-') {
        val = -val;
    }
    out = static_cast<int>(val);
    return true;
}

bool parse_range(const string &tok, int lo, int hi, int &out) {
    int val = 0;
    if (!parse_int(tok, val)) {
        return false;
    }
    if (val < lo || val > hi) {
        return false;
    }
    out = val;
    return true;
}

bool valid_name(const string &tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

int clamp_int(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

}  // namespace urb
