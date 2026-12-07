#include "app.h"

int split_tokens(const char *line, char toks[][MAX_TOK], int max) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            i += 1;
            continue;
        }
        size_t start = i;
        while (i < len) {
            ch = line[i];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            i += 1;
        }
        size_t span = i - start;
        if (span >= MAX_TOK) {
            span = MAX_TOK - 1;
        }
        if (count >= max) {
            return -1;
        }
        memcpy(toks[count], line + start, span);
        toks[count][span] = '\0';
        count += 1;
    }
    if (count > MAX_TOKENS) {
        return -1;
    }
    return count;
}

bool valid_id(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 12) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || upper || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_text(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 64) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char ch = (unsigned char)tok[i];
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}

bool parse_bounded(const char *tok, int lo, int hi, int *value) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 10) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    if (start >= len) {
        return false;
    }
    long long acc = 0;
    int digits = 0;
    for (size_t i = start; i < len; i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (digits >= 9) {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        digits += 1;
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < (long long)lo || acc > (long long)hi) {
        return false;
    }
    *value = (int)acc;
    return true;
}

bool parse_prio(const char *tok, int *value) {
    return parse_bounded(tok, 1, 5, value);
}

bool parse_rank(const char *tok, int *value) {
    return parse_bounded(tok, 1, 100, value);
}

void lower_ascii(char *dst, size_t cap, const char *src) {
    size_t i = 0;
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

bool contains(const char *haystack, const char *needle) {
    char h[MAX_BODY];
    char n[MAX_BODY];
    lower_ascii(h, sizeof(h), haystack);
    lower_ascii(n, sizeof(n), needle);
    size_t hlen = strlen(h);
    size_t nlen = strlen(n);
    if (nlen == 0) {
        return true;
    }
    if (nlen > hlen) {
        return false;
    }
    size_t limit = hlen - nlen;
    size_t i = 0;
    while (i <= limit) {
        if (strncmp(h + i, n, nlen) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}
