#include "app.h"

static const char *const STYLES[] = {"artistic", "classic", "modern"};
static const char *const EFFECTS[] = {"glow", "none", "shadow", "vignette"};
static const char *const SORTS[] = {"area", "border", "id", "x", "y"};

void tokenize(const char *line, TokenList *out) {
    int n = 0;
    int len = 0;
    char cur[TOKEN_LEN];
    int i = 0;
    cur[0] = '\0';
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v') {
            if (len > 0 && n < MAX_TOKENS) {
                cur[len] = '\0';
                strcpy(out->tok[n], cur);
                n += 1;
                len = 0;
                cur[0] = '\0';
            }
        } else if (len < TOKEN_LEN - 1) {
            cur[len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0 && n < MAX_TOKENS) {
        cur[len] = '\0';
        strcpy(out->tok[n], cur);
        n += 1;
    }
    out->n = n;
}

int parse_int(const char *text, int *value) {
    long long acc = 0;
    int start = 0;
    int i = 0;
    *value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    while (text[i] != '\0') {
        if (i >= start) {
            if (text[i] < '0' || text[i] > '9') {
                return 0;
            }
            acc = acc * 10 + (text[i] - '0');
            if (acc > 1000000000LL) {
                return 0;
            }
        }
        i += 1;
    }
    if (text[0] == '-') {
        acc = -acc;
    }
    *value = (int)acc;
    return 1;
}

int parse_uint(const char *text, int *value) {
    if (!parse_int(text, value)) {
        return 0;
    }
    if (*value < 0) {
        return 0;
    }
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int is_name(const char *text, int limit) {
    int len = (int)strlen(text);
    int i = 0;
    if (len == 0 || len > limit) {
        return 0;
    }
    while (text[i] != '\0') {
        if (text[i] < 'a' || text[i] > 'z') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int in_set(const char *text, const char *const *allowed, int count) {
    int i = 0;
    while (i < count) {
        if (strcmp(allowed[i], text) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int valid_style(const char *text) {
    return in_set(text, STYLES, 3);
}

int valid_effect(const char *text) {
    return in_set(text, EFFECTS, 4);
}

int valid_sort(const char *text) {
    return in_set(text, SORTS, 5);
}
