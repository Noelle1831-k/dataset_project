#include "common.h"

static void copy_text(char *dest, size_t size, const char *source) {
    snprintf(dest, size, "%s", source);
}

const char *st_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK"; case ST_SYNTAX: return "SYNTAX"; case ST_TYPE: return "TYPE";
        case ST_ARG: return "ARG"; case ST_RANGE: return "RANGE"; case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE"; case ST_STATE: return "STATE"; case ST_FUNDS: return "FUNDS";
        case ST_FUEL: return "FUEL"; case ST_LIMIT: return "LIMIT"; case ST_EMPTY: return "EMPTY";
    }
    return "SYNTAX";
}

StatusCode lex_tokenize(const char *line, TokenList *out) {
    out->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (out->count >= MAX_TOKENS) return ST_SYNTAX;
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= TOKEN_LEN) return ST_SYNTAX;
            out->items[out->count][length++] = *cursor++;
        }
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_split(const TokenList *tokens, char command[32], TokenList *args) {
    args->count = 0;
    if (tokens->count == 0) { command[0] = '\0'; return ST_OK; }
    copy_text(command, 32, tokens->items[0]);
    for (size_t i = 0; command[i] != '\0'; ++i) command[i] = (char)toupper((unsigned char)command[i]);
    for (int i = 1; i < tokens->count; ++i) copy_text(args->items[args->count++], TOKEN_LEN, tokens->items[i]);
    return ST_OK;
}

StatusCode lex_parse_identifier(const char *text, char out[16]) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 12) return ST_ARG;
    size_t i = 0;
    for (; text[i] != '\0'; ++i) {
        char ch = (char)tolower((unsigned char)text[i]);
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) return ST_ARG;
        out[i] = ch;
    }
    out[i] = '\0';
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') return ST_TYPE;
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') return ST_TYPE;
    if (value < low || value > high) return ST_ARG;
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_parse_kv(const TokenList *args, const char *const *allowed, int allowed_count, KeyValues *out) {
    out->count = 0;
    for (int i = 0; i < args->count; ++i) {
        const char *token = args->items[i];
        const char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') return ST_SYNTAX;
        char key[24];
        size_t key_len = (size_t)(eq - token);
        if (key_len >= sizeof(key)) return ST_SYNTAX;
        for (size_t j = 0; j < key_len; ++j) key[j] = (char)tolower((unsigned char)token[j]);
        key[key_len] = '\0';
        bool known = false;
        for (int j = 0; j < allowed_count; ++j) if (strcmp(key, allowed[j]) == 0) known = true;
        if (!known) return ST_SYNTAX;
        for (int j = 0; j < out->count; ++j) if (strcmp(key, out->keys[j]) == 0) return ST_SYNTAX;
        copy_text(out->keys[out->count], 24, key);
        copy_text(out->values[out->count], TOKEN_LEN, eq + 1);
        out->count++;
    }
    return ST_OK;
}

const char *lex_kv_get(const KeyValues *values, const char *key, const char *fallback) {
    for (int i = 0; i < values->count; ++i) if (strcmp(values->keys[i], key) == 0) return values->values[i];
    return fallback;
}

bool lex_kv_has(const KeyValues *values, const char *key) {
    for (int i = 0; i < values->count; ++i) if (strcmp(values->keys[i], key) == 0) return true;
    return false;
}

StatusCode lex_require_arity(const TokenList *args, int count) {
    return args->count == count ? ST_OK : ST_SYNTAX;
}
