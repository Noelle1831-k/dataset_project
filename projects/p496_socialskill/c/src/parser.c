#include "app.h"

#include <limits.h>

const char *const SKILL_NAMES[SKILL_COUNT] = {"COMM", "EMPATHY", "LISTEN", "CONFLICT"};

static bool is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t idx = 0;
    size_t len = strlen(line);
    while (idx < len) {
        if (is_blank(line[idx])) {
            idx += 1;
            continue;
        }
        size_t start = idx;
        size_t span = 0;
        while (idx < len && !is_blank(line[idx])) {
            idx += 1;
            span += 1;
        }
        if (count < max_tokens) {
            size_t copy = span;
            if (copy >= MAX_TOKEN) {
                copy = MAX_TOKEN - 1;
            }
            memcpy(tokens[count], line + start, copy);
            tokens[count][copy] = '\0';
            count += 1;
        }
    }
    return count;
}

bool is_ident(const char *tok) {
    size_t len = strlen(tok);
    if (len == 0 || len > MAX_IDENT) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_int(const char *tok, long long *out) {
    size_t len = strlen(tok);
    if (len == 0) {
        return false;
    }
    size_t idx = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        idx = 1;
    }
    if (idx == len) {
        return false;
    }
    long long value = 0;
    while (idx < len) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
        idx += 1;
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low || value > high) {
        return false;
    }
    return true;
}

int skill_index(const char *tok) {
    for (int i = 0; i < SKILL_COUNT; i++) {
        if (strcmp(tok, SKILL_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *skill_name(int idx) {
    if (idx < 0 || idx >= SKILL_COUNT) {
        return "?";
    }
    return SKILL_NAMES[idx];
}

bool cmd_is(const char *tok, const char *upper) {
    size_t len = strlen(tok);
    if (len != strlen(upper)) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        if (ch != upper[i]) {
            return false;
        }
    }
    return true;
}

void copy_text(char *dst, const char *src, size_t width) {
    size_t len = strlen(src);
    if (len >= width) {
        len = width - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}
