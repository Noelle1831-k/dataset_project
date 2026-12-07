#include "common.h"

static bool token_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
        || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

StatusCode lex_tokenize(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (out->count >= MAX_TOKENS) return ST_SYNTAX;
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_LEN - 1) return ST_SYNTAX;
            out->items[out->count][length++] = *cursor++;
        }
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_pairs(const TokenList *tokens, const char *allowed[],
                           int allowed_count, PairList *out) {
    out->count = 0;
    for (int index = 1; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return ST_SYNTAX;
        if (strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        if (out->count >= MAX_TOKENS) return ST_SYNTAX;
        size_t key_len = (size_t)(equals - token);
        if (key_len >= sizeof(out->items[0].key)) return ST_SYNTAX;
        Pair *pair = &out->items[out->count];
        for (size_t i = 0; i < key_len; i++) {
            pair->key[i] = (char)tolower((unsigned char)token[i]);
        }
        pair->key[key_len] = '\0';
        bool known = false;
        for (int a = 0; a < allowed_count; a++) {
            if (strcmp(pair->key, allowed[a]) == 0) known = true;
        }
        if (!known) return ST_SYNTAX;
        for (int p = 0; p < out->count; p++) {
            if (strcmp(out->items[p].key, pair->key) == 0) return ST_SYNTAX;
        }
        size_t value_len = strlen(equals + 1);
        if (value_len >= sizeof(pair->value)) return ST_BAD_ARG;
        memcpy(pair->value, equals + 1, value_len + 1);
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *raw, int64_t *out, int64_t low, int64_t high) {
    if (*raw == '\0') return ST_BAD_ARG;
    const char *cursor = raw;
    int64_t sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor++;
    }
    if (*cursor == '\0') return ST_BAD_ARG;
    int64_t total = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') return ST_BAD_ARG;
        total = total * 10 + (*cursor - '0');
        if (total > 1000000000000LL) return ST_RANGE;
        cursor++;
    }
    total *= sign;
    if (total < low || total > high) return ST_RANGE;
    *out = total;
    return ST_OK;
}

static StatusCode normalize(const char *value, char *out, size_t cap,
                            size_t limit, bool upper) {
    size_t length = strlen(value);
    if (length == 0 || length > limit || length >= cap) return ST_BAD_ARG;
    for (size_t i = 0; i < length; i++) {
        if (!token_char(value[i])) return ST_BAD_ARG;
        out[i] = upper ? (char)toupper((unsigned char)value[i])
                       : (char)tolower((unsigned char)value[i]);
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_normalize_code(const char *value, char *out, size_t cap) {
    return normalize(value, out, cap, 32, true);
}

StatusCode lex_normalize_rep(const char *value, char *out, size_t cap) {
    return normalize(value, out, cap, 24, false);
}

bool lex_pair_has(const PairList *pairs, const char *key) {
    return lex_pair_get(pairs, key) != NULL;
}

const char *lex_pair_get(const PairList *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) return pairs->items[i].value;
    }
    return NULL;
}

const char *lex_error_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_DUP: return "DUP";
        default: return "SYNTAX";
    }
}
