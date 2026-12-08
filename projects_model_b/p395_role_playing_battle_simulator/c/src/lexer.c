#include "common.h"

static bool equal_key(const char *left, const char *right) { return strcmp(left, right) == 0; }

void out_add(Output *out, const char *line) {
    if (out->count >= MAX_LINES) return;
    snprintf(out->lines[out->count], LINE_LEN, "%s", line);
    out->count += 1;
}

StatusCode lex_tokenize(const char *raw, TokenList *out) {
    char buffer[LINE_LEN];
    snprintf(buffer, sizeof(buffer), "%s", raw);
    out->count = 0;
    char *save = NULL;
    char *token = strtok_r(buffer, " \t\r\n\f\v", &save);
    while (token != NULL) {
        if (out->count >= MAX_TOKENS || strlen(token) >= TOKEN_LEN) return ST_SYNTAX;
        snprintf(out->tokens[out->count], TOKEN_LEN, "%s", token);
        out->count += 1;
        token = strtok_r(NULL, " \t\r\n\f\v", &save);
    }
    return ST_OK;
}

StatusCode lex_decode(const TokenList *tokens, Lexed *out) {
    if (tokens->count == 0) return ST_SYNTAX;
    out->count = 0;
    snprintf(out->command, sizeof(out->command), "%s", tokens->tokens[0]);
    for (size_t i = 0; out->command[i]; ++i) out->command[i] = (char)toupper((unsigned char)out->command[i]);
    for (int i = 1; i < tokens->count; ++i) {
        char *equals = strchr(tokens->tokens[i], '=');
        if (equals == NULL || equals == tokens->tokens[i] || equals[1] == '\0' || out->count >= MAX_FIELDS) return ST_SYNTAX;
        char key[16];
        size_t key_len = (size_t)(equals - tokens->tokens[i]);
        if (key_len >= sizeof(key)) return ST_SYNTAX;
        memcpy(key, tokens->tokens[i], key_len);
        key[key_len] = '\0';
        for (size_t j = 0; key[j]; ++j) key[j] = (char)tolower((unsigned char)key[j]);
        for (int j = 0; j < out->count; ++j) if (equal_key(out->fields[j].key, key)) return ST_SYNTAX;
        snprintf(out->fields[out->count].key, sizeof(out->fields[out->count].key), "%s", key);
        snprintf(out->fields[out->count].value, sizeof(out->fields[out->count].value), "%s", equals + 1);
        out->count += 1;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    int64_t value = 0;
    for (const char *p = text; *p; ++p) {
        if (!isdigit((unsigned char)*p)) return ST_BAD_ARG;
        if (value > (INT64_MAX - (*p - '0')) / 10) return ST_BOUNDS;
        value = value * 10 + (*p - '0');
    }
    if (value < low || value > high) return ST_BOUNDS;
    *out = value;
    return ST_OK;
}

const char *lex_get(const Lexed *line, const char *key) {
    for (int i = 0; i < line->count; ++i) if (equal_key(line->fields[i].key, key)) return line->fields[i].value;
    return NULL;
}

StatusCode lex_require(const Lexed *line, const char *const *names, int count) {
    if (line->count != count) return ST_BAD_ARG;
    for (int i = 0; i < count; ++i) if (lex_get(line, names[i]) == NULL) return ST_BAD_ARG;
    return ST_OK;
}

StatusCode lex_allow(const Lexed *line, const char *const *names, int count) {
    for (int i = 0; i < line->count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) if (equal_key(line->fields[i].key, names[j])) found = true;
        if (!found) return ST_BAD_ARG;
    }
    return ST_OK;
}
