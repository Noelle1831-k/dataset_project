#include "app.h"

void copy_text(char *dst, size_t cap, const char *src) {
    size_t len = 0;
    while (src[len] != '\0' && len + 1 < cap) {
        dst[len] = src[len];
        len += 1;
    }
    dst[len] = '\0';
}

static int is_blank(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

static int is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return ch == '_' || ch == '-';
}

void tokenize_line(const char *line, Tokens *out) {
    out->argc = 0;
    size_t len = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        char ch = *cursor;
        if (is_blank(ch)) {
            if (len > 0 && out->argc < TOK_MAX) {
                out->argv[out->argc][len] = '\0';
                out->argc += 1;
                len = 0;
            }
            len = 0;
        } else if (out->argc < TOK_MAX) {
            if (len + 1 < TOK_CAP) {
                out->argv[out->argc][len] = ch;
                len += 1;
            }
        }
        cursor += 1;
    }
    if (len > 0 && out->argc < TOK_MAX) {
        out->argv[out->argc][len] = '\0';
        out->argc += 1;
    }
}

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 10000000000LL) {
            return 0;
        }
        pos += 1;
    }
    value *= sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int is_name(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 32) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        if (!is_word_char(text[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int date_parts_ok(int value) {
    int month = (value / 100) % 100;
    int day = value % 100;
    if (month < 1 || month > 12) {
        return 0;
    }
    if (day < 1 || day > 31) {
        return 0;
    }
    return 1;
}
