#include "app.h"

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int pos = 0;
    int active = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (active) {
                tokens[count][pos] = '\0';
                count += 1;
                pos = 0;
                active = 0;
                if (count >= max_tokens) {
                    break;
                }
            }
        } else {
            if (pos < TOKEN_MAX - 1) {
                tokens[count][pos] = ch;
                pos += 1;
            }
            active = 1;
        }
        i += 1;
    }
    if (active && count < max_tokens) {
        tokens[count][pos] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int start = 0;
    int negative = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        negative = (tok[0] == '-');
        start = 1;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    long long value = 0;
    for (int i = start; tok[i] != '\0'; i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return 0;
        }
    }
    if (negative) {
        *out = -value;
    } else {
        *out = value;
    }
    return 1;
}

int parse_bounded(const char *tok, int lo, int hi, int *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return 0;
    }
    if (value < (long long)lo || value > (long long)hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int is_id(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 32) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char ch = (unsigned char)tok[i];
        if (ch < 33 || ch > 126) {
            return 0;
        }
    }
    return 1;
}
