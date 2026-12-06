#include "app.hpp"

static bool is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return false;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        bool gap = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
        if (gap) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_uid(const string &tok) {
    if (tok.size() < 1 || tok.size() > static_cast<size_t>(ID_MAX_LEN)) {
        return false;
    }
    for (char ch : tok) {
        if (!(is_word_char(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool is_name(const string &tok) {
    if (tok.size() < 1 || tok.size() > static_cast<size_t>(LABEL_MAX_LEN)) {
        return false;
    }
    for (char ch : tok) {
        if (!(is_word_char(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

int skill_index(const string &tok) {
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        if (tok == SKILLS_NAMES[col]) {
            return col;
        }
    }
    return -1;
}

bool parse_int(const string &tok, long long &out) {
    size_t pos = 0;
    int sign = 1;
    if (pos < tok.size() && (tok[pos] == '-' || tok[pos] == '+')) {
        if (tok[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos >= tok.size()) {
        return false;
    }
    long long value = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value < 1000000000000LL) {
            value = value * 10 + (ch - '0');
        } else {
            value = 1000000000000LL;
        }
        pos += 1;
    }
    out = value * sign;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

const char *SKILLS_NAMES[SKILL_COUNT] = {"communication", "empathy", "listening"};
