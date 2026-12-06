#include "app.h"

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int len = 0;
    int i = 0;
    char buf[TOKEN_MAX];
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (len > 0) {
                if (count < max_tokens) {
                    buf[len] = '\0';
                    strncpy(tokens[count], buf, TOKEN_MAX - 1);
                    tokens[count][TOKEN_MAX - 1] = '\0';
                    count += 1;
                }
                len = 0;
            }
        } else if (len < TOKEN_MAX - 1) {
            buf[len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0 && count < max_tokens) {
        buf[len] = '\0';
        strncpy(tokens[count], buf, TOKEN_MAX - 1);
        tokens[count][TOKEN_MAX - 1] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 4000000000LL) {
            return 0;
        }
        i += 1;
    }
    *out = (int)(sign * value);
    return 1;
}

int in_range(int value, int low, int high) {
    if (value < low) {
        return 0;
    }
    if (value > high) {
        return 0;
    }
    return 1;
}

void lower_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'A' && ch <= 'Z') {
            dst[i] = (char)(ch + 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

int is_lower_word(const char *tok, int max_len) {
    if (tok == NULL) {
        return 0;
    }
    int n = (int)strlen(tok);
    if (n < 1 || n > max_len) {
        return 0;
    }
    int i = 0;
    while (i < n) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            i += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_kind(const char *tok, char *out) {
    char low[TOKEN_MAX];
    lower_copy(tok, low, TOKEN_MAX);
    if (strcmp(low, "star") == 0 || strcmp(low, "planet") == 0 ||
        strcmp(low, "galaxy") == 0 || strcmp(low, "nebula") == 0) {
        strncpy(out, low, TOKEN_MAX - 1);
        out[TOKEN_MAX - 1] = '\0';
        return 1;
    }
    return 0;
}

int starts_with(const char *text, const char *prefix) {
    size_t n = strlen(prefix);
    if (n > strlen(text)) {
        return 0;
    }
    size_t i = 0;
    while (i < n) {
        if (text[i] != prefix[i]) {
            return 0;
        }
        i += 1;
    }
    return 1;
}
