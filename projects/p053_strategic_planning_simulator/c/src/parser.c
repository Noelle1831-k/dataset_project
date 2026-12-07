#include "app.h"

int split_ws(char *line, char **tokens, int max) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            *p = '\0';
            p += 1;
            continue;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p += 1;
        }
    }
    return count;
}

int is_alpha_num(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (text[i] != '\0') {
        unsigned char ch = (unsigned char)text[i];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
        if (text[1] == '\0') {
            return 0;
        }
    }
    int i = pos;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    long long value = 0;
    i = pos;
    while (text[i] != '\0') {
        value = value * 10 + (long long)(text[i] - '0');
        i += 1;
    }
    *out = sign * value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int kind_ok(const char *kind) {
    if (strcmp(kind, "INF") == 0) {
        return 1;
    }
    if (strcmp(kind, "ARM") == 0) {
        return 1;
    }
    if (strcmp(kind, "AIR") == 0) {
        return 1;
    }
    if (strcmp(kind, "SEA") == 0) {
        return 1;
    }
    return 0;
}

void copy_str(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}
