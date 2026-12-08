#include "common.h"

static bool name_in_list(const char *name, const char *list) {
    size_t length = strlen(name);
    const char *cursor = list;
    while (*cursor != '\0') {
        while (*cursor == ' ') cursor++;
        const char *start = cursor;
        while (*cursor != '\0' && *cursor != ' ') cursor++;
        size_t span = (size_t)(cursor - start);
        if (span == length && strncmp(start, name, span) == 0) return true;
    }
    return false;
}

StatusCode lex_tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN], int *count) {
    int found = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        size_t length = (size_t)(cursor - start);
        if (found >= MAX_TOKENS || length == 0 || length >= MAX_TOKEN) return ST_BAD_ARG;
        memcpy(tokens[found], start, length);
        tokens[found][length] = '\0';
        found++;
    }
    *count = found;
    return ST_OK;
}

StatusCode lex_parse_kv(char tokens[MAX_TOKENS][MAX_TOKEN], int count, KeyMap *out) {
    out->count = 0;
    for (int index = 0; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || equals == tokens[index] || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        *equals = '\0';
        const char *key = tokens[index];
        const char *value = equals + 1;
        if (strlen(key) >= MAX_KEY || strlen(value) >= MAX_TOKEN || out->count >= MAX_KV) {
            return ST_BAD_ARG;
        }
        for (int prior = 0; prior < out->count; ++prior) {
            if (strcmp(out->keys[prior], key) == 0) return ST_BAD_ARG;
        }
        strcpy(out->keys[out->count], key);
        strcpy(out->values[out->count], value);
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *digits = text;
    if (*digits == '-') digits++;
    if (*digits == '\0') return ST_BAD_ARG;
    for (const char *cursor = digits; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
    }
    char *end = NULL;
    int64_t value = strtoimax(text, &end, 10);
    if (end == NULL || *end != '\0') return ST_BAD_ARG;
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *text, char out[MAX_ID]) {
    size_t length = strlen(text);
    if (length == 0 || length >= MAX_ID) return ST_RANGE;
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') return ST_BAD_ARG;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

const char *lex_get(const KeyMap *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->keys[index], key) == 0) return pairs->values[index];
    }
    return NULL;
}

bool lex_keys(const KeyMap *pairs, const char *required, const char *optional) {
    for (int index = 0; index < pairs->count; ++index) {
        if (!name_in_list(pairs->keys[index], required) &&
            !name_in_list(pairs->keys[index], optional)) {
            return false;
        }
    }
    const char *cursor = required;
    while (*cursor != '\0') {
        while (*cursor == ' ') cursor++;
        if (*cursor == '\0') break;
        const char *start = cursor;
        while (*cursor != '\0' && *cursor != ' ') cursor++;
        size_t span = (size_t)(cursor - start);
        char name[MAX_KEY];
        if (span >= MAX_KEY) return false;
        memcpy(name, start, span);
        name[span] = '\0';
        if (lex_get(pairs, name) == NULL) return false;
    }
    return true;
}
