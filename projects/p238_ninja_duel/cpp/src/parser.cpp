#include "app.hpp"

namespace duel {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string cur;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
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

bool parse_int(const std::string &tok, long long *out) {
    if (tok.empty() || tok.size() > 12) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long val = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > INT_LIMIT) {
            return false;
        }
        i += 1;
    }
    *out = neg ? -val : val;
    return true;
}

bool parse_duel(const std::string &tok, int count, int *out) {
    if (tok.empty() || tok.size() > 12) {
        return false;
    }
    std::string body = tok;
    if (tok[0] == 'd') {
        body = tok.substr(1);
        if (body.empty() || body[0] == '-') {
            return false;
        }
    }
    long long idx = 0;
    if (!parse_int(body, &idx)) {
        return false;
    }
    if (idx < 0 || idx >= count) {
        return false;
    }
    *out = (int)idx;
    return true;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9');
        if (!ok) {
            return false;
        }
    }
    return true;
}

std::string upper_cmd(const std::string &tok) {
    std::string out;
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - 'a' + 'A';
        }
        out.push_back(ch);
    }
    return out;
}

}
