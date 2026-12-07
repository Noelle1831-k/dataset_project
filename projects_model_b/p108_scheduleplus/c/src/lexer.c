#include "common.h"

static bool is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int lex_split(char *text, char *tokens[], int max_tokens)
{
    int count = 0;
    char *cursor = text;
    while (*cursor != '\0') {
        while (is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void lex_upper(char *text)
{
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

StatusCode lex_integer(const char *raw, long long low, long long high, long long *out)
{
    const char *digits = raw;
    char *end = NULL;
    long long value = 0;
    if (raw == NULL || *raw == '\0') {
        return ST_BAD_ARG;
    }
    if (*digits == '+' || *digits == '-') {
        digits += 1;
    }
    if (*digits == '\0') {
        return ST_BAD_ARG;
    }
    while (*digits != '\0') {
        if (!isdigit((unsigned char)*digits)) {
            return ST_BAD_ARG;
        }
        digits += 1;
    }
    value = strtoll(raw, &end, 10);
    if (end == NULL || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

static bool key_listed(const char *key, const char *const *allowed, int allowed_count)
{
    int index = 0;
    for (index = 0; index < allowed_count; index += 1) {
        if (strcmp(key, allowed[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_pairs(char *tokens[], int count, const char *const *allowed, int allowed_count,
                    PairMap *out)
{
    int index = 0;
    out->count = 0;
    if (count > PAIR_CAP) {
        return ST_SYNTAX;
    }
    for (index = 0; index < count; index += 1) {
        char *token = tokens[index];
        char *split = strchr(token, '=');
        char *probe = NULL;
        int separators = 0;
        int existing = 0;
        for (probe = token; *probe != '\0'; probe += 1) {
            if (*probe == '=') {
                separators += 1;
            }
        }
        if (separators != 1 || split == NULL) {
            return ST_SYNTAX;
        }
        *split = '\0';
        if (*token == '\0' || *(split + 1) == '\0') {
            return ST_SYNTAX;
        }
        if (!key_listed(token, allowed, allowed_count)) {
            return ST_BAD_ARG;
        }
        if (strlen(token) >= KEY_CAP || strlen(split + 1) >= VAL_CAP) {
            return ST_BAD_ARG;
        }
        for (existing = 0; existing < out->count; existing += 1) {
            if (strcmp(out->keys[existing], token) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(out->keys[out->count], token);
        strcpy(out->vals[out->count], split + 1);
        out->count += 1;
    }
    return ST_OK;
}

const char *pair_get(const PairMap *map, const char *key)
{
    int index = 0;
    for (index = 0; index < map->count; index += 1) {
        if (strcmp(map->keys[index], key) == 0) {
            return map->vals[index];
        }
    }
    return NULL;
}

bool pair_has(const PairMap *map, const char *key)
{
    return pair_get(map, key) != NULL;
}

bool lex_id(const char *value)
{
    size_t index = 0;
    size_t length = strlen(value);
    if (length < 1 || length > 12) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        const char ch = value[index];
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_label(const char *value, size_t limit)
{
    size_t index = 0;
    size_t length = strlen(value);
    if (length < 1 || length > limit) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        const char ch = value[index];
        if (ch < 33 || ch > 126 || ch == '=') {
            return false;
        }
    }
    return true;
}

const char *lex_code(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_UNKNOWN:
        return "UNKNOWN_CMD";
    case ST_DUP:
        return "DUP_ID";
    case ST_RANGE:
        return "RANGE";
    }
    return "BAD_ARG";
}
