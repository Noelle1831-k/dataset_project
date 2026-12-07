#include "app.h"

int tokenize(const char *line, char *tokens[], char *scratch, int max_tokens) {
    int count = 0;
    int wp = 0;
    int in_token = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (in_token) {
                scratch[wp] = '\0';
                wp += 1;
                in_token = 0;
            }
        } else {
            if (!in_token) {
                if (count >= max_tokens) {
                    return count;
                }
                tokens[count] = scratch + wp;
                count += 1;
                in_token = 1;
            }
            scratch[wp] = ch;
            wp += 1;
        }
        i += 1;
    }
    if (in_token) {
        scratch[wp] = '\0';
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int pos = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        pos = 1;
    }
    if (tok[pos] == '\0') {
        return false;
    }
    long long val = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > 2000000000LL) {
            return false;
        }
        pos += 1;
    }
    if (tok[0] == '-') {
        val = -val;
    }
    *out = (int)val;
    return true;
}

bool parse_range(const char *tok, int lo, int hi, int *out) {
    int val = 0;
    if (!parse_int(tok, &val)) {
        return false;
    }
    if (val < lo || val > hi) {
        return false;
    }
    *out = val;
    return true;
}

bool valid_name(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    int len = (int)strlen(tok);
    if (len < 1 || len > 24) {
        return false;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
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
