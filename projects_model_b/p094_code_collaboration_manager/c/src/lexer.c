#include "common.h"

StatusCode lex_tokenize(const char *line, TokenList *out)
{
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= LEX_MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= LEX_TOKEN_MAX - 1) {
                return ST_BAD_ARG;
            }
            out->items[out->count][length] = *cursor;
            length++;
            cursor++;
        }
        out->items[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_command(const TokenList *tokens, char *out, size_t out_size)
{
    if (tokens->count == 0) {
        return ST_SYNTAX;
    }
    size_t length = strlen(tokens->items[0]);
    if (length + 1 > out_size) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        out[index] = (char)toupper((unsigned char)tokens->items[0][index]);
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_pairs(const TokenList *tokens, const char *const *allowed, int allowed_count,
                     PairList *out)
{
    out->count = 0;
    for (int index = 1; index < tokens->count; index++) {
        const char *raw = tokens->items[index];
        const char *equals = strchr(raw, '=');
        if (equals == NULL || equals == raw || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equals - raw);
        if (key_length >= sizeof(out->items[0].key)) {
            return ST_BAD_ARG;
        }
        for (size_t pos = 0; pos < key_length; pos++) {
            out->items[out->count].key[pos] = (char)tolower((unsigned char)raw[pos]);
        }
        out->items[out->count].key[key_length] = '\0';
        int matched = 0;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(out->items[out->count].key, allowed[slot]) == 0) {
                matched = 1;
                break;
            }
        }
        if (!matched) {
            return ST_BAD_ARG;
        }
        if (lex_has(out, out->items[out->count].key)) {
            return ST_BAD_ARG;
        }
        snprintf(out->items[out->count].value, sizeof(out->items[0].value), "%s", equals + 1);
        out->count++;
    }
    return ST_OK;
}

const char *lex_value(const PairList *pairs, const char *key)
{
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

bool lex_has(const PairList *pairs, const char *key)
{
    return lex_value(pairs, key) != NULL;
}

StatusCode lex_int(const char *raw, int64_t minimum, int64_t maximum, int64_t *out)
{
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    const char *digits = raw;
    if (*digits == '-') {
        digits++;
    }
    if (*digits == '\0') {
        return ST_BAD_ARG;
    }
    if (digits[0] == '0' && digits[1] != '\0') {
        return ST_BAD_ARG;
    }
    for (const char *scan = digits; *scan != '\0'; scan++) {
        if (!isdigit((unsigned char)*scan)) {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_RANGE;
    }
    if (value < minimum || value > maximum) {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_ident(const char *raw, size_t max_len, char *out)
{
    size_t length = strlen(raw);
    if (length > max_len) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        const char ch = raw[index];
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alnum && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

const char *lex_status_name(StatusCode code)
{
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_POLICY: return "POLICY";
        case ST_BAD_STATUS: return "STATUS";
        case ST_SYNTAX: return "SYNTAX";
        default: return "UNKNOWN";
    }
}
