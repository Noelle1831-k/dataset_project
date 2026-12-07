#include "common.h"

StatusCode lex_decode_int(const char *text, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    int64_t value = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) return ST_BAD_ARG;
        value = value * 10 + (*p - '0');
        if (value > 999999) return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

int lex_tokenize(char *line, char (*tokens)[TOKEN_LEN], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (isspace((unsigned char)*p)) ++p;
        if (*p == '\0') break;
        if (count == max_tokens) return -1;
        char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) ++p;
        size_t len = (size_t)(p - start);
        if (len == 0 || len >= TOKEN_LEN) return -1;
        memcpy(tokens[count], start, len);
        tokens[count][len] = '\0';
        ++count;
    }
    return count;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->count; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) return parsed->pairs[i].value;
    }
    return NULL;
}

bool lex_exact(const Parsed *parsed, const char *keys[], int count) {
    if (parsed->count != count) return false;
    for (int i = 0; i < count; ++i) {
        if (lex_get(parsed, keys[i]) == NULL) return false;
    }
    return true;
}

StatusCode lex_parse(char *line, Parsed *out) {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int n = lex_tokenize(line, tokens, MAX_TOKENS);
    if (n < 0) return ST_BAD_ARG;
    out->count = 0;
    out->verb[0] = '\0';
    if (n == 0) return ST_OK;
    size_t verb_len = strlen(tokens[0]);
    if (verb_len == 0 || verb_len >= sizeof(out->verb)) return ST_BAD_ARG;
    for (size_t i = 0; i <= verb_len; ++i) {
        out->verb[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    for (int i = 1; i < n; ++i) {
        if (out->count == MAX_PAIRS) return ST_BAD_ARG;
        char *eq = strchr(tokens[i], '=');
        if (eq == NULL || eq == tokens[i] || eq[1] == '\0') return ST_BAD_ARG;
        size_t key_len = (size_t)(eq - tokens[i]);
        size_t value_len = strlen(eq + 1);
        if (key_len >= sizeof(out->pairs[0].key) || value_len >= sizeof(out->pairs[0].value)) return ST_BAD_ARG;
        Pair *pair = &out->pairs[out->count];
        memcpy(pair->key, tokens[i], key_len);
        pair->key[key_len] = '\0';
        memcpy(pair->value, eq + 1, value_len + 1);
        if (lex_get(out, pair->key) != NULL) return ST_BAD_ARG;
        ++out->count;
    }
    return ST_OK;
}
