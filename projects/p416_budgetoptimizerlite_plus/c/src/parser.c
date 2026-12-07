#include <ctype.h>
#include <stdarg.h>
#include "app.h"

int split_ws(char *line, char *toks[], int cap) {
    int n = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= cap) {
            break;
        }
        toks[n] = p;
        n += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

int parse_ll(const char *tok, long long *out) {
    if (tok == NULL || *tok == '\0') {
        return 0;
    }
    int pos = 0;
    int neg = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        pos = 1;
    }
    if (tok[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (value > 900000000000000000LL) {
            value = 1000000000000000000LL;
        } else {
            value = value * 10 + (ch - '0');
        }
        pos += 1;
    }
    *out = neg ? -value : value;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 15) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int valid_category(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 24) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        if (!(isalnum(ch) || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int parse_kind(const char *tok, char *out) {
    if (strcmp(tok, "inc") == 0 || strcmp(tok, "exp") == 0) {
        strcpy(out, tok);
        return 1;
    }
    return 0;
}

int parse_amount(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_ll(tok, &value)) {
        return 0;
    }
    if (value < 1 || value > 100000000000LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_day(const char *tok, int *out) {
    long long value = 0;
    if (!parse_ll(tok, &value)) {
        return 0;
    }
    if (value < 1 || value > 366) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_limit(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_ll(tok, &value)) {
        return 0;
    }
    if (value < 0 || value > 100000000000LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_bound(const char *tok, long long *out) {
    long long value = 0;
    if (!parse_ll(tok, &value)) {
        return 0;
    }
    if (value < 0 || value > 1000000000000LL) {
        return 0;
    }
    *out = value;
    return 1;
}

void upper_str(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

void out_init(Out *o) {
    o->lines = NULL;
    o->count = 0;
    o->cap = 0;
}

int out_add(Out *o, const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (o->count >= o->cap) {
        int ncap = o->cap == 0 ? 8 : o->cap * 2;
        char **slot = (char **)realloc(o->lines, (size_t)ncap * sizeof(char *));
        if (slot == NULL) {
            return 0;
        }
        o->lines = slot;
        o->cap = ncap;
    }
    char *row = (char *)malloc(strlen(buf) + 1);
    if (row == NULL) {
        return 0;
    }
    strcpy(row, buf);
    o->lines[o->count] = row;
    o->count += 1;
    return 1;
}

void out_free(Out *o) {
    for (int i = 0; i < o->count; i += 1) {
        free(o->lines[i]);
    }
    free(o->lines);
    o->lines = NULL;
    o->count = 0;
    o->cap = 0;
}
