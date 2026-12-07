/* Line tokenizing and strict integer/name validation for Sniper Squad. */

#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

void split_tokens(const char *line, Toks *out) {
    int pos = 0;
    int n = 0;
    out->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        int len = 0;
        while (line[pos] != '\0' && !is_space(line[pos])) {
            if (len < MAX_TOKLEN - 1) {
                out->items[n][len] = line[pos];
                len += 1;
            }
            pos += 1;
        }
        out->items[n][len] = '\0';
        n += 1;
        if (n > MAX_TOKS - 2) {
            out->count = 0;
            return;
        }
        out->count = n;
    }
}

bool parse_int(const char *text, int *value) {
    size_t len = strlen(text);
    if (len == 0 || len > 9) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (len - start == 0 || len - start > 8) {
        return false;
    }
    size_t i = start;
    while (i < len) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        i += 1;
    }
    if (text[start] == '0' && len - start > 1) {
        return false;
    }
    int parsed = 0;
    i = start;
    while (i < len) {
        parsed = parsed * 10 + (text[i] - '0');
        i += 1;
    }
    *value = sign * parsed;
    return true;
}

bool in_range(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool parse_name(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 16) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

void upper_word(const char *src, char *dst) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_TOKLEN - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}
