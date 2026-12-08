#include "common.h"

void err_set(Err *err, const char *code) {
    if (err != NULL) {
        snprintf(err->code, sizeof(err->code), "%s", code);
    }
}

bool err_failed(const Err *err) {
    return err != NULL && err->code[0] != '\0';
}

const Pair *pairs_find(const Pairs *pairs, const char *key) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->rows[i].key, key) == 0) {
            return &pairs->rows[i];
        }
    }
    return NULL;
}

bool lex_tokenize(const char *line, char tokens[][TOKEN_CAP], int *count, Err *err) {
    const char *cursor = line;
    int used = 0;
    while (*cursor != '\0') {
        size_t length;
        const char *start;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        length = (size_t)(cursor - start);
        if (used >= MAX_TOKENS || length == 0 || length >= TOKEN_CAP) {
            err_set(err, "ERR SYNTAX");
            return false;
        }
        memcpy(tokens[used], start, length);
        tokens[used][length] = '\0';
        ++used;
    }
    *count = used;
    return true;
}

bool lex_parse_pairs(char tokens[][TOKEN_CAP], int count, Pairs *pairs, Err *err) {
    int i;
    pairs->n = 0;
    for (i = 0; i < count; ++i) {
        const char *token = tokens[i];
        const char *at = strchr(token, '=');
        const char *again;
        const char *scan;
        size_t key_len;
        if (at == NULL || at == token || at[1] == '\0') {
            err_set(err, "ERR SYNTAX");
            return false;
        }
        again = strchr(at + 1, '=');
        key_len = (size_t)(at - token);
        if (again != NULL || key_len >= sizeof(pairs->rows[0].key)
            || strlen(at + 1) >= sizeof(pairs->rows[0].value)
            || pairs->n >= MAX_PAIRS) {
            err_set(err, "ERR SYNTAX");
            return false;
        }
        for (scan = token; scan < at; ++scan) {
            if (!isalnum((unsigned char)*scan) && *scan != '_') {
                err_set(err, "ERR SYNTAX");
                return false;
            }
        }
        memcpy(pairs->rows[pairs->n].key, token, key_len);
        pairs->rows[pairs->n].key[key_len] = '\0';
        snprintf(pairs->rows[pairs->n].value, sizeof(pairs->rows[0].value), "%s", at + 1);
        ++pairs->n;
    }
    for (i = 0; i < pairs->n; ++i) {
        int j;
        for (j = i + 1; j < pairs->n; ++j) {
            if (strcmp(pairs->rows[i].key, pairs->rows[j].key) == 0) {
                err_set(err, "ERR SYNTAX");
                return false;
            }
        }
    }
    return true;
}

bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out, Err *err) {
    const char *scan = text;
    bool negative = false;
    int64_t value = 0;
    if (*scan == '+' || *scan == '-') {
        negative = *scan == '-';
        ++scan;
    }
    if (*scan == '\0') {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    while (*scan != '\0') {
        int digit;
        if (!isdigit((unsigned char)*scan)) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
        digit = *scan - '0';
        if (value > (INT64_MAX - digit) / 10) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
        value = value * 10 + digit;
        ++scan;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    *out = value;
    return true;
}

bool lex_token(const char *text, int limit, char *out, size_t cap, Err *err) {
    const char *scan;
    size_t length = strlen(text);
    if (length < 1 || length > (size_t)limit || length >= cap) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    for (scan = text; *scan != '\0'; ++scan) {
        if (!isalnum((unsigned char)*scan) && *scan != '_' && *scan != '-') {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
    }
    memcpy(out, text, length + 1);
    return true;
}

bool lex_require_exact(const Pairs *pairs, const char *const *keys, int count, Err *err) {
    int i;
    for (i = 0; i < count; ++i) {
        if (pairs_find(pairs, keys[i]) == NULL) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
    }
    for (i = 0; i < pairs->n; ++i) {
        int j;
        bool known = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(pairs->rows[i].key, keys[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            err_set(err, "ERR BAD_FIELD");
            return false;
        }
    }
    return true;
}

bool lex_optional(const Pairs *pairs, const char *const *keys, int count, Err *err) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        int j;
        bool known = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(pairs->rows[i].key, keys[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            err_set(err, "ERR BAD_FIELD");
            return false;
        }
    }
    return true;
}
