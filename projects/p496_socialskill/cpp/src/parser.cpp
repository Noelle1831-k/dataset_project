#include "app.hpp"

const char *const SKILL_NAMES[SKILL_COUNT] = {"COMM", "EMPATHY", "LISTEN", "CONFLICT"};

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t idx = 0;
    while (idx < line.size()) {
        char ch = line[idx];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            idx += 1;
            continue;
        }
        std::string tok;
        while (idx < line.size()) {
            char cur = line[idx];
            if (cur == ' ' || cur == '\t' || cur == '\r' || cur == '\n') {
                break;
            }
            tok.push_back(cur);
            idx += 1;
        }
        tokens.push_back(tok);
    }
    return tokens;
}

bool is_ident(const std::string &tok) {
    if (tok.size() == 0 || static_cast<int>(tok.size()) > MAX_IDENT) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t idx = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        idx = 1;
    }
    if (idx == tok.size()) {
        return false;
    }
    long long value = 0;
    while (idx < tok.size()) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        idx += 1;
    }
    if (tok[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low || value > high) {
        return false;
    }
    return true;
}

int skill_index(const std::string &tok) {
    for (int i = 0; i < SKILL_COUNT; i++) {
        if (tok == SKILL_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

std::string skill_name(int idx) {
    if (idx < 0 || idx >= SKILL_COUNT) {
        return "?";
    }
    return SKILL_NAMES[idx];
}

std::string upper_cmd(const std::string &tok) {
    std::string out;
    for (size_t i = 0; i < tok.size(); i++) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back(static_cast<char>(ch - 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

bool has_args(const std::vector<std::string> &args, size_t need) {
    return args.size() == need;
}
