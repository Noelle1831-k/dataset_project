#include "common.h"

const char *status_text(StatusCode status)
{
    switch (status) {
    case ST_BAD_SYNTAX: return "BAD_SYNTAX";
    case ST_BAD_INT: return "BAD_INT";
    case ST_BAD_NAME: return "BAD_NAME";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_NO_HISTORY: return "NO_HISTORY";
    case ST_UNKNOWN: return "UNKNOWN_COMMAND";
    default: return "BAD_SYNTAX";
    }
}

void lex_tokenize(const char *line, TokenVec *out)
{
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0' || out->count >= MAX_TOKENS) {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < MAX_TOKEN_LEN) {
                out->items[out->count][length] = *cursor;
                ++length;
            }
            ++cursor;
        }
        out->items[out->count][length] = '\0';
        ++out->count;
    }
}

StatusCode lex_name(const char *text, char *value)
{
    size_t length = strlen(text);
    if (length == 0 || length >= MAX_NAME) {
        return ST_BAD_NAME;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '.' &&
            ch != ':' && ch != '-') {
            return ST_BAD_NAME;
        }
    }
    snprintf(value, MAX_NAME, "%s", text);
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t minimum, int64_t maximum,
                   int64_t *value)
{
    if (*text == '\0') {
        return ST_BAD_INT;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_INT;
    }
    int64_t limit = maximum > -minimum ? maximum : -minimum;
    int64_t magnitude = 0;
    for (; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_INT;
        }
        int64_t digit = (int64_t)(ch - '0');
        if (magnitude > (limit - digit) / 10) {
            return ST_BAD_INT;
        }
        magnitude = magnitude * 10 + digit;
    }
    int64_t result = negative ? -magnitude : magnitude;
    if (result < minimum || result > maximum) {
        return ST_BAD_INT;
    }
    *value = result;
    return ST_OK;
}

StatusCode lex_quantity(const char *text, int64_t *value)
{
    return lex_int(text, -MAX_QUANTITY, MAX_QUANTITY, value);
}

StatusCode lex_pairs(const TokenVec *tokens, size_t start,
                     const char *const *allowed, size_t allowed_count,
                     PairSet *pairs)
{
    pairs->count = 0;
    for (size_t index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_BAD_SYNTAX;
        }
        size_t key_length = (size_t)(equals - token);
        if (key_length >= sizeof(pairs->items[0].key) ||
            pairs->count >= MAX_PAIRS) {
            return ST_BAD_SYNTAX;
        }
        bool known = false;
        for (size_t slot = 0; slot < allowed_count; ++slot) {
            if (strlen(allowed[slot]) == key_length &&
                strncmp(token, allowed[slot], key_length) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_SYNTAX;
        }
        for (size_t slot = 0; slot < pairs->count; ++slot) {
            if (strlen(pairs->items[slot].key) == key_length &&
                strncmp(token, pairs->items[slot].key, key_length) == 0) {
                return ST_BAD_SYNTAX;
            }
        }
        Pair *pair = &pairs->items[pairs->count];
        snprintf(pair->key, sizeof(pair->key), "%.*s", (int)key_length, token);
        snprintf(pair->value, sizeof(pair->value), "%s", equals + 1);
        ++pairs->count;
    }
    return ST_OK;
}

const char *kv_get(const PairSet *pairs, const char *key)
{
    for (size_t index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

bool kv_has(const PairSet *pairs, const char *key)
{
    return kv_get(pairs, key) != NULL;
}

StatusCode lex_required(const PairSet *pairs, const char *const *required,
                        size_t required_count, const char *const *optional,
                        size_t optional_count)
{
    for (size_t index = 0; index < required_count; ++index) {
        if (!kv_has(pairs, required[index])) {
            return ST_BAD_SYNTAX;
        }
    }
    for (size_t index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        bool accepted = false;
        for (size_t slot = 0; slot < required_count; ++slot) {
            accepted = accepted || strcmp(key, required[slot]) == 0;
        }
        for (size_t slot = 0; slot < optional_count; ++slot) {
            accepted = accepted || strcmp(key, optional[slot]) == 0;
        }
        if (!accepted) {
            return ST_BAD_SYNTAX;
        }
    }
    return ST_OK;
}
