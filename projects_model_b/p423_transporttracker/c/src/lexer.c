#include "common.h"

static int lex_word_char(char ch) {
    int lower = (ch >= 'a' && ch <= 'z');
    int upper = (ch >= 'A' && ch <= 'Z');
    int digit = (ch >= '0' && ch <= '9');
    return lower || upper || digit || ch == '-' || ch == '_';
}

StatusCode lex_split(const char *line, char (*tokens)[LEX_TOKEN_MAX], int *count) {
    int n = 0;
    size_t len = 0;
    const char *p = line;
    for (;; p++) {
        char ch = *p;
        int separator = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\0');
        if (separator) {
            if (len > 0) {
                if (n >= LEX_MAX_TOKENS) {
                    return ST_SYNTAX;
                }
                tokens[n][len] = '\0';
                n++;
                len = 0;
            }
            if (ch == '\0') {
                break;
            }
        } else {
            if (len + 1 >= LEX_TOKEN_MAX) {
                return ST_SYNTAX;
            }
            tokens[n][len] = ch;
            len++;
        }
    }
    *count = n;
    return ST_OK;
}

int lex_is_int(const char *token) {
    const char *digits = token;
    if (*digits == '+' || *digits == '-') {
        digits++;
    }
    if (*digits == '\0') {
        return 0;
    }
    while (*digits != '\0') {
        if (*digits < '0' || *digits > '9') {
            return 0;
        }
        digits++;
    }
    return 1;
}

StatusCode lex_parse_int(const char *token, int64_t lo, int64_t hi, int64_t *out) {
    if (!lex_is_int(token)) {
        return ST_BAD_ARG;
    }
    const char *digits = token + ((token[0] == '+' || token[0] == '-') ? 1 : 0);
    if (strlen(digits) > 12) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    while (*digits != '\0') {
        value = value * 10 + (int64_t)(*digits - '0');
        digits++;
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < lo || value > hi) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_word(const char *token, size_t lo_len, size_t hi_len,
                          char *out, size_t cap) {
    size_t len = strlen(token);
    if (len < lo_len || len > hi_len) {
        return ST_BAD_ARG;
    }
    size_t i;
    for (i = 0; i < len; i++) {
        if (!lex_word_char(token[i])) {
            return ST_BAD_ARG;
        }
    }
    dom_copy(out, cap, token);
    return ST_OK;
}

StatusCode lex_parse_pairs(char (*tokens)[LEX_TOKEN_MAX], int argc,
                           const char **allowed, int allowed_count,
                           int min_pairs, int max_pairs,
                           char keys[][LEX_TOKEN_MAX], char vals[][LEX_TOKEN_MAX],
                           int *pair_count) {
    if (argc < min_pairs || argc > max_pairs) {
        return ST_SYNTAX;
    }
    int n = 0;
    int i;
    for (i = 0; i < argc; i++) {
        const char *token = tokens[i];
        const char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if (*(eq + 1) == '\0') {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(eq - token);
        char key[LEX_TOKEN_MAX];
        int known = 0;
        int k;
        size_t j;
        if (key_len >= LEX_TOKEN_MAX) {
            return ST_SYNTAX;
        }
        for (j = 0; j < key_len; j++) {
            key[j] = token[j];
        }
        key[key_len] = '\0';
        for (k = 0; k < allowed_count; k++) {
            if (strcmp(allowed[k], key) == 0) {
                known = 1;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
        for (k = 0; k < n; k++) {
            if (strcmp(keys[k], key) == 0) {
                return ST_SYNTAX;
            }
        }
        dom_copy(keys[n], LEX_TOKEN_MAX, key);
        dom_copy(vals[n], LEX_TOKEN_MAX, eq + 1);
        n++;
    }
    *pair_count = n;
    return ST_OK;
}
