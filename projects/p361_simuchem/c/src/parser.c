#include "app.h"

static bool is_sep(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

void parse_line(const char *line, Tokens *toks) {
    toks->count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_sep(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !is_sep(line[i])) {
            if (len < MAX_TOKEN_LEN - 1) {
                toks->items[toks->count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        toks->items[toks->count][len] = '\0';
        if (toks->count < MAX_TOKENS - 1) {
            toks->count += 1;
        }
    }
}

bool is_space_line(const char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (!is_sep(line[i])) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int_strict(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int idx = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        idx = 1;
        if (tok[1] == '\0') {
            return false;
        }
    }
    int k = idx;
    while (tok[k] != '\0') {
        if (tok[k] < '0' || tok[k] > '9') {
            return false;
        }
        k += 1;
    }
    long long value = 0;
    k = idx;
    while (tok[k] != '\0') {
        value = value * 10 + (long long)(tok[k] - '0');
        k += 1;
    }
    if (tok[0] == '-') {
        value = -value;
    }
    *out = value;
    return true;
}

bool parse_bounded(const char *tok, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int_strict(tok, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_id(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t n = strlen(tok);
    if (n < 1 || n > 16) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    size_t k = 1;
    while (k < n) {
        char ch = tok[k];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit) {
            return false;
        }
        k += 1;
    }
    return true;
}

static void upper_copy(const char *tok, char *out, size_t cap) {
    size_t k = 0;
    while (tok[k] != '\0' && k + 1 < cap) {
        char ch = tok[k];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[k] = ch;
        k += 1;
    }
    out[k] = '\0';
}

bool parse_verdict(const char *tok, char *out) {
    char upper[MAX_TOKEN_LEN];
    upper_copy(tok, upper, sizeof(upper));
    if (strcmp(upper, "EXERGIC") == 0 || strcmp(upper, "ENDERGIC") == 0 ||
        strcmp(upper, "NEUTRAL") == 0) {
        strcpy(out, upper);
        return true;
    }
    return false;
}

bool parse_key(const char *tok, char *out) {
    char upper[MAX_TOKEN_LEN];
    upper_copy(tok, upper, sizeof(upper));
    if (strcmp(upper, "RATE") == 0 || strcmp(upper, "YIELD") == 0 ||
        strcmp(upper, "ACTIVATION") == 0 || strcmp(upper, "DELTA") == 0) {
        strcpy(out, upper);
        return true;
    }
    return false;
}
