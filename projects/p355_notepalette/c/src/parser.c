#include "app.h"

static int is_space_char(char c) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
        return 1;
    }
    if (c == '\v' || c == '\f') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, Tokens *out) {
    out->count = 0;
    int len = (int)strlen(line);
    int pos = 0;
    while (pos < len) {
        while (pos < len && is_space_char(line[pos])) {
            pos += 1;
        }
        if (pos >= len) {
            break;
        }
        int start = pos;
        while (pos < len && !is_space_char(line[pos])) {
            pos += 1;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        int span = pos - start;
        if (span > TOKEN_LEN - 1) {
            span = TOKEN_LEN - 1;
        }
        memcpy(out->tok[out->count], line + start, (size_t)span);
        out->tok[out->count][span] = '\0';
        out->count += 1;
    }
    return out->count;
}

int parse_uint(const char *tok, int lo, int hi, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    long long acc = 0;
    int i = 0;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
        acc = acc * 10 + (tok[i] - '0');
        if (acc > 2000000000LL) {
            return 0;
        }
        i += 1;
    }
    if (acc < lo || acc > hi) {
        return 0;
    }
    *out = (int)acc;
    return 1;
}

int parse_hex(const char *tok, int *r, int *g, int *b) {
    if (tok == NULL || strlen(tok) != 7 || tok[0] != '#') {
        return 0;
    }
    int value = 0;
    int i = 1;
    while (i <= 6) {
        char c = tok[i];
        if (c == '\0') {
            return 0;
        }
        if (c >= 'a' && c <= 'f') {
            c = (char)(c - 'a' + 'A');
        }
        int digit = -1;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'A' && c <= 'F') {
            digit = c - 'A' + 10;
        } else {
            return 0;
        }
        value = value * 16 + digit;
        i += 1;
    }
    *r = (value >> 16) & 255;
    *g = (value >> 8) & 255;
    *b = value & 255;
    return 1;
}

int valid_name(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    int len = (int)strlen(tok);
    if (len < 1 || len > 20) {
        return 0;
    }
    int i = 0;
    while (i < len) {
        char c = tok[i];
        int letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        int digit = c >= '0' && c <= '9';
        if (letter || digit || c == '_' || c == '-') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_note(const char *tok, char *out) {
    if (tok == NULL) {
        return 0;
    }
    int len = (int)strlen(tok);
    if (len < 1 || len > 24) {
        return 0;
    }
    if (len == 1 && tok[0] == '-') {
        out[0] = '\0';
        return 1;
    }
    int i = 0;
    while (i < len) {
        if (is_space_char(tok[i])) {
            return 0;
        }
        i += 1;
    }
    snprintf(out, NOTE_LEN, "%s", tok);
    return 1;
}

int parse_category(const char *tok, char *out) {
    if (tok == NULL) {
        return 0;
    }
    if (strcmp(tok, "warm") == 0 || strcmp(tok, "cool") == 0 ||
        strcmp(tok, "pastel") == 0 || strcmp(tok, "neutral") == 0) {
        snprintf(out, CAT_LEN, "%s", tok);
        return 1;
    }
    return 0;
}

int arity(const Tokens *t, int low, int high) {
    int args = t->count - 1;
    return args >= low && args <= high;
}

void upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char c = src[i];
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        dst[i] = c;
        i += 1;
    }
    dst[i] = '\0';
}
