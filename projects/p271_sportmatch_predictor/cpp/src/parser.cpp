#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool is_id(const std::string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (!(low || up || dig || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty() || tok.size() > 9) {
        return false;
    }
    std::size_t idx = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        idx = 1;
    } else if (tok[0] == '+') {
        idx = 1;
    }
    if (idx >= tok.size()) {
        return false;
    }
    long long val = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        idx += 1;
    }
    out = neg ? -val : val;
    return true;
}

bool parse_nonneg(const std::string &tok, long long &out) {
    long long val = 0;
    if (!parse_int(tok, val)) {
        return false;
    }
    if (val < 0 || val > 1000000) {
        return false;
    }
    out = val;
    return true;
}

bool arg_count(const std::vector<std::string> &tokens, std::size_t want) {
    if (tokens.empty()) {
        return false;
    }
    return tokens.size() - 1 == want;
}

bool parse_status(const std::string &tok, std::string &out) {
    if (tok == "ALL" || tok == "PENDING" || tok == "EVALUATED") {
        out = tok;
        return true;
    }
    return false;
}
