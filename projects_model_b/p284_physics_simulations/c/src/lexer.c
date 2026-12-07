#include "common.h"

const char *st_name(StatusCode code) {
    switch (code) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "JOURNAL_EMPTY";
    case ST_DUP_ID: return "DUP_ID";
    case ST_CAPACITY: return "CAPACITY";
    case ST_RANGE: return "RANGE";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    case ST_NOMEM: return "ARG";
    default: return "ARG";
    }
}

StatusCode lex_split(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        size_t length = (size_t)(cursor - start);
        if (length >= TOKEN_MAX || out->count >= TOKEN_COUNT) return ST_SYNTAX;
        memcpy(out->items[out->count].text, start, length);
        out->items[out->count].text[length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *raw, i64 low, i64 high, i64 *out) {
    if (raw == NULL || *raw == '\0') return ST_BAD_ARG;
    size_t start = raw[0] == '-' ? 1 : 0;
    if (raw[start] == '\0') return ST_BAD_ARG;
    for (size_t i = start; raw[i] != '\0'; i++) {
        if (!isdigit((unsigned char)raw[i])) return ST_BAD_ARG;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(raw, &end, 10);
    if (errno != 0 || end == NULL || *end != '\0' || value < low || value > high)
        return ST_BAD_ARG;
    *out = (i64)value;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw, char out[IDENT_MAX + 1]) {
    if (raw == NULL || *raw == '\0') return ST_BAD_ARG;
    size_t length = strlen(raw);
    if (length > IDENT_MAX) return ST_BAD_ARG;
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_') return ST_BAD_ARG;
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_parse_pairs(const TokenList *tokens, PairList *out) {
    out->count = 0;
    for (int i = 0; i < tokens->count; i++) {
        const char *text = tokens->items[i].text;
        const char *equals = strchr(text, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(equals - text);
        size_t value_len = strlen(equals + 1);
        if (key_len == 0 || value_len == 0) return ST_SYNTAX;
        if (key_len >= sizeof(out->items[0].key) || out->count >= TOKEN_COUNT)
            return ST_BAD_ARG;
        for (int j = 0; j < out->count; j++) {
            if (strncmp(out->items[j].key, text, key_len) == 0 &&
                out->items[j].key[key_len] == '\0') return ST_BAD_ARG;
        }
        memcpy(out->items[out->count].key, text, key_len);
        out->items[out->count].key[key_len] = '\0';
        memcpy(out->items[out->count].value, equals + 1, value_len + 1);
        out->count++;
    }
    return ST_OK;
}

int lex_has(const PairList *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) return 1;
    }
    return 0;
}

const char *lex_get(const PairList *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) return pairs->items[i].value;
    }
    return NULL;
}

StatusCode lex_select(const PairList *pairs, const char *const *allowed, int na,
                      const char *const *required, int nr) {
    for (int i = 0; i < nr; i++) {
        if (!lex_has(pairs, required[i])) return ST_BAD_ARG;
    }
    for (int i = 0; i < pairs->count; i++) {
        bool permitted = false;
        for (int j = 0; j < na; j++) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) permitted = true;
        }
        if (!permitted) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_scalar(const PairList *pairs, const char *key, i64 low, i64 high,
                      bool has_default, i64 fallback, i64 *out) {
    const char *raw = lex_get(pairs, key);
    if (raw == NULL) {
        if (!has_default) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    return lex_parse_int(raw, low, high, out);
}

StatusCode lex_literal(const PairList *pairs, const char *key,
                       const char *const *choices, int count, bool has_default,
                       const char *fallback, const char **out) {
    const char *raw = lex_get(pairs, key);
    if (raw == NULL) {
        if (!has_default) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    for (int i = 0; i < count; i++) {
        if (strcmp(raw, choices[i]) == 0) {
            *out = choices[i];
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
