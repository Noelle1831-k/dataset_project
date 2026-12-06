#include "app.hpp"

#include <cctype>
#include <limits>
#include <sstream>

using namespace std;

vector<string> tokenize_line(const string& raw_line) {
    istringstream iss(raw_line);
    vector<string> tokens;
    string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

bool parse_pos_ll(const string& tok, ll& out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '+') {
        i = 1;
        if (i == tok.size()) {
            return false;
        }
    }
    ll acc = 0;
    const ll maxv = numeric_limits<ll>::max();
    for (; i < tok.size(); i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
        int d = tok[i] - '0';
        if (acc > (maxv - d) / 10) {
            return false;
        }
        acc = acc * 10 + d;
    }
    if (acc <= 0) {
        return false;
    }
    out = acc;
    return true;
}

bool parse_range_bounds(const string& tok_lo, const string& tok_hi, ll& lo, ll& hi) {
    if (!parse_pos_ll(tok_lo, lo)) {
        return false;
    }
    if (!parse_pos_ll(tok_hi, hi)) {
        return false;
    }
    if (lo > hi) {
        return false;
    }
    return true;
}
