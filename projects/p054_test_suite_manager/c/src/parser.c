#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return 1;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int split_line(const char *line, char (*tokens)[TOKEN_LEN], int max_tokens) {
    int count = 0;
    int len = 0;
    int idx = 0;
    if (line == NULL) {
        return 0;
    }
    while (line[idx] != '\0') {
        char ch = line[idx];
        if (is_space_char(ch)) {
            if (len > 0) {
                tokens[count][len] = '\0';
                count += 1;
                len = 0;
                if (count >= max_tokens) {
                    break;
                }
            }
            idx += 1;
            continue;
        }
        if (len < TOKEN_LEN - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
        idx += 1;
    }
    if (len > 0 && count < max_tokens) {
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_uint(const char *tok, long long *out) {
    size_t len = 0;
    size_t idx = 0;
    long long value = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > 12) {
        return 0;
    }
    for (idx = 0; idx < len; ++idx) {
        if (tok[idx] < '0' || tok[idx] > '9') {
            return 0;
        }
    }
    if (len > 1 && tok[0] == '0') {
        return 0;
    }
    for (idx = 0; idx < len; ++idx) {
        value = value * 10 + (long long)(tok[idx] - '0');
    }
    if (value > INT_LIMIT) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_range(const char *tok, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_uint(tok, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *tok) {
    size_t len = 0;
    size_t idx = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > MAX_ID_LEN) {
        return 0;
    }
    for (idx = 0; idx < len; ++idx) {
        char ch = tok[idx];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

void command_name(const char *tok, char *out) {
    size_t idx = 0;
    if (tok == NULL || out == NULL) {
        return;
    }
    while (tok[idx] != '\0' && idx < TOKEN_LEN - 1) {
        char ch = tok[idx];
        if (ch >= 'a' && ch <= 'z') {
            out[idx] = (char)(ch - 'a' + 'A');
        } else {
            out[idx] = ch;
        }
        idx += 1;
    }
    out[idx] = '\0';
}
