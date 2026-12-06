#include "app.hpp"

const char *CATEGORIES[8] = {
    "politics",
    "sports",
    "entertainment",
    "technology",
    "business",
    "health",
    "science",
    "world",
};

bool tokenize(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::string cur;
    for (std::size_t idx = 0; idx < line.size(); idx += 1) {
        char ch = line[idx];
        bool space = (ch == ' ' || ch == '\t' || ch == '\r');
        if (ch == '\n' || ch == '\v' || ch == '\f') {
            space = true;
        }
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
    return !out.empty();
}

IntCheck classify_int(const std::string &tok, long long lo, long long hi, long long *out) {
    if (tok.empty()) {
        return IntCheck::Bad;
    }
    std::size_t pos = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        return IntCheck::Bad;
    }
    if (pos >= tok.size()) {
        return IntCheck::Bad;
    }
    if (tok.size() - pos > 12) {
        return IntCheck::Bad;
    }
    long long acc = 0;
    for (std::size_t idx = pos; idx < tok.size(); idx += 1) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return IntCheck::Bad;
        }
        acc = acc * 10 + (ch - '0');
    }
    acc = acc * sign;
    if (acc < lo || acc > hi) {
        return IntCheck::Range;
    }
    *out = acc;
    return IntCheck::Ok;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || tok.size() > ID_MAX) {
        return false;
    }
    for (std::size_t idx = 0; idx < tok.size(); idx += 1) {
        char ch = tok[idx];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (low || up || dig) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_topic(const std::string &tok) {
    if (tok.empty() || tok.size() > TOPIC_MAX) {
        return false;
    }
    for (std::size_t idx = 0; idx < tok.size(); idx += 1) {
        int code = static_cast<int>(tok[idx]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool valid_category(const std::string &tok) {
    for (int idx = 0; idx < 8; idx += 1) {
        if (tok == CATEGORIES[idx]) {
            return true;
        }
    }
    return false;
}

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    return num / den;
}
