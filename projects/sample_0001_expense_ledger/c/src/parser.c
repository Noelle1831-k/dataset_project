#include "app.h"

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
        }
        count += 1;
        while (*p && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    return count;
}

bool parse_pos_int64(const char *tok, int64_t *out) {
    if (!tok || !tok[0]) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '+') {
        i = 1;
        if (!tok[i]) {
            return false;
        }
    }
    int64_t acc = 0;
    for (; tok[i]; i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
        int d = tok[i] - '0';
        if (acc > (INT64_MAX - d) / 10) {
            return false;
        }
        acc = acc * 10 + d;
    }
    if (acc <= 0) {
        return false;
    }
    *out = acc;
    return true;
}

bool parse_range_bounds(const char *tok_lo, const char *tok_hi, int64_t *lo, int64_t *hi) {
    if (!parse_pos_int64(tok_lo, lo)) {
        return false;
    }
    if (!parse_pos_int64(tok_hi, hi)) {
        return false;
    }
    if (*lo > *hi) {
        return false;
    }
    return true;
}
