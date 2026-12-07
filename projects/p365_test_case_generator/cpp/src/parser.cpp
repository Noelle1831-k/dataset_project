#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        bool space = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f');
        if (space) {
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

bool parse_int(const std::string &tok, int &out) {
    if (tok.empty()) {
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
    for (size_t j = i; j < tok.size(); j++) {
        if (tok[j] < '0' || tok[j] > '9') {
            return false;
        }
        val = val * 10 + (tok[j] - '0');
        if (val > 2000000000LL) {
            return false;
        }
    }
    out = static_cast<int>(neg ? -val : val);
    return true;
}

int parse_kind(const std::string &tok) {
    static const char *names[4] = {"UNIT", "EDGE", "ERR", "PERF"};
    for (int i = 0; i < 4; i++) {
        if (tok == names[i]) {
            return i;
        }
    }
    return -1;
}

std::string kind_name(int idx) {
    static const char *names[4] = {"UNIT", "EDGE", "ERR", "PERF"};
    if (idx < 0 || idx >= 4) {
        return "?";
    }
    return names[idx];
}

bool valid_name(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > static_cast<size_t>(MAX_NAME)) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_vector(const std::vector<std::string> &tokens, int arity, std::vector<int> &out) {
    if (static_cast<int>(tokens.size()) != arity) {
        return false;
    }
    out.clear();
    for (size_t i = 0; i < tokens.size(); i++) {
        int v = 0;
        if (!parse_int(tokens[i], v)) {
            return false;
        }
        if (v < MIN_ARG || v > MAX_ARG) {
            return false;
        }
        out.push_back(v);
    }
    return true;
}

bool parse_range(const std::string &lo_tok, const std::string &hi_tok, int &lo_out, int &hi_out) {
    int lo = 0;
    int hi = 0;
    if (!parse_int(lo_tok, lo) || !parse_int(hi_tok, hi)) {
        return false;
    }
    if (lo < MIN_ARG || lo > MAX_ARG || hi < MIN_ARG || hi > MAX_ARG) {
        return false;
    }
    if (lo > hi) {
        return false;
    }
    lo_out = lo;
    hi_out = hi;
    return true;
}
