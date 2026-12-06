#include "app.hpp"

#include <cctype>
#include <cstdlib>

static const std::size_t ID_MAX = 24;

std::vector<std::string> tokens_split(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

bool ident_ok(const std::string &tok) {
    if (tok.empty() || tok.size() > ID_MAX) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool int_parse(const std::string &tok, ll &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t pos = 0;
    ll sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    std::size_t digits = tok.size() - pos;
    if (digits == 0 || digits > 9) {
        return false;
    }
    if (tok[pos] == '0' && digits > 1) {
        return false;
    }
    ll value = 0;
    for (std::size_t i = pos; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = sign * value;
    return true;
}

bool uint_parse(const std::string &tok, ll low, ll high, ll &out) {
    ll value = 0;
    if (!int_parse(tok, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}
