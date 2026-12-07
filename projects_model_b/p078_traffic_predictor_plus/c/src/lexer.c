#include "common.h"

static const char *lex_lookup(const Pairs *pairs, const char *key)
{
    int i;
    for (i = 0; i < pairs->count; ++i) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}

const char *lex_error_name(StatusCode status)
{
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BOUNDS: return "BOUNDS";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_STATE: return "STATE";
    case ST_EMPTY: return "EMPTY";
    case ST_UNKNOWN: return "UNKNOWN";
    default: return "STATE";
    }
}

StatusCode lex_tokenize(const char *line, TokenList *out)
{
    const char *cursor = line;
    int length;
    out->count = 0;
    out->command[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length >= (int)sizeof(out->command) - 1) {
            return ST_SYNTAX;
        }
        out->command[length++] = *cursor++;
    }
    out->command[length] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= MAX_TOKEN_LEN - 1) {
                return ST_SYNTAX;
            }
            out->tokens[out->count][length++] = *cursor++;
        }
        out->tokens[out->count][length] = '\0';
        out->count += 1;
    }
    return ST_OK;
}

StatusCode lex_pairs(const TokenList *tokens, Pairs *out)
{
    int i;
    out->count = 0;
    for (i = 0; i < tokens->count; ++i) {
        const char *token = tokens->tokens[i];
        const char *equals = strchr(token, '=');
        size_t key_length;
        size_t value_length;
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equals - token);
        value_length = strlen(equals + 1);
        if (key_length < 1 || key_length >= MAX_KEY_LEN || value_length < 1 ||
            value_length >= MAX_TOKEN_LEN) {
            return ST_SYNTAX;
        }
        for (int index = 0; index < out->count; ++index) {
            if (strncmp(out->items[index].key, token, key_length) == 0 &&
                out->items[index].key[key_length] == '\0') {
                return ST_SYNTAX;
            }
        }
        if (out->count >= MAX_PAIRS) {
            return ST_SYNTAX;
        }
        memcpy(out->items[out->count].key, token, key_length);
        out->items[out->count].key[key_length] = '\0';
        memcpy(out->items[out->count].value, equals + 1, value_length + 1);
        out->count += 1;
    }
    return ST_OK;
}

StatusCode lex_int(const Pairs *pairs, const char *key, int64_t minimum,
                   int64_t maximum, bool required, int64_t fallback, int64_t *out)
{
    const char *text = lex_lookup(pairs, key);
    int64_t value = 0;
    const char *cursor;
    if (text == NULL) {
        if (required) {
            return ST_SYNTAX;
        }
        *out = fallback;
        return ST_OK;
    }
    if (*text == '\0') {
        return ST_BOUNDS;
    }
    for (cursor = text; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BOUNDS;
        }
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > maximum) {
            return ST_BOUNDS;
        }
    }
    if (value < minimum) {
        return ST_BOUNDS;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const Pairs *pairs, const char *key, bool required,
                  const char *fallback, char out[MAX_ID_LEN + 1])
{
    const char *text = lex_lookup(pairs, key);
    size_t length;
    size_t i;
    if (text == NULL) {
        if (required) {
            return ST_SYNTAX;
        }
        snprintf(out, MAX_ID_LEN + 1, "%s", fallback);
        return ST_OK;
    }
    length = strlen(text);
    if (length < 1 || length > MAX_ID_LEN) {
        return ST_BOUNDS;
    }
    for (i = 0; i < length; ++i) {
        const char ch = text[i];
        const bool extra = ch == '_' || ch == '.' || ch == ':' || ch == '-';
        if (!isalnum((unsigned char)ch) && !extra) {
            return ST_BOUNDS;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_status(const Pairs *pairs, int64_t fallback, int64_t *out)
{
    const char *text = lex_lookup(pairs, "status");
    if (text == NULL) {
        *out = fallback;
        return ST_OK;
    }
    if (strcmp(text, "open") == 0) {
        *out = 0;
        return ST_OK;
    }
    if (strcmp(text, "closed") == 0) {
        *out = 1;
        return ST_OK;
    }
    return ST_BOUNDS;
}

StatusCode lex_reject_extra(const Pairs *pairs, const char *const *allowed, int count)
{
    int i;
    int j;
    for (i = 0; i < pairs->count; ++i) {
        bool found = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
