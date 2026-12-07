#include "common.h"

const char *st_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_CAPACITY: return "CAPACITY";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_INTERNAL: return "INTERNAL";
    }
    return "INTERNAL";
}

static bool lx_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static bool lx_name(char ch) {
    if (ch >= 'A' && ch <= 'Z') return true;
    if (ch >= 'a' && ch <= 'z') return true;
    if (ch >= '0' && ch <= '9') return true;
    return ch == '_' || ch == '-';
}

static bool lx_key(char ch) {
    return (ch >= 'a' && ch <= 'z') || ch == '_';
}

StatusCode lex_tokenize(const char *line, char tokens[][LX_TOKEN_MAX], int *count) {
    const char *begin = line;
    const char *end = line + strlen(line);
    while (begin < end && lx_space(*begin)) begin += 1;
    while (end > begin && lx_space(end[-1])) end -= 1;
    *count = 0;
    if (begin >= end) return ST_OK;
    const char *cursor = begin;
    while (cursor < end) {
        while (cursor < end && (*cursor == ' ' || *cursor == '\t')) cursor += 1;
        if (cursor >= end) break;
        const char *start = cursor;
        while (cursor < end && *cursor != ' ' && *cursor != '\t') cursor += 1;
        size_t length = (size_t)(cursor - start);
        if (length >= LX_TOKEN_MAX) return ST_SYNTAX;
        if (*count >= LX_MAX_TOKENS) return ST_SYNTAX;
        memcpy(tokens[*count], start, length);
        tokens[*count][length] = '\0';
        *count += 1;
    }
    return ST_OK;
}

StatusCode lex_pairs(char tokens[][LX_TOKEN_MAX], int count, PairList *out) {
    out->count = 0;
    for (int index = 0; index < count; ++index) {
        const char *token = tokens[index];
        const char *eq = strchr(token, '=');
        if (eq == NULL) return ST_SYNTAX;
        if (strchr(eq + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(eq - token);
        size_t val_len = strlen(eq + 1);
        if (key_len == 0 || key_len > LX_MAX_KEY) return ST_SYNTAX;
        if (token[0] < 'a' || token[0] > 'z') return ST_SYNTAX;
        for (size_t pos = 0; pos < key_len; ++pos) {
            if (!lx_key(token[pos])) return ST_SYNTAX;
        }
        if (val_len == 0 || val_len > LX_MAX_VAL) return ST_SYNTAX;
        for (size_t pos = 0; pos < val_len; ++pos) {
            if (!lx_name(eq[1 + pos])) return ST_SYNTAX;
        }
        for (int prior = 0; prior < out->count; ++prior) {
            if (strlen(out->items[prior].key) == key_len &&
                memcmp(out->items[prior].key, token, key_len) == 0) {
                return ST_BAD_ARG;
            }
        }
        if (out->count >= LX_MAX_PAIRS) return ST_SYNTAX;
        Pair *slot = &out->items[out->count];
        memcpy(slot->key, token, key_len);
        slot->key[key_len] = '\0';
        memcpy(slot->value, eq + 1, val_len);
        slot->value[val_len] = '\0';
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const PairList *list, const char *key) {
    for (int index = 0; index < list->count; ++index) {
        if (strcmp(list->items[index].key, key) == 0) return list->items[index].value;
    }
    return NULL;
}

bool lex_has(const PairList *list, const char *key) {
    return lex_get(list, key) != NULL;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(raw);
    size_t pos = 0;
    bool negative = false;
    if (length > 0 && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        pos = 1;
    }
    if (pos >= length) return ST_BAD_ARG;
    if (length - pos > 9) return ST_BAD_ARG;
    int64_t value = 0;
    for (; pos < length; ++pos) {
        char ch = raw[pos];
        if (ch < '0' || ch > '9') return ST_BAD_ARG;
        value = value * 10 + (ch - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *raw, char *out) {
    size_t length = strlen(raw);
    if (length == 0 || length > DOM_ID_MAX) return ST_BAD_ARG;
    for (size_t pos = 0; pos < length; ++pos) {
        if (!lx_name(raw[pos])) return ST_BAD_ARG;
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_enum(const char *raw, const char *const *allowed, int n, int *out) {
    for (int index = 0; index < n; ++index) {
        if (strcmp(allowed[index], raw) == 0) {
            *out = index;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
