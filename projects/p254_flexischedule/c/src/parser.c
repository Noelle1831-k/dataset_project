#include "app.h"

void lines_init(Lines *out) {
    out->count = 0;
}

void lines_addf(Lines *out, const char *fmt, ...) {
    if (out->count >= MAX_LINES) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out->text[out->count], MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    out->count += 1;
}

int split_args(const char *line, Args *out) {
    out->count = 0;
    int pos = 0;
    int len = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                out->items[out->count][len] = '\0';
                out->count += 1;
                len = 0;
                if (out->count >= MAX_TOKENS) {
                    return out->count;
                }
            }
        } else if (len < MAX_TOKEN_LEN - 1) {
            out->items[out->count][len] = ch;
            len += 1;
        }
        pos += 1;
    }
    if (len > 0 && out->count < MAX_TOKENS) {
        out->items[out->count][len] = '\0';
        out->count += 1;
    }
    return out->count;
}

void to_upper(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}

int is_int(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    int i = start;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int to_int(const char *text, int *out) {
    if (!is_int(text)) {
        return 0;
    }
    int sign = 1;
    int idx = 0;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    }
    long long acc = 0;
    while (text[idx] != '\0') {
        acc = acc * 10 + (text[idx] - '0');
        if (acc > 2147483647LL) {
            return 0;
        }
        idx += 1;
    }
    *out = (int)(acc * sign);
    return 1;
}

int parse_range(const char *text, int low, int high, int *out) {
    int val = 0;
    if (!to_int(text, &val)) {
        return 0;
    }
    if (val < low || val > high) {
        return 0;
    }
    *out = val;
    return 1;
}

int parse_positive(const char *text, int *out) {
    int val = 0;
    if (!to_int(text, &val)) {
        return 0;
    }
    if (val <= 0) {
        return 0;
    }
    *out = val;
    return 1;
}

int parse_flag(const char *text, int *out) {
    int val = 0;
    if (!to_int(text, &val)) {
        return 0;
    }
    if (val != 0 && val != 1) {
        return 0;
    }
    *out = val;
    return 1;
}

int valid_name(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            return 0;
        }
        i += 1;
    }
    return 1;
}
