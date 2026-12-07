#include "common.h"

int lex_tokenize(const char *line, Tokens *tokens) {
    int count = 0;
    size_t len = 0;
    char current[LEX_TOKEN_LEN];
    tokens->n = 0;
    current[0] = '\0';
    for (size_t i = 0; line[i] != '\0'; ++i) {
        char ch = line[i];
        if (isspace((unsigned char)ch)) {
            if (len > 0) {
                current[len] = '\0';
                if (count < LEX_MAX_TOKENS) {
                    strncpy(tokens->items[count], current, LEX_TOKEN_LEN - 1);
                    tokens->items[count][LEX_TOKEN_LEN - 1] = '\0';
                    count += 1;
                }
                len = 0;
            }
        } else if (len < LEX_TOKEN_LEN - 1) {
            current[len] = ch;
            len += 1;
        }
    }
    if (len > 0 && count < LEX_MAX_TOKENS) {
        current[len] = '\0';
        strncpy(tokens->items[count], current, LEX_TOKEN_LEN - 1);
        tokens->items[count][LEX_TOKEN_LEN - 1] = '\0';
        count += 1;
    }
    tokens->n = count;
    return count;
}

StatusCode lex_parse_pairs(const Tokens *args, Pair *pairs, int *np) {
    *np = 0;
    for (int i = 0; i < args->n; ++i) {
        const char *tok = args->items[i];
        const char *eq = strchr(tok, '=');
        if (eq == NULL || eq == tok || eq[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t klen = (size_t)(eq - tok);
        if (klen >= sizeof(pairs[0].key)) {
            return ST_SYNTAX;
        }
        char key[24];
        for (size_t k = 0; k < klen; ++k) {
            key[k] = (char)tolower((unsigned char)tok[k]);
        }
        key[klen] = '\0';
        for (int j = 0; j < *np; ++j) {
            if (strcmp(pairs[j].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        strncpy(pairs[*np].key, key, sizeof(pairs[0].key) - 1);
        pairs[*np].key[sizeof(pairs[0].key) - 1] = '\0';
        strncpy(pairs[*np].value, eq + 1, sizeof(pairs[0].value) - 1);
        pairs[*np].value[sizeof(pairs[0].value) - 1] = '\0';
        *np += 1;
    }
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t *out) {
    if (raw == NULL || *raw == '\0') {
        return ST_BAD_ARG;
    }
    size_t i = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        i = 1;
    }
    if (raw[i] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; raw[i] != '\0'; ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (raw[i] - '0');
        if (value > INT64_C(1000000000000)) {
            return ST_BAD_ARG;
        }
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_enum(const char *raw, char *out, size_t cap) {
    if (raw == NULL || *raw == '\0' || cap == 0) {
        return ST_BAD_ARG;
    }
    size_t i = 0;
    for (; raw[i] != '\0' && i + 1 < cap; ++i) {
        out[i] = (char)toupper((unsigned char)raw[i]);
    }
    out[i] = '\0';
    return ST_OK;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

const char *lex_lookup(const Pair *pairs, int np, const char *key) {
    for (int i = 0; i < np; ++i) {
        if (strcmp(pairs[i].key, key) == 0) {
            return pairs[i].value;
        }
    }
    return NULL;
}

bool lex_keys_allowed(const Pair *pairs, int np, const char *const *allowed, int na) {
    for (int i = 0; i < np; ++i) {
        bool found = false;
        for (int j = 0; j < na; ++j) {
            if (strcmp(pairs[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_keys_required(const Pair *pairs, int np, const char *const *required, int nr) {
    for (int i = 0; i < nr; ++i) {
        if (lex_lookup(pairs, np, required[i]) == NULL) {
            return false;
        }
    }
    return true;
}

void lex_num(int64_t value, char *buf, size_t cap) {
    snprintf(buf, cap, "%" PRId64, value);
}
