#include "common.h"

static int lex_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static int lex_has(const LexFields *fields, const char *key)
{
    return lex_get(fields, key) != NULL;
}

int lex_split(const char *line, LexTokens *out)
{
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_space(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        char *slot = out->tokens[out->count];
        while (*cursor != '\0' && !lex_space(*cursor)) {
            if (length < LEX_TOKEN_MAX - 1) {
                slot[length] = *cursor;
                length++;
            }
            cursor++;
        }
        slot[length] = '\0';
        out->count++;
        if (out->count >= LEX_MAX_TOKENS) {
            break;
        }
    }
    return out->count;
}

int lex_word(const char *text)
{
    size_t length;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    length = strlen(text);
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!letter && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int lex_verb(const LexTokens *toks, char *verb, size_t cap)
{
    if (toks->count == 0) {
        return 0;
    }
    if (!lex_word(toks->tokens[0])) {
        return 0;
    }
    snprintf(verb, cap, "%s", toks->tokens[0]);
    for (size_t index = 0; verb[index] != '\0'; index++) {
        if (verb[index] >= 'a' && verb[index] <= 'z') {
            verb[index] = (char)(verb[index] - 'a' + 'A');
        }
    }
    return 1;
}

int lex_pairs(const LexTokens *toks, LexFields *out)
{
    out->count = 0;
    for (int index = 0; index < toks->count; index++) {
        const char *token = toks->tokens[index];
        const char *mark = strchr(token, '=');
        if (mark == NULL || strchr(mark + 1, '=') != NULL) {
            return 0;
        }
        size_t key_len = (size_t)(mark - token);
        const char *value = mark + 1;
        if (key_len == 0 || key_len >= (size_t)LEX_KEY_MAX) {
            return 0;
        }
        if (value[0] == '\0' || strlen(value) >= (size_t)LEX_TOKEN_MAX) {
            return 0;
        }
        char key[LEX_KEY_MAX];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        if (!lex_word(key)) {
            return 0;
        }
        for (int other = 0; other < out->count; other++) {
            if (strcmp(out->items[other].key, key) == 0) {
                return 0;
            }
        }
        if (out->count >= LEX_MAX_FIELDS) {
            return 0;
        }
        snprintf(out->items[out->count].key, LEX_KEY_MAX, "%s", key);
        snprintf(out->items[out->count].value, LEX_TOKEN_MAX, "%s", value);
        out->count++;
    }
    return 1;
}

const char *lex_get(const LexFields *fields, const char *key)
{
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

int lex_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    size_t start = 0;
    int negative = 0;
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        negative = 1;
        start = 1;
    }
    size_t length = strlen(text);
    if (start >= length || length - start > (size_t)LEX_INT_DIGITS) {
        return 0;
    }
    for (size_t index = start; index < length; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        value = value * 10 + (int64_t)(text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_keys(const LexFields *fields, const char *const *allowed, int nallowed,
             const char *const *required, int nrequired)
{
    for (int index = 0; index < fields->count; index++) {
        int accepted = 0;
        for (int slot = 0; slot < nallowed; slot++) {
            if (strcmp(fields->items[index].key, allowed[slot]) == 0) {
                accepted = 1;
                break;
            }
        }
        if (!accepted) {
            return 0;
        }
    }
    for (int index = 0; index < nrequired; index++) {
        if (!lex_has(fields, required[index])) {
            return 0;
        }
    }
    return 1;
}

const char *lex_status_code(StatusCode status)
{
    switch (status) {
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_EXISTS:
        return "EXISTS";
    case ST_RANGE:
        return "RANGE";
    case ST_UNKNOWN:
        return "UNKNOWN";
    case ST_OK:
        return "OK";
    }
    return "ERROR";
}
