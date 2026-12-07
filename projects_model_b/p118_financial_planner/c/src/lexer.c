#include "common.h"

static bool name_char(char ch)
{
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == '-';
}

StatusCode lex_tokenize(const char *line, TokenList *out)
{
    size_t pos = 0;
    out->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos++;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos++;
        }
        size_t len = pos - start;
        if (out->count >= MAX_TOKENS || len >= TOKEN_MAX) {
            return ST_BAD_SYNTAX;
        }
        memcpy(out->items[out->count], line + start, len);
        out->items[out->count][len] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_pairs(const TokenList *tokens, const char *const *allowed,
                           int allowed_count, PairList *out)
{
    out->count = 0;
    for (int index = 1; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || eq[1] == '\0') {
            return ST_BAD_SYNTAX;
        }
        size_t key_len = (size_t)(eq - token);
        bool known = false;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strlen(allowed[slot]) == key_len && strncmp(token, allowed[slot], key_len) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        for (int slot = 0; slot < out->count; slot++) {
            if (strlen(out->items[slot].key) == key_len &&
                strncmp(out->items[slot].key, token, key_len) == 0) {
                return ST_BAD_ARG;
            }
        }
        strncpy(out->items[out->count].key, token, key_len);
        out->items[out->count].key[key_len] = '\0';
        strncpy(out->items[out->count].value, eq + 1, TOKEN_MAX - 1);
        out->items[out->count].value[TOKEN_MAX - 1] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_require(const PairList *pairs, const char *const *keys, int key_count)
{
    for (int index = 0; index < key_count; index++) {
        if (lex_pair(pairs, keys[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_pair(const PairList *pairs, const char *key)
{
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_decode_int(const char *text, long long low, long long high, long long *out)
{
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        sign = text[pos] == '-' ? -1 : 1;
        pos++;
    }
    size_t digits = strlen(text + pos);
    if (digits == 0 || digits > 18) {
        return ST_BAD_ARG;
    }
    for (size_t index = pos; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    long long magnitude = strtoll(text + pos, NULL, 10);
    long long value = sign < 0 ? -magnitude : magnitude;
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_name(const char *text, char *out)
{
    size_t len = strlen(text);
    if (len == 0 || len > DOM_NAME_MAX) {
        return ST_BAD_ARG;
    }
    if (!((text[0] >= 'a' && text[0] <= 'z') || (text[0] >= 'A' && text[0] <= 'Z'))) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < len; index++) {
        if (!name_char(text[index])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, len + 1);
    return ST_OK;
}

StatusCode lex_decode_choice(const char *text, const char *const *options, int count,
                             int *out)
{
    for (int index = 0; index < count; index++) {
        if (strcmp(text, options[index]) == 0) {
            *out = index;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
