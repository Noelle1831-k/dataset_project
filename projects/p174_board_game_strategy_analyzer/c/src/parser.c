#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int len = 0;
    int index = 0;
    while (1) {
        char ch = line[index];
        bool is_end = ch == '\0' || ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (is_end) {
            if (len > 0) {
                if (count < max_tokens) {
                    tokens[count][len] = '\0';
                    count += 1;
                }
                len = 0;
            }
            if (ch == '\0') {
                break;
            }
        } else if (count < max_tokens && len < TOKEN_MAX - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
        index += 1;
    }
    return count;
}

int parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int index = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        index = 1;
    }
    if (tok[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[index] != '\0') {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return 0;
        }
        index += 1;
    }
    *out = (int)(negative ? -value : value);
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_name(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    int len = (int)strlen(tok);
    if (len == 0 || len > NAME_MAX) {
        return 0;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

void upper_copy(const char *src, char *dst, int cap) {
    int i = 0;
    if (cap <= 0) {
        return;
    }
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

void out_push(Output *out, const char *text) {
    if (out->count >= MAX_OUT) {
        return;
    }
    int cap = OUT_LEN - 1;
    int i = 0;
    while (text[i] != '\0' && i < cap) {
        out->lines[out->count][i] = text[i];
        i += 1;
    }
    out->lines[out->count][i] = '\0';
    out->count += 1;
}
