#include "app.h"

#include <stdarg.h>

static int is_blank(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return 1;
    }
    if (ch == '\r' || ch == '\f' || ch == '\v') {
        return 1;
    }
    return 0;
}

void out_clear(char *out, size_t cap) {
    if (cap > 0) {
        out[0] = '\0';
    }
}

void out_line(char *out, size_t cap, const char *fmt, ...) {
    size_t used = strlen(out);
    if (used + 1 >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out + used, cap - used, fmt, args);
    va_end(args);
    used = strlen(out);
    if (used + 1 < cap) {
        out[used] = '\n';
        out[used + 1] = '\0';
    }
}

char *trim_line(char *text) {
    char *start = text;
    while (*start != '\0' && is_blank(*start)) {
        start += 1;
    }
    char *end = start + strlen(start);
    while (end > start && is_blank(end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return start;
}

int tokenize(char *line, char *toks[], int max_toks) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_toks) {
        while (*cursor != '\0' && is_blank(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        toks[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_blank(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *tok, int *value) {
    if (tok == NULL || *tok == '\0') {
        return 0;
    }
    const char *cursor = tok;
    int sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor += 1;
    } else if (*cursor == '+') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long acc = 0;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483647LL) {
            return 0;
        }
        cursor += 1;
    }
    *value = (int)(sign * acc);
    return 1;
}

int parse_range(const char *tok, int lo, int hi, int *value) {
    int parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return 0;
    }
    if (parsed < lo || parsed > hi) {
        return 0;
    }
    *value = parsed;
    return 1;
}
