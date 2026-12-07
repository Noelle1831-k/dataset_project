#include "app.h"

static int is_sep(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static int is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int len = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (is_sep(ch)) {
            if (len > 0 && count < max_tokens) {
                tokens[count][len] = '\0';
                count += 1;
            }
            len = 0;
        } else if (count < max_tokens && len < TOKEN_MAX - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0 && count < max_tokens) {
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    int i = 0;
    int neg = 0;
    long long val = 0;
    if (tok[0] == '\0' || strlen(tok) > 12) {
        return 0;
    }
    if (tok[0] == '-') {
        neg = 1;
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        if (!is_digit(tok[i])) {
            return 0;
        }
        val = val * 10 + (tok[i] - '0');
        if (val > INT_LIMIT) {
            return 0;
        }
        i += 1;
    }
    *out = neg ? -val : val;
    return 1;
}

int parse_duel(const char *tok, int count, int *out) {
    const char *body = tok;
    long long idx = 0;
    if (tok[0] == '\0' || strlen(tok) > 12) {
        return 0;
    }
    if (tok[0] == 'd') {
        body = tok + 1;
        if (body[0] == '\0' || body[0] == '-') {
            return 0;
        }
    }
    if (!parse_int(body, &idx)) {
        return 0;
    }
    if (idx < 0 || idx >= count) {
        return 0;
    }
    *out = (int)idx;
    return 1;
}

int parse_stance(const char *tok) {
    int i = 0;
    while (i < 4) {
        if (strcmp(STANCE_NAMES[i], tok) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int valid_id(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > 16) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!alpha && !digit) {
            return 0;
        }
    }
    return 1;
}
