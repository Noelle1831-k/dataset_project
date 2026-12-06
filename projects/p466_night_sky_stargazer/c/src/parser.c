#include "app.h"

#include <ctype.h>

#define SK_PARSE_LIMIT 1000000000000000LL

void copy_text(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

int tok_split(char *line, char **tokens, int max) {
    int n = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p) != 0) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= max) {
            break;
        }
        tokens[n] = p;
        n += 1;
        while (*p != '\0' && isspace((unsigned char)*p) == 0) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

int valid_token(const char *text, int limit) {
    int len = 0;
    if (text == NULL) {
        return 0;
    }
    while (text[len] != '\0') {
        char ch = text[len];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return 0;
        }
        len += 1;
    }
    if (len < 1 || len > limit) {
        return 0;
    }
    return 1;
}

int parse_int_strict(const char *text, long long *out) {
    long long value = 0;
    long long sign = 1;
    int i = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        i = 1;
    }
    if (text[i] == '\0') {
        return 0;
    }
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (value > (SK_PARSE_LIMIT - (long long)(ch - '0')) / 10) {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        i += 1;
    }
    *out = sign * value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    int ok = value >= low && value <= high;
    return ok;
}
