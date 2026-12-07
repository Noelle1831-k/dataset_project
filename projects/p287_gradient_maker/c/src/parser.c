#include "app.h"

static int is_blank_char(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

int split_tokens(char *line, char **toks, int max_toks) {
    int n = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_blank_char(line[i])) {
            line[i] = '\0';
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (n >= max_toks) {
            break;
        }
        toks[n] = &line[i];
        n += 1;
        while (line[i] != '\0' && !is_blank_char(line[i])) {
            i += 1;
        }
        if (line[i] != '\0') {
            line[i] = '\0';
            i += 1;
        }
    }
    return n;
}

int parse_int(const char *tok, int *value) {
    int i = 0;
    int neg = 0;
    int acc = 0;
    int len = (int)strlen(tok);
    if (len < 1 || len > 9) {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        i = 1;
    }
    if (i == len) {
        return 0;
    }
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        i += 1;
    }
    *value = neg ? -acc : acc;
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_id(const char *tok) {
    int len = (int)strlen(tok);
    int i;
    if (len < 1 || len > ID_MAX) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        int alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alnum && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int norm_hex(const char *tok, char *out) {
    int i;
    if ((int)strlen(tok) != 6) {
        return 0;
    }
    for (i = 0; i < 6; i += 1) {
        char up = tok[i];
        int hex;
        if (up >= 'a' && up <= 'z') {
            up = (char)(up - 32);
        }
        hex = (up >= '0' && up <= '9') || (up >= 'A' && up <= 'F');
        if (!hex) {
            return 0;
        }
        out[i] = up;
    }
    out[6] = '\0';
    return 1;
}

int pick_option(const char *tok, const char *const *opts, int nopts) {
    int i;
    for (i = 0; i < nopts; i += 1) {
        if (strcmp(tok, opts[i]) == 0) {
            return i;
        }
    }
    return -1;
}
